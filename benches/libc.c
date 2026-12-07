// SPDX-License-Identifier: 0BSD
//
// The C library functions that programs call in their inner loops, each on a
// fixed mix of inputs, so that the C runtimes (and the compilers' own
// libraries) can be compared function by function:
//
//   strtod  45 numbers as programs read them: integers, prices, readings,
//           physical constants, and the extremes of a double
//   printf  the same numbers back with sprintf()'s "%g" and "%.15g"
//   qsort   int arrays in four orders, records by key, and strings
//
// Every input is plain C89, without hex floats, "inf" or "nan", so that
// SAS/C's and vbcc's libraries take part. The results are checked exactly:
// strtod()'s against the same numbers written as C constants, which the
// compiler converts, and printf()'s against the strings a correct library
// prints, so a runtime that rounds wrongly fails rather than reports a time.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bench.h"

struct number {
    const char *text;   // what strtod() reads
    double value;       // the same number as a C constant
    const char *g;      // printf("%g") of it
    const char *g15;    // printf("%.15g") of it
};

static const struct number NUMBERS[] = {
    {"0", 0.0, "0", "0"},
    {"7", 7.0, "7", "7"},
    {"42", 42.0, "42", "42"},
    {"1000", 1000.0, "1000", "1000"},
    {"65536", 65536.0, "65536", "65536"},
    {"123456", 123456.0, "123456", "123456"},
    {"-1", -1.0, "-1", "-1"},
    {"-273", -273.0, "-273", "-273"},
    {"2147483647", 2147483647.0, "2.14748e+09", "2147483647"},
    {"-987654321", -987654321.0, "-9.87654e+08", "-987654321"},
    {"4294967296", 4294967296.0, "4.29497e+09", "4294967296"},
    {"9007199254740992", 9007199254740992.0, "9.0072e+15", "9.00719925474099e+15"},
    {"0.5", 0.5, "0.5", "0.5"},
    {"0.25", 0.25, "0.25", "0.25"},
    {"19.99", 19.99, "19.99", "19.99"},
    {"3.14159", 3.14159, "3.14159", "3.14159"},
    {"0.1", 0.1, "0.1", "0.1"},
    {"0.3", 0.3, "0.3", "0.3"},
    {"-0.75", -0.75, "-0.75", "-0.75"},
    {"1.5", 1.5, "1.5", "1.5"},
    {"100.125", 100.125, "100.125", "100.125"},
    {"2.718281828459045", 2.718281828459045, "2.71828", "2.71828182845905"},
    {"0.000123", 0.000123, "0.000123", "0.000123"},
    {"-0.000123", -0.000123, "-0.000123", "-0.000123"},
    {"1234.5678", 1234.5678, "1234.57", "1234.5678"},
    {"98.6", 98.6, "98.6", "98.6"},
    {"0.001", 0.001, "0.001", "0.001"},
    {"12.0", 12.0, "12", "12"},
    {"6.02214076e23", 6.02214076e23, "6.02214e+23", "6.02214076e+23"},
    {"1.602176634e-19", 1.602176634e-19, "1.60218e-19", "1.602176634e-19"},
    {"6.62607015e-34", 6.62607015e-34, "6.62607e-34", "6.62607015e-34"},
    {"2.99792458e8", 2.99792458e8, "2.99792e+08", "299792458"},
    {"9.80665", 9.80665, "9.80665", "9.80665"},
    {"1e10", 1e10, "1e+10", "10000000000"},
    {"1e-10", 1e-10, "1e-10", "1e-10"},
    {"1e22", 1e22, "1e+22", "1e+22"},
    {"1e100", 1e100, "1e+100", "1e+100"},
    {"1e-100", 1e-100, "1e-100", "1e-100"},
    {"1.5e300", 1.5e300, "1.5e+300", "1.5e+300"},
    {"2.5e-300", 2.5e-300, "2.5e-300", "2.5e-300"},
    {"1.7976931348623157e308", 1.7976931348623157e308, "1.79769e+308", "1.79769313486232e+308"},
    {"2.2250738585072014e-308", 2.2250738585072014e-308, "2.22507e-308", "2.2250738585072e-308"},
    {" +42", 42.0, "42", "42"},
    {" -0.5e3", -500.0, "-500", "-500"},
    {"+1.25E+2", 125.0, "125", "125"},
};

#define NNUMBERS (sizeof(NUMBERS) / sizeof(NUMBERS[0]))

// How often a loop repeats its work, to last as long as the other benchmarks'.
#define STRTOD_REPS 50
#define PRINTF_REPS 20
#define QSORT_REPS 4

// strtod

struct strtod_state {
    double values[NNUMBERS];
    UBYTE ends[NNUMBERS];  // how many characters each conversion read
};

static struct strtod_state strtod_state;

static void *strtod_setup(void) {
    return &strtod_state;
}

static const void *strtod_run(void *state) {
    struct strtod_state *s = state;
    char *end;
    size_t i;
    int r;

    for (r = 0; r < STRTOD_REPS; r++)
        for (i = 0; i < NNUMBERS; i++) {
            s->values[i] = strtod(NUMBERS[i].text, &end);
            s->ends[i] = (UBYTE)(end - NUMBERS[i].text);
        }
    return s;
}

