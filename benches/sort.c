// SPDX-License-Identifier: 0BSD
//
// Sort of an array of longs: the quicksort of Blitz Basic 2's Sort command,
// as bb2-c's sortlib reimplements it in C, reduced to what the compiler
// sees in it.
//
// It is a Hoare quicksort whose pivot is the middle element,
// lo[(unsigned long)(hi - lo) >> 1]. For longs the compiler computes that
// element's byte offset as ((unsigned long)((hi - lo) >> 2) >> 1) << 2, which
// it can emit as three shifts or as one shift and a mask; on a 68000 the
// first costs 34 cycles and the second 18 (AmigaPorts/m68k-amigaos-gcc#471).
// Around it are the scan loops, pointer compares and swaps of the partition,
// and the recursion on the left part. The right scan's pointer starts one
// past the high bound and is decremented before it is read, so the partition
// never forms a pointer before the array.
//
// The input is 201 longs, i * 3 as in bb2-c's bstr.sort201, in the order of
// a Fisher-Yates shuffle with a fixed xorshift, so every compiler and runtime
// sorts the same permutation. Sorted input would be the best case for a
// middle pivot: even splits and no swaps. Each sort starts from a fresh copy
// of the shuffled input; the 804-byte memcpy() is small next to the sort.
//
// The comparisons are inlined, as in Blitz Basic's Sort, which is what sets
// this apart from the qsort workload.
//
// Checking is not timed: afterwards the array must be 0, 3, 6, ..., and its
// bytes are the check value.

#include <string.h>

#include "bench.h"

#define N 201

// Sorts per run: about a second on a 25 MHz 68040.
#define SORTS 1024

static LONG *a, *input;

static void sortlong(LONG *lo, LONG *hi) {
    while (lo < hi) {
        LONG pivot = lo[(ULONG)(hi - lo) >> 1];
        LONG *i = lo, *j = hi + 1;

        while (i < j) {
            while (*i < pivot)
                i++;
            do
                j--;
            while (*j > pivot);
            if (i <= j) {
                LONG t = *i;

                *i++ = *j;
                *j = t;
            } else {
                j++;
                break;
            }
        }
        if (j - lo > 1)
            sortlong(lo, j - 1);
        lo = i;
    }
}

static void sort_teardown(void *state) {
    (void)state;
    bench_free(a);
    bench_free(input);
    a = input = NULL;
}

static void *sort_setup(void) {
    ULONG x = 2463534242UL;
    int k;

    a = bench_alloc(N * sizeof *a, "sort array");
    input = bench_alloc(N * sizeof *input, "sort input");
    if (!a || !input) {
        sort_teardown(NULL);
        return NULL;
    }

    for (k = 0; k < N; k++)
        input[k] = k * 3;
    for (k = N - 1; k > 0; k--) {
        int r;
        LONG t;

        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        r = (int)(x % (ULONG)(k + 1));
        t = input[k];
        input[k] = input[r];
        input[r] = t;
    }
    return a;
}

static const void *sort_run(void *state) {
    int c;

    (void)state;
    for (c = 0; c < SORTS; c++) {
        memcpy(a, input, N * sizeof *a);
        sortlong(a, a + N - 1);
    }
    return a;
}

static bool sort_verify(void *state, const void *result, ULONG *check) {
    const LONG *r = (const LONG *)result;
    int k;

    (void)state;
    for (k = 0; k < N; k++)
        if (r[k] != k * 3)
            return false;
    *check = checksum(0, r, N * sizeof *r);
    return true;
}

const struct Bench bench_sort_long = {
    /* .name= */ "sort-long",
    /* .desc= */ "Blitz Basic's Sort of 201 shuffled longs: quicksort, middle pivot",
    /* .group= */ GROUP_MEMORY,
    /* .unit= */ "sort",
    /* .per_loop= */ (double)SORTS,
    /* .setup= */ sort_setup,
    /* .run= */ sort_run,
    /* .verify= */ sort_verify,
    /* .teardown= */ sort_teardown,
};
