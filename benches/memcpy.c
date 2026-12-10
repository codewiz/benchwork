// SPDX-License-Identifier: 0BSD
//
// Block copies: memcpy(), memmove() and struct assignment.
//
// The compiler can expand a copy of constant size inline, and treats struct
// assignment the same way; a size known only at run time needs a call to
// memcpy(). An overlapping move may have to copy backwards, where compilers
// are more likely to generate wrong code.
//
// memcpy() and memmove() are the C library's. newlib's memcpy() is in
// assembler, and its memmove() is in C, so it depends on the compiler under
// test. libnix's memcpy() calls exec's CopyMem(), which is in ROM, and its
// memmove() is an inline call to its prebuilt __bcopz().
//
// The small benchmarks copy up to 128 bytes, which GCC for AmigaOS always
// expands inline. Some sizes are around 64 bytes, where an expander that
// unrolls 16 longwords starts to use a loop.
//
//   memcpy-small      constant sizes up to 128, aligned and odd, plus struct
//                     assignment
//   memcpy-large      constant sizes from 256 to 4096
//   memcpy-var-small  small sizes known only at run time: the call, and how
//                     memcpy() copies the first and last bytes
//   memcpy-var-large  large sizes known only at run time: memcpy()'s unrolled
//                     loop
//   memmove-small     overlapping moves up to 128 bytes, both directions
//   memmove-large     the same at 2048 and 4096
//
// If the times of the other benchmarks change, the var benchmarks, which always
// call memcpy(), show if it's because of memcpy() or of inlining.
//
// The checksum covers the whole destination buffer, so it detects wrong
// copies. It doesn't change between runs: they copy the same data, and each
// overlapping move is followed by one in the other direction.

#include <proto/exec.h>
#include <exec/memory.h>
#include <string.h>

#include "bench.h"

// Larger than the caches, but small enough for 2 MB of memory.
#define BUFSIZE (64L * 1024)

// Repeats per phase: each benchmark takes about a second on a 25 MHz 68040,
// like the others.
#define SMALL_REPS      57600
#define SMALL_ODD_REPS  38400
#define STRUCT_REPS     76800
#define LARGE_REPS       3600
#define VAR_SMALL_REPS  18000
#define VAR_LARGE_REPS   3600
#define MOVE_SMALL_REPS 16000
#define MOVE_LARGE_REPS  2400

static UBYTE *src;
static UBYTE *dst;

// Sizes for the var benchmarks, which read them through a volatile pointer to
// prevent inlining.
static const ULONG VAR_SMALL_SIZES[] = {
    3, 7, 12, 16, 21, 32, 48, 64, 96, 128,
};
#define NVAR_SMALL (sizeof(VAR_SMALL_SIZES) / sizeof(VAR_SMALL_SIZES[0]))

static const ULONG VAR_LARGE_SIZES[] = {
    200, 256, 384, 512, 1024, 2048, 4096,
};
#define NVAR_LARGE (sizeof(VAR_LARGE_SIZES) / sizeof(VAR_LARGE_SIZES[0]))

// Structs of 8, 32 and 128 bytes.
struct small { LONG a, b; };
struct point { SHORT x, y, z, pad; };
struct rec { ULONG id; UBYTE name[24]; LONG flags; };
struct big { ULONG w[32]; };

// The bytes that each phase copies per repeat, for the rates. Keep them in sync
// with the phases below; memcpy_setup() checks the VAR ones.
#define SMALL_BYTES (4 + 8 + 12 + 16 + 24 + 32 + 48 + 64 + 96 + 128)
#define SMALL_ODD_BYTES (5 + 9 + 13 + 27 + 33 + 45 + 67 + 99 + 125)
#define STRUCT_BYTES (sizeof(struct small) + sizeof(struct point) + \
                      sizeof(struct rec) + sizeof(struct big))
#define LARGE_BYTES (256 + 257 + 384 + 512 + 1024 + 4096)
#define VAR_SMALL_BYTES 427
#define VAR_LARGE_BYTES 8520
#define MOVE_SMALL_BYTES (2 * 128 + 2 * 64 + 2 * 32)
#define MOVE_LARGE_BYTES (2 * 4096 + 2 * 2048)

// A macro, so that LEN is a constant and the compiler can expand the copy
// inline.
#define COPY_CONST(off, len) memcpy(dst + (off), src + (off), (len))

// The offset of repeat R, which leaves enough space for its copies.
#define SMALL_BASE(r) (((r) * 512) & (BUFSIZE - 4096))
#define LARGE_BASE(r) (((r) * 4096) & (BUFSIZE / 2 - 1) & ~4095L)

static void memcpy_teardown(void *state) {
    (void)state;
    bench_free(src);
    bench_free(dst);
    src = NULL;
    dst = NULL;
}