static bool strtod_verify(void *state, const void *result, ULONG *check) {
    const struct strtod_state *s = result;
    size_t i;

    (void)state;
    for (i = 0; i < NNUMBERS; i++)
        if (s->values[i] != NUMBERS[i].value || s->ends[i] != strlen(NUMBERS[i].text)) {
            printf("strtod: \"%s\" read %d characters, %.17g\n", NUMBERS[i].text,
                   (int)s->ends[i], s->values[i]);
            return false;
        }
    *check = checksum(checksum(0, s->values, sizeof(s->values)), s->ends, sizeof(s->ends));
    return true;
}

const struct Bench bench_libc_strtod = {
    /* .name= */ "strtod",
    /* .desc= */ "strtod() of 45 integers, decimals and exponents",
    /* .group= */ GROUP_LIBC,
    /* .unit= */ "num",
    /* .per_loop= */ STRTOD_REPS * NNUMBERS,
    /* .setup= */ strtod_setup,
    /* .run= */ strtod_run,
    /* .verify= */ strtod_verify,
    /* .teardown= */ NULL,
};

// printf: sprintf() of each number with "%g " and "%.15g ", one after the
// other into a buffer, as a program writes a table.

#define PRINTF_SIZE 2048

struct printf_state {
    char *out;
    char *expected;
};

static struct printf_state printf_state;

static void printf_teardown(void *state) {
    struct printf_state *s = state;

    bench_free(s->out);
    bench_free(s->expected);
    s->out = s->expected = NULL;
}

static void *printf_setup(void) {
    struct printf_state *s = &printf_state;
    char *p;
    size_t i;

    s->out = bench_alloc(PRINTF_SIZE, "printf output");
    s->expected = bench_alloc(PRINTF_SIZE, "printf expected");
    if (!s->out || !s->expected) {
        printf_teardown(s);
        return NULL;
    }
    p = s->expected;
    for (i = 0; i < NNUMBERS; i++) {
        strcpy(p, NUMBERS[i].g);
        strcat(p, " ");
        strcat(p, NUMBERS[i].g15);
        strcat(p, " ");
        p += strlen(p);
    }
    return s;
}

static const void *printf_run(void *state) {
    struct printf_state *s = state;
    char *p;
    size_t i;
    int r;

    for (r = 0; r < PRINTF_REPS; r++) {
        p = s->out;
        for (i = 0; i < NNUMBERS; i++) {
            p += sprintf(p, "%g ", NUMBERS[i].value);
            p += sprintf(p, "%.15g ", NUMBERS[i].value);
        }
    }
    return s->out;
}

static bool printf_verify(void *state, const void *result, ULONG *check) {
    struct printf_state *s = state;
    const char *out = result;
    size_t i;

    if (strcmp(out, s->expected)) {
        for (i = 0; out[i] == s->expected[i]; i++)
            ;
        printf("printf: \"%.24s\" where \"%.24s\" was expected\n", out + i, s->expected + i);
        return false;
    }
    *check = checksum(0, out, (ULONG)strlen(out));
    return true;
}

const struct Bench bench_libc_printf = {
    /* .name= */ "printf",
    /* .desc= */ "sprintf() of the same numbers with %g and %.15g",
    /* .group= */ GROUP_LIBC,
    /* .unit= */ "num",
    /* .per_loop= */ PRINTF_REPS * 2 * NNUMBERS,
    /* .setup= */ printf_setup,
    /* .run= */ printf_run,
    /* .verify= */ printf_verify,
    /* .teardown= */ printf_teardown,
};

// qsort: each loop copies the inputs and sorts the copies. Every key is
// distinct but in the int arrays, whose equal elements cannot be told
// apart, so every correct qsort() gives the same result.

#define INTS 2000
#define RECORDS 500
#define STRINGS 500
#define STRING_SIZE 8

struct record {
    LONG key;
    WORD a, b;
    LONG c;
};

enum { RANDOM, SORTED, REVERSED, FEW, NORDERS };

struct qsort_state {
    LONG *ints[NORDERS], *ints_work[NORDERS];
    struct record *records, *records_work;
    char *text;  // the strings, STRING_SIZE bytes each
    const char **strings, **strings_work;
};

static struct qsort_state qsort_state;

static ULONG qsort_seed;

// A linear congruential generator, so the inputs are the same everywhere.
static ULONG qsort_next(ULONG n) {
    qsort_seed = qsort_seed * 1103515245UL + 12345UL;
    return (qsort_seed >> 8) % n;
}

static int compare_ints(const void *a, const void *b) {
    LONG x = *(const LONG *)a, y = *(const LONG *)b;

    return (x > y) - (x < y);
}

static int compare_records(const void *a, const void *b) {
    LONG x = ((const struct record *)a)->key, y = ((const struct record *)b)->key;

    return (x > y) - (x < y);
}

