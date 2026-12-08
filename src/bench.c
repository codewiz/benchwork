// SPDX-License-Identifier: 0BSD
//
// The benchmark runner: sets up, times and checks each benchmark, prints
// the report, and provides the helpers bench.h declares for the
// benchmarks' own use.

#include <proto/exec.h>
#include <dos/dos.h>
#include <devices/timer.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "bench.h"
#include "timer.h"

// The AllocVec() flags for bench_alloc(), set by bench_run_all().
static ULONG alloc_flags = MEMF_ANY;

// The alignment of bench_alloc()'s buffers: the size of a way of the 68060's
// data cache. The 68030's and 68040's are smaller.
#define BUFFER_ALIGN 2048UL

// When run_bench() stops doubling the loops, in case the clock is stuck.
#define MAX_LOOPS 65536UL

// 32-bit FNV-1a. To checksum several buffers, pass each result as the SEED of
// the next call.
ULONG checksum(ULONG seed, const void *data, ULONG len) {
    const UBYTE *p = (const UBYTE *)data;
    ULONG h = seed ? seed : 2166136261UL;

    while (len--)
        h = (h ^ *p++) * 16777619UL;
    return h;
}

// Allocate a benchmark buffer, to be freed with bench_free(). Like malloc(), it
// doesn't clear the memory. If the allocation fails, print an error message
// with WHAT, the name of the buffer.
//
// AllocVec(MEMF_ANY) allocates chip memory when it runs out of fast memory,
// which makes the benchmarks slower. With FASTMEM, the allocation fails.
//
// Cache conflicts between the buffers depend on their addresses. Aligning the
// buffers makes the times the same in every run.
void *bench_alloc(ULONG size, const char *what) {
    void *block = AllocVec(size + sizeof(void *) + BUFFER_ALIGN - 1, alloc_flags);
    void **p;

    if (!block) {
        printf("%s: cannot allocate %lu bytes%s\n", what, (unsigned long)size,
               alloc_flags & MEMF_FAST ? " of fast memory" : "");
        return NULL;
    }
    p = (void **)(((ULONG)block + sizeof(void *) + BUFFER_ALIGN - 1) &
                  ~(BUFFER_ALIGN - 1));
    p[-1] = block;
    return p;
}

// Free a buffer allocated with bench_alloc(), unless it's NULL.
void bench_free(void *p) {
    if (p)
        FreeVec(((void **)p)[-1]);
}

// bench_alloc() for zlib's z_stream.zalloc, which doesn't have to clear the
// memory.
void *bench_zalloc(void *opaque, unsigned items, unsigned size) {
    (void)opaque;
    return bench_alloc((ULONG)items * size, "library buffer");
}

// bench_free() for zlib's z_stream.zfree.
void bench_zfree(void *opaque, void *address) {
    (void)opaque;
    bench_free(address);
}

// Print a time in milliseconds with three decimals, right-aligned in 11
// columns.
static void print_ms(ULONG us) {
    printf("%7lu.%03lu", (unsigned long)(us / 1000), (unsigned long)(us % 1000));
}

// Print a rate in units per second, right-aligned in 13 columns: PER_LOOP units
// took US microseconds. Rates range from 0.03 kex/s on a 68000 to more than ten
// million px/s with a JIT, so those below 100 get four decimals. This prints
// integers because not all C libraries can print doubles.
static void print_rate(double per_loop, ULONG us) {
    double rate = us ? per_loop * 1000000.0 / us : 0;
    ULONG scale = rate < 100 ? 10000 : 100, whole, frac;

    if (rate > 999999999.0)
        rate = 999999999.0;
    whole = (ULONG)rate;
    frac = (ULONG)((rate - whole) * scale + 0.5);
    if (frac >= scale) {
        whole++;
        frac -= scale;
    }
    if (scale == 100)
        printf(" %9lu.%02lu", (unsigned long)whole, (unsigned long)frac);
    else
        printf(" %7lu.%04lu", (unsigned long)whole, (unsigned long)frac);
}