// The state and the result of these benchmarks is the destination buffer.
static void *memcpy_setup(void) {
    ULONG i, small = 0, large = 0;
    ULONG x = 2463534242UL;

    for (i = 0; i < NVAR_SMALL; i++)
        small += VAR_SMALL_SIZES[i];
    for (i = 0; i < NVAR_LARGE; i++)
        large += VAR_LARGE_SIZES[i];
    if (small != VAR_SMALL_BYTES || large != VAR_LARGE_BYTES)
        return NULL;
    src = bench_alloc(BUFSIZE, "block move source");
    dst = bench_alloc(BUFSIZE, "block move destination");
    if (!src || !dst) {
        memcpy_teardown(NULL);
        return NULL;
    }

    // Fill both buffers with random bytes, so that the checksum detects wrong
    // copies and moves.
    for (i = 0; i < BUFSIZE; i++) {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        src[i] = (UBYTE)(x >> 24);
    }
    for (i = 0; i < BUFSIZE; i++) {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        dst[i] = (UBYTE)(x >> 24);
    }
    return dst;
}

// Constant sizes up to 128 bytes, at aligned offsets.
static void phase_small(void) {
    ULONG r;

    for (r = 0; r < SMALL_REPS; r++) {
        ULONG base = SMALL_BASE(r);

        COPY_CONST(base +    0,   4);
        COPY_CONST(base +   16,   8);
        COPY_CONST(base +   32,  12);
        COPY_CONST(base +   64,  16);
        COPY_CONST(base +   96,  24);
        COPY_CONST(base +  128,  32);
        COPY_CONST(base +  192,  48);
        COPY_CONST(base +  256,  64);
        COPY_CONST(base +  512,  96);
        COPY_CONST(base + 1024, 128);
    }
}

// Constant sizes and offsets that aren't multiples of four, so that the copies
// start and end with single bytes.
static void phase_small_odd(void) {
    ULONG r;

    for (r = 0; r < SMALL_ODD_REPS; r++) {
        ULONG base = SMALL_BASE(r);

        COPY_CONST(base +    1,   5);
        COPY_CONST(base +   18,   9);
        COPY_CONST(base +   35,  13);
        COPY_CONST(base +   67,  27);
        COPY_CONST(base +  101,  33);
        COPY_CONST(base +  131,  45);
        COPY_CONST(base +  195,  67);
        COPY_CONST(base +  259,  99);
        COPY_CONST(base +  515, 125);
    }
}

// Struct assignment.
static void phase_struct(void) {
    ULONG r;

    for (r = 0; r < STRUCT_REPS; r++) {
        ULONG base = SMALL_BASE(r);
        struct small *s_in  = (struct small *)(void *)(src + base);
        struct small *s_out = (struct small *)(void *)(dst + base);
        struct point *p_in  = (struct point *)(void *)(src + base + 64);
        struct point *p_out = (struct point *)(void *)(dst + base + 64);
        struct rec *r_in    = (struct rec *)(void *)(src + base + 128);
        struct rec *r_out   = (struct rec *)(void *)(dst + base + 128);
        struct big *b_in    = (struct big *)(void *)(src + base + 256);
        struct big *b_out   = (struct big *)(void *)(dst + base + 256);

        *s_out = *s_in;
        *p_out = *p_in;
        *r_out = *r_in;
        *b_out = *b_in;
    }
}

// Constant sizes above 128 bytes.
static void phase_large(void) {
    ULONG r;

    for (r = 0; r < LARGE_REPS; r++) {
        ULONG base = LARGE_BASE(r);

        COPY_CONST(base +    0,  256);
        COPY_CONST(base +  257,  257);
        COPY_CONST(base + 1024,  384);
        COPY_CONST(base + 2048,  512);
        COPY_CONST(base + 4096, 1024);
        COPY_CONST(base + 8192, 4096);
    }
}

static void phase_var(const ULONG *sizes, ULONG count, ULONG reps,
                      ULONG stride) {
    const volatile ULONG *vsizes = sizes;
    ULONG r, i;

    for (r = 0; r < reps; r++) {
        ULONG base = LARGE_BASE(r);

        for (i = 0; i < count; i++) {
            ULONG n = vsizes[i];
            ULONG off = base + i * stride;

            memcpy(dst + off, src + off, n);
        }
    }
}

// Overlapping moves. Each pair moves a block up and back down.
//
// The offsets keep the blocks in different cache sets.
static void phase_move_small(void) {
    ULONG r;

    for (r = 0; r < MOVE_SMALL_REPS; r++) {
        memmove(dst + 4, dst, 128);
        memmove(dst, dst + 4, 128);
        memmove(dst + 256 + 2, dst + 256, 64);
        memmove(dst + 256, dst + 256 + 2, 64);
        memmove(dst + 512 + 1, dst + 512, 32);
        memmove(dst + 512, dst + 512 + 1, 32);
    }
}

