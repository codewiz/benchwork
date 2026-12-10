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
//   math-trans  sin(), cos(), tan(), atan2(), exp(), log(), pow() and sqrt()
//           of 24 numbers, the functions of AmigaOS's mathtrans libraries
//
// Every input is plain C89, without hex floats, "inf" or "nan", so that
// SAS/C's and vbcc's libraries take part. The results are checked exactly:
// strtod()'s against the same numbers written as C constants, which the
// compiler converts, and printf()'s against the strings a correct library
// prints, so a runtime that rounds wrongly fails rather than reports a time.
// The math functions are checked to 8 digits instead: without an FPU,
// AmigaOS's mathieee libraries are accurate to about 9, and the C libraries
// compute on top of them.

#include <math.h>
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

static int STDARGS compare_ints(const void *a, const void *b) {
    LONG x = *(const LONG *)a, y = *(const LONG *)b;

    return (x > y) - (x < y);
}

static int STDARGS compare_records(const void *a, const void *b) {
    LONG x = ((const struct record *)a)->key, y = ((const struct record *)b)->key;

    return (x > y) - (x < y);
}

static int STDARGS compare_strings(const void *a, const void *b) {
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
    memset(s->text, 0, STRINGS * STRING_SIZE);  // the checksum reads all of it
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

// math-trans: for each x, sin(x) and cos(x), as a rotation needs them,
// tan(x), atan2(x, 1.5) and exp(x); and for v = |x| + 0.5, log(v),
// pow(v, 1.5) and sqrt(v).

enum { SIN, COS, TAN, ATAN2, EXP, LOG, POW, SQRT, NTRANS };

struct trans {
    double x;
    double want[NTRANS];  // the correctly rounded results
};

static const struct trans TRANS[] = {
    {-5.75, {0.50827907749925838, 0.86119241716152084, 0.59020384686449012, -1.3156139361740782, 0.0031827807965096669, 1.8325814637483102, 15.625, 2.5}},
    {-4.2, {0.87157577241358819, -0.49026082134069943, -1.7777797745088417, -1.2277723863741932, 0.014995576820477703, 1.547562508716013, 10.189357192679037, 2.16794833886788}},
    {-3.0, {-0.14112000805986721, -0.98999249660044542, 0.1425465430742778, -1.1071487177940904, 0.049787068367863944, 1.2527629684953681, 6.5479004268543974, 1.8708286933869707}},
    {-2.5, {-0.59847214410395655, -0.8011436155469337, 0.74702229723866032, -1.0303768265243125, 0.0820849986238988, 1.0986122886681098, 5.196152422706632, 1.7320508075688772}},
    {-1.9, {-0.94630008768741447, -0.32328956686350335, 2.9270975146777736, -0.90250690796431254, 0.14956861922263506, 0.87546873735389985, 3.71806401235912, 1.5491933384829668}},
    {-1.25, {-0.9489846193555862, 0.31532236239526867, -3.0095696738628313, -0.69473827619670314, 0.28650479686019009, 0.55961578793542266, 2.315032397181517, 1.3228756555322954}},
    {-0.8, {-0.71735609089952279, 0.69670670934716539, -1.0296385570503641, -0.48995732625372834, 0.44932896411722156, 0.26236426446749106, 1.4822280526288794, 1.1401754250991381}},
    {-0.5, {-0.47942553860420301, 0.87758256189037276, -0.54630248984379048, -0.32175055439664219, 0.60653065971263342, 0.0, 1.0, 1.0}},
    {-0.3, {-0.29552020666133955, 0.95533648912560598, -0.30933624960962325, -0.19739555984988075, 0.74081822068171788, -0.22314355131420971, 0.71554175279993282, 0.89442719099991586}},
    {-0.1, {-0.099833416646828155, 0.99500416527802582, -0.10033467208545055, -0.066568163775823808, 0.90483741803595952, -0.51082562376599072, 0.46475800154489, 0.7745966692414834}},
    {0.05, {0.049979169270678331, 0.99875026039496628, 0.050041708375538792, 0.033320995878247196, 1.0512710963760241, -0.59783700075562041, 0.40789091679026152, 0.74161984870956632}},
    {0.2, {0.19866933079506122, 0.98006657784124163, 0.2027100355086725, 0.13255153229667402, 1.2214027581601699, -0.35667494393873245, 0.58566201857385281, 0.83666002653407556}},
    {0.4, {0.38941834230865052, 0.9210609940028851, 0.42279321873816178, 0.26060239174734101, 1.4918246976412703, -0.10536051565782628, 0.85381496824546244, 0.94868329805051377}},
    {0.7, {0.64421768723769102, 0.7648421872844885, 0.84228838046307941, 0.43662715981354128, 2.0137527074704766, 0.18232155679395459, 1.3145341380123985, 1.0954451150103321}},
    {1.0, {0.8414709848078965, 0.54030230586813977, 1.5574077246549023, 0.5880026035475675, 2.7182818284590451, 0.40546510810816438, 1.8371173070873836, 1.2247448713915889}},
    {1.3, {0.96355818541719296, 0.26749882862458735, 3.6021024479679786, 0.71409069861215801, 3.6692966676192444, 0.58778666490211906, 2.414953415699773, 1.3416407864998738}},
    {1.5, {0.99749498660405445, 0.070737201667702906, 14.101419947171719, 0.78539816339744828, 4.4816890703380645, 0.69314718055994529, 2.8284271247461903, 1.4142135623730951}},
    {2.0, {0.90929742682568171, -0.41614683654714241, -2.1850398632615189, 0.92729521800161219, 7.3890560989306504, 0.91629073187415511, 3.9528470752104741, 1.5811388300841898}},
    {2.75, {0.38166099205233167, -0.92430237863246356, -0.41291789448493249, 1.0714496051147666, 15.642631884188171, 1.1786549963416462, 5.8590208226289828, 1.8027756377319946}},
    {3.1, {0.041580662433290491, -0.99913515027327948, -0.041616654585635904, 1.120135000714263, 22.197951281441636, 1.2809338454620642, 6.8305197459636995, 1.8973665961010275}},
    {3.5, {-0.35078322768961984, -0.93645668729079634, 0.37458564015859469, 1.1659045405098132, 33.115451958692312, 1.3862943611198906, 8.0, 2.0}},
    {4.4, {-0.95160207388951601, -0.30733286997841935, 3.0963237806497457, 1.2422431562434457, 81.450868664968141, 1.589235205116581, 10.846612374377543, 2.2135943621178655}},
    {5.0, {-0.95892427466313845, 0.28366218546322625, -3.3805150062465859, 1.2793395323170296, 148.4131591025766, 1.7047480922384253, 12.898643339514431, 2.3452078799117149}},
    {6.0, {-0.27941549819892586, 0.96017028665036597, -0.29100619138474915, 1.3258176636680326, 403.42879349273511, 1.8718021769015913, 16.57181341917655, 2.5495097567963922}},
};

#define NTRANS_INPUTS (sizeof(TRANS) / sizeof(TRANS[0]))
#define TRANS_REPS 4

static const char *const TRANS_NAMES[NTRANS] = {"sin", "cos", "tan", "atan2", "exp", "log", "pow", "sqrt"};

static double trans_results[NTRANS_INPUTS][NTRANS];

static void *trans_setup(void) {
    return trans_results;
}

static const void *trans_run(void *state) {
    double (*r)[NTRANS] = state;
    double x, v;
    size_t i;
    int n;

    for (n = 0; n < TRANS_REPS; n++)
        for (i = 0; i < NTRANS_INPUTS; i++) {
            x = TRANS[i].x;
            v = fabs(x) + 0.5;
            r[i][SIN] = sin(x);
            r[i][COS] = cos(x);
            r[i][TAN] = tan(x);
            r[i][ATAN2] = atan2(x, 1.5);
            r[i][EXP] = exp(x);
            r[i][LOG] = log(v);
            r[i][POW] = pow(v, 1.5);
            r[i][SQRT] = sqrt(v);
        }
    return r;
}

// The check value covers only the inputs, since the results may differ in
// their last bits.
static bool trans_verify(void *state, const void *result, ULONG *check) {
    const double (*r)[NTRANS] = result;
    double want;
    size_t i;
    int f;

    (void)state;
    for (i = 0; i < NTRANS_INPUTS; i++)
        for (f = 0; f < NTRANS; f++) {
            want = TRANS[i].want[f];
            if (!(fabs(r[i][f] - want) <= 1e-8 * fabs(want))) {
                printf("math-trans: %s(%g) is %.17g, not %.17g\n", TRANS_NAMES[f], TRANS[i].x, r[i][f], want);
                return false;
            }
        }
    *check = checksum(0, TRANS, sizeof(TRANS));
    return true;
}

const struct Bench bench_libc_math_trans = {
    /* .name= */ "math-trans",
    /* .desc= */ "sin(), cos(), tan(), atan2(), exp(), log(), pow() and sqrt() of 24 numbers",
    /* .group= */ GROUP_LIBC,
    /* .unit= */ "call",
    /* .per_loop= */ TRANS_REPS * NTRANS_INPUTS * NTRANS,
    /* .setup= */ trans_setup,
    /* .run= */ trans_run,
    /* .verify= */ trans_verify,
    /* .teardown= */ NULL,
};