static int compare_strings(const void *a, const void *b) {
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

static void qsort_teardown(void *state) {
    struct qsort_state *s = state;
    int o;

    for (o = 0; o < NORDERS; o++) {
        bench_free(s->ints[o]);
        bench_free(s->ints_work[o]);
    }
    bench_free(s->records);
    bench_free(s->records_work);
    bench_free(s->text);
    bench_free((void *)s->strings);
    bench_free((void *)s->strings_work);
    memset(s, 0, sizeof(*s));
}

// A permutation of 0 .. N-1, for keys that are all different.
static void permutation(LONG *keys, int n) {
    LONG t;
    int i, j;

    for (i = 0; i < n; i++)
        keys[i] = i;
    for (i = n - 1; i > 0; i--) {
        j = (int)qsort_next((ULONG)i + 1);
        t = keys[i];
        keys[i] = keys[j];
        keys[j] = t;
    }
}

static void *qsort_setup(void) {
    static LONG keys[RECORDS > STRINGS ? RECORDS : STRINGS];
    struct qsort_state *s = &qsort_state;
    int i, o;

    for (o = 0; o < NORDERS; o++) {
        s->ints[o] = bench_alloc(INTS * sizeof(LONG), "qsort ints");
        s->ints_work[o] = bench_alloc(INTS * sizeof(LONG), "qsort ints");
    }
    s->records = bench_alloc(RECORDS * sizeof(struct record), "qsort records");
    s->records_work = bench_alloc(RECORDS * sizeof(struct record), "qsort records");
    s->text = bench_alloc(STRINGS * STRING_SIZE, "qsort strings");
    s->strings = bench_alloc(STRINGS * sizeof(char *), "qsort strings");
    s->strings_work = bench_alloc(STRINGS * sizeof(char *), "qsort strings");
    if (!s->records || !s->records_work || !s->text || !s->strings || !s->strings_work) {
        qsort_teardown(s);
        return NULL;
    }
    for (o = 0; o < NORDERS; o++)
        if (!s->ints[o] || !s->ints_work[o]) {
            qsort_teardown(s);
            return NULL;
        }

    qsort_seed = 1;
    for (i = 0; i < INTS; i++) {
        s->ints[RANDOM][i] = (LONG)qsort_next(1000000);
        s->ints[SORTED][i] = i;
        s->ints[REVERSED][i] = INTS - i;
        s->ints[FEW][i] = (LONG)qsort_next(8);
    }
    permutation(keys, RECORDS);
    for (i = 0; i < RECORDS; i++) {
        s->records[i].key = keys[i];
        s->records[i].a = (WORD)i;
        s->records[i].b = (WORD)-i;
        s->records[i].c = keys[i] * 3;
    }
    // Strings with a common prefix, so that strcmp() reads past it.
    permutation(keys, STRINGS);
    for (i = 0; i < STRINGS; i++) {
        sprintf(s->text + i * STRING_SIZE, "w%05ld", (long)keys[i]);
        s->strings[i] = s->text + i * STRING_SIZE;
    }
    return s;
}

static const void *qsort_run(void *state) {
    struct qsort_state *s = state;
    int o, r;

    for (r = 0; r < QSORT_REPS; r++) {
        for (o = 0; o < NORDERS; o++) {
            memcpy(s->ints_work[o], s->ints[o], INTS * sizeof(LONG));
            qsort(s->ints_work[o], INTS, sizeof(LONG), compare_ints);
        }
        memcpy(s->records_work, s->records, RECORDS * sizeof(struct record));
        qsort(s->records_work, RECORDS, sizeof(struct record), compare_records);
        memcpy((void *)s->strings_work, (const void *)s->strings, STRINGS * sizeof(char *));
        qsort((void *)s->strings_work, STRINGS, sizeof(char *), compare_strings);
    }
    return s;
}

static bool qsort_verify(void *state, const void *result, ULONG *check) {
    const struct qsort_state *s = result;
    ULONG h = 0;
    int i, o;

    (void)state;
    for (o = 0; o < NORDERS; o++) {
        for (i = 1; i < INTS; i++)
            if (s->ints_work[o][i - 1] > s->ints_work[o][i])
                return false;
        h = checksum(h, s->ints_work[o], INTS * sizeof(LONG));
    }
    for (i = 0; i < RECORDS; i++)
        if (s->records_work[i].key != i || s->records_work[i].c != i * 3)
            return false;
    h = checksum(h, s->records_work, RECORDS * sizeof(struct record));
    for (i = 0; i < STRINGS; i++) {
        if (i > 0 && strcmp(s->strings_work[i - 1], s->strings_work[i]) >= 0)
            return false;
        h = checksum(h, s->strings_work[i], STRING_SIZE);
    }
    *check = h;
    return true;
}

const struct Bench bench_libc_qsort = {
    /* .name= */ "qsort",
    /* .desc= */ "qsort() of ints in four orders, records and strings",
    /* .group= */ GROUP_LIBC,
    /* .unit= */ "elem",
    /* .per_loop= */ QSORT_REPS * (NORDERS * INTS + RECORDS + STRINGS),
    /* .setup= */ qsort_setup,
    /* .run= */ qsort_run,
    /* .verify= */ qsort_verify,
    /* .teardown= */ qsort_teardown,
};