// Set up, time and tear down one benchmark. If a step fails, print which one
// and return false. Otherwise, set *BEST_US to the time per loop of the fastest
// repetition.
//
// A repetition calls run() one or more times. If it takes less than MINTIME,
// discard it and double the number of calls: some emulators only update the E
// clock once per frame, which is too coarse to time a short benchmark.
static bool run_bench(const struct Bench *b, const struct BenchOptions *opts,
                      ULONG *best_us) {
    ULONG best = ~0UL, total = 0, check = 0, first = 0, loops = 1, n;
    bool ok = true, checked = false;
    void *state;
    int i = 0;

    state = b->setup();
    if (!state) {
        printf("%-16s setup failed\n", b->name);
        return false;
    }
    while (i < opts->repeat) {
        struct EClockVal t0, t1;
        const void *result;
        ULONG us;

        // Disable task switching, but not interrupts, which the E clock and
        // emulators need.
        Forbid();
        timer_now(&t0);
        result = b->run(state);
        for (n = 1; result && n < loops; n++)
            result = b->run(state);
        timer_now(&t1);
        Permit();
        if (!result) {
            printf("%-16s run %d failed\n", b->name, i + 1);
            ok = false;
            break;
        }
        if (!b->verify(state, result, &check)) {
            printf("%-16s run %d produced wrong output\n", b->name, i + 1);
            ok = false;
            break;
        }
        if (!checked) {
            first = check;
            checked = true;
        } else if (check != first) {
            // A repetition affected the next one, or the code depends on
            // uninitialized memory: the times are invalid.
            printf("%-16s checksum changed between repetitions\n", b->name);
            ok = false;
            break;
        }
        us = eclock_micros(&t0, &t1);
        if (us < opts->min_time_us && loops < MAX_LOOPS) {
            loops *= 2;
            continue;
        }
        us /= loops;
        if (us < best)
            best = us;
        total += us;
        i++;
    }
    if (ok) {
        printf("%-16s %5lu", b->name, (unsigned long)loops);
        print_ms(best);
        print_ms(total / (ULONG)opts->repeat);
        print_rate(b->per_loop, best);
        // Padded to the longest unit, "glyph/s".
        printf(" %s/s%*s  %08lx\n", b->unit, 5 - (int)strlen(b->unit), "",
               (unsigned long)check);
        *best_us = best;
    }
    if (b->teardown)
        b->teardown(state);
    return ok;
}

const char *const GROUP_NAMES[NGROUPS] = {
    "compression", "graphics", "text", "crypto", "memory", "libc",
};

// Run the benchmarks, then print the geometric mean of their fastest times, in
// which a 10% change counts the same for short and long benchmarks. Also print
// the geometric mean of each group, indented to distinguish it from a
// benchmark.
int bench_run_all(const struct BenchOptions *opts) {
    int failures = 0, ran = 0, groups = 0;
    int group_ran[NGROUPS] = { 0 };
    double logsum = 0;
    double group_logsum[NGROUPS] = { 0 };
    size_t j;
    int g;

    alloc_flags = opts->fastmem ? MEMF_FAST : MEMF_ANY;
    printf("%-16s %5s%11s%11s%13s %-7s  %s\n", "BENCHMARK", "LOOPS", "MIN MS",
           "AVG MS", "RATE", "UNITS", "CHECK");
    for (j = 0; j < opts->nbenches; j++) {
        ULONG best;

        // Not all C libraries check for Ctrl-C in their stdio functions:
        // libnix does, newlib doesn't.
        if (SetSignal(0, SIGBREAKF_CTRL_C) & SIGBREAKF_CTRL_C) {
            printf("***Break\n");
            return -1;
        }
        if (!run_bench(opts->benches[j], opts, &best)) {
            failures++;
            continue;
        }
        g = opts->benches[j]->group;
        logsum += log((double)best);
        group_logsum[g] += log((double)best);
        if (!group_ran[g]++)
            groups++;
        ran++;
    }
    if (ran > 1) {
        printf("\n%-16s %5s", "GEOMEAN", "");
        print_ms((ULONG)(exp(logsum / ran) + 0.5));
        printf("\n");
    }
    if (groups > 1)
        for (g = 0; g < NGROUPS; g++)
            if (group_ran[g]) {
                printf("  %-14s %5s", GROUP_NAMES[g], "");
                print_ms((ULONG)(exp(group_logsum[g] / group_ran[g]) + 0.5));
                printf("\n");
            }
    return failures;
}