static void phase_move_large(void) {
    ULONG r;

    for (r = 0; r < MOVE_LARGE_REPS; r++) {
        memmove(dst + 64, dst, 4096);
        memmove(dst, dst + 64, 4096);
        memmove(dst + 8192 + 4, dst + 8192, 2048);
        memmove(dst + 8192, dst + 8192 + 4, 2048);
    }
}

static const void *small_run(void *state) {
    phase_small();
    phase_small_odd();
    phase_struct();
    return state;
}

static const void *large_run(void *state) {
    phase_large();
    return state;
}

static const void *var_small_run(void *state) {
    phase_var(VAR_SMALL_SIZES, NVAR_SMALL, VAR_SMALL_REPS, 256);
    return state;
}

static const void *var_large_run(void *state) {
    phase_var(VAR_LARGE_SIZES, NVAR_LARGE, VAR_LARGE_REPS, 4096);
    return state;
}

static const void *move_small_run(void *state) {
    phase_move_small();
    return state;
}

static const void *move_large_run(void *state) {
    phase_move_large();
    return state;
}

static bool memcpy_verify(void *state, const void *result, ULONG *check) {
    (void)state;
    *check = checksum(0, result, BUFSIZE);
    return true;
}

const struct Bench bench_memcpy_small = {
    /* .name= */ "memcpy-small",
    /* .desc= */ "constant copies up to 128 bytes, aligned, odd and struct",
    /* .group= */ GROUP_MEMORY,
    /* .unit= */ "KB",
    /* .per_loop= */ ((double)SMALL_REPS * SMALL_BYTES +
                      (double)SMALL_ODD_REPS * SMALL_ODD_BYTES +
                      (double)STRUCT_REPS * STRUCT_BYTES) / 1024,
    /* .setup= */ memcpy_setup,
    /* .run= */ small_run,
    /* .verify= */ memcpy_verify,
    /* .teardown= */ memcpy_teardown,
};

const struct Bench bench_memcpy_large = {
    /* .name= */ "memcpy-large",
    /* .desc= */ "constant copies from 256 to 4096 bytes",
    /* .group= */ GROUP_MEMORY,
    /* .unit= */ "KB",
    /* .per_loop= */ (double)LARGE_REPS * LARGE_BYTES / 1024,
    /* .setup= */ memcpy_setup,
    /* .run= */ large_run,
    /* .verify= */ memcpy_verify,
    /* .teardown= */ memcpy_teardown,
};

const struct Bench bench_memcpy_var_small = {
    /* .name= */ "memcpy-var-small",
    /* .desc= */ "small copies sized at run time: the call into newlib's memcpy",
    /* .group= */ GROUP_MEMORY,
    /* .unit= */ "KB",
    /* .per_loop= */ (double)VAR_SMALL_REPS * VAR_SMALL_BYTES / 1024,
    /* .setup= */ memcpy_setup,
    /* .run= */ var_small_run,
    /* .verify= */ memcpy_verify,
    /* .teardown= */ memcpy_teardown,
};

const struct Bench bench_memcpy_var_large = {
    /* .name= */ "memcpy-var-large",
    /* .desc= */ "large copies sized at run time: newlib's memcpy loop",
    /* .group= */ GROUP_MEMORY,
    /* .unit= */ "KB",
    /* .per_loop= */ (double)VAR_LARGE_REPS * VAR_LARGE_BYTES / 1024,
    /* .setup= */ memcpy_setup,
    /* .run= */ var_large_run,
    /* .verify= */ memcpy_verify,
    /* .teardown= */ memcpy_teardown,
};

const struct Bench bench_memmove_small = {
    /* .name= */ "memmove-small",
    /* .desc= */ "overlapping moves up to 128 bytes, both directions",
    /* .group= */ GROUP_MEMORY,
    /* .unit= */ "KB",
    /* .per_loop= */ (double)MOVE_SMALL_REPS * MOVE_SMALL_BYTES / 1024,
    /* .setup= */ memcpy_setup,
    /* .run= */ move_small_run,
    /* .verify= */ memcpy_verify,
    /* .teardown= */ memcpy_teardown,
};

const struct Bench bench_memmove_large = {
    /* .name= */ "memmove-large",
    /* .desc= */ "overlapping moves of 2048 and 4096 bytes, both directions",
    /* .group= */ GROUP_MEMORY,
    /* .unit= */ "KB",
    /* .per_loop= */ (double)MOVE_LARGE_REPS * MOVE_LARGE_BYTES / 1024,
    /* .setup= */ memcpy_setup,
    /* .run= */ move_large_run,
    /* .verify= */ memcpy_verify,
    /* .teardown= */ memcpy_teardown,
};
