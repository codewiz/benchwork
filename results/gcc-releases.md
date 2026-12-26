# Comparing GCC 16.2 releases

This page is part of the [Benchwork results](README.md), which describe how
the benchmarks are measured.

Benchwork was built with each AmigaDev release[^releases] since rc5, the
oldest one still published, in two configurations: benchwork-040, with
`-O2 -m68040 -m68881`, runs on a 68040, and benchwork-000, with
`-O2 -m68000` and soft float, runs on a 68000. The numbers
are in [tables on a separate page](gcc-releases-raw.md), and the
[history](#history-of-notable-performance-changes) at the end lists the
changes that affected performance.

## Application workloads

The charts plot the time of each benchmark, so lower is better. They omit
the releases in which no benchmark changed by more than 2% from the
previous release, except the latest one. They also omit rc19, which
generates the same code as rc20. The vertical axes are logarithmic, so equal
slopes are equal percentage changes.

### 68040 (FPU)

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68040 --fpu --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

The releases up to rc17 also need `--fpsp` (see [Timing](README.md#timing)).

![Time of each application workload in the 16.2 releases from rc5 to rc29, in ms](gcc-releases-040.svg)

### 68000 (soft-float)

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68000" OPT=-O2
volamos --clock-mhz 7.09 --cpu 68000 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

![Time of each application workload in the 16.2 releases on a 68000, in seconds](gcc-releases-000.svg)

## Memory and C library

The copy benchmarks, Dhrystone and the C library functions have separate
charts and geomeans, because their large changes would hide those of the
application workloads.

### 68040 (FPU)

The same runs as the [application workloads](#68040-fpu) on the 68040.

![Time of each memory and C library benchmark in the 16.2 releases from rc5 to rc29, in ms](gcc-releases-memory-040.svg)

### 68000 (soft-float)

The same runs as the [application workloads](#68000-soft-float) on the 68000.

![Time of each memory and C library benchmark in the 16.2 releases on a 68000, in seconds](gcc-releases-memory-000.svg)

## Code size

The charts show the code size (`text`) of a few programs and object files.

rc29 inlines fewer functions at `-O2` when tuning for the 68000, which makes
Benchwork's object files 2.9% smaller there. benchwork-000 is also 2.9% smaller,
and benchwork-040 0.2%. ODFileSystem, built with `-Os`, is 0.4% smaller on the
68000. On the 68020 and 68040, inline string functions make cJSON.o 0.5% larger, and
the other sizes are within 0.1% of rc28's.

### Benchwork and other programs

Each program is built with its default options, except ODFileSystem, which
is built with `-Os`, the default of its ROM version, instead of `-O2`:

| name | description | compiler options |
|---|---|---|
| benchwork-040 | [Benchwork](../README.md), with newlib | `-O2 -m68040 -m68881` |
| benchwork-000 | Benchwork, with newlib and soft float | `-O2 -m68000` |
| objects | the sum of benchwork-040's object files, without libraries | same as benchwork-040 |
| curve25519.o | AmiSSL's [X25519](../third_party/amissl/curve25519.c), mostly 32x32->64 multiplies and additions | same as benchwork-040 |
| pngread.o | libpng's [decoder](../third_party/libpng/pngread.c) | same as benchwork-040 |
| cJSON.o | [cJSON](../third_party/cjson/cJSON.c), the JSON parser and printer | same as benchwork-040 |
| deflate.o | zlib's [compressor](../third_party/zlib/deflate.c) | same as benchwork-040 |
| ODFileSystem | the [CD-ROM filesystem](https://github.com/reinauer/ODFileSystem) v1.0.0-rc1, 68020 version | `-Os -m68020 -msoft-float -mregparm=2` |
| p96cts[^p96cts] | the [Picasso96 test suite](https://github.com/codewiz/p96cts) v1.2, with libnix | `-O3 -flto -m68020-60` |

![Code size of each program and object in the 16.2 releases from rc5 to rc29, in bytes](gcc-releases-size-040.svg)

### 68000 (soft-float)

The same Benchwork object files, built with `-m68000`, and the 68000 version
of ODFileSystem, built with `-Os -m68000 -msoft-float -mregparm=2`. In rc27,
inlining the 64-bit multiplications made curve25519.o 21% larger and x25519
2.7 times as fast.

![Code size of Benchwork, its objects and ODFileSystem built for the 68000 in the 16.2 releases, in bytes](gcc-releases-size-000.svg)

## History of notable performance changes

On the 68040 unless otherwise noted. The percentages for the 68040 up to rc28 were
measured when each release came out, with volamos versions that had other timings
than the one of the tables:

- rc11: LRA is the default register allocator, and small constant-size
  copies are inlined.
- rc12: the basic block reordering pass duplicates fewer blocks, which makes
  Benchwork 6% smaller.
- rc14: Bebbo's code generation changes: instruction costs, `dbra` loops and
  inline block copies.
- rc17: GCC 16.2.1. 64-bit integer operations are split into 32-bit ones.
- rc18: newlib is updated from upstream, with a faster `memmove()`. A 68040
  instruction cost fix speeds up sha512. `-m68020-60` has its own multilibs.
- rc19: doloop loops use `dbne`. `-m68020-60` and `-m68060` inline 32x32->64
  multiplies.
- rc22: newlib is built without multibyte support, which makes Benchwork 8%
  smaller.
- rc25: on the 68020 and later, byte-aligned block copies use long moves.
  memcpy-small and scene-2d take 2% less time.
- rc26: Bebbo's table-driven cost model, tuned with CMA-ES
  (AmigaPorts/gcc#138). zlib-inflate takes 8% less time, but aesgcm takes 8%
  more. sha512 takes 2% more, because its 64-bit values are moved through
  address registers.
- rc27, on the 68000:
  - Division by a constant is replaced with multiplication by its reciprocal,
    and 64-bit multiplication is inlined (AmigaPorts/gcc#260).
  - The soft-float comparisons are in assembly, in libgcc. newlib uses them
    and libgcc's float conversions (AmigaPorts/gcc#262).
  - benchwork-000 is 3.3% larger, and the workloads take 13% less time: x25519
    64%, chacha20poly1305 50%, scene-2d 38%, ftgrays 16% and json-print 12%.
- rc28:
  - At `-O2`, larger functions are inlined, which makes Benchwork's objects
    0.3% larger on the 68040 and 2% on the 68000.
  - Local arrays and structures are word-aligned (AmigaPorts/gcc#305).
    Dhrystone takes 15% less time on the 68040.
  - On the 68020 and later, the temporaries of shifts and logical operations
    are allocated to data registers (AmigaPorts/gcc#291). sha512 takes 9% less
    time, and x25519 38% less at `-Os`.
  - At `-Os`, loops are tested at the bottom, and constant-size blocks are
    copied by a loop instead of `memcpy()` (AmigaPorts/gcc#283).
  - On the 68020 and later, register renaming is enabled at `-O2` and `-Os`.
  - Unrolled memory accesses use post-increment addressing.
  - newlib uses Bebbo's `memmove()`. memmove-small takes 55% less time, and
    memmove-large 23%.
  - For the CPUs without an FPU, newlib is built with `-Os`
    (AmigaPorts/newlib-cygwin#78), which makes Benchwork 5% smaller on the
    68000, except for the functions that programs often call in loops, such
    as `strtod()`, `qsort()` and `malloc()`, which are built with `-O2`
    (AmigaPorts/newlib-cygwin#81). strtod takes 1% more time than with rc27,
    and json-parse and qsort 1% to 2% less.
  - At `-O2`, the workloads take 4.3% less time on the 68040 (sha512 24%,
    nfs3-project 18%, aesgcm 10%; but json-parse takes 5% more) and 2.6% less
    on the 68000 (lha-pack 11%, zlib-inflate 10%, zlib-deflate 8%).
  - At `-Os`, the workloads take 8.2% less time on the 68040 (x25519 40%,
    quantize-floyd 29%) and 2.2% less on the 68000. memcpy-small takes 28%
    and 22% less.
- rc29:
  - On the CPUs without an FPU, float arithmetic and conversions are in libgcc
    instead of the system's math libraries (AmigaPorts/gcc#347,
    AmigaPorts/gcc#349). On the 68000, math-trans takes 26% less time,
    nfs3-project 21%, wipeout-tris 20% and nfs3-clip 16%.
  - The functions for integer multiplications and divisions are faster and take
    their arguments in registers (AmigaPorts/gcc#334, AmigaPorts/gcc#343,
    AmigaPorts/gcc#344). On the 68000, printf takes 22% less time, json-print 19%
    and scene-2d 9%, and at `-Os` x25519 and chacha20poly1305 37%.
  - `strlen()`, `strcmp()` and `strncmp()` are inlined (AmigaPorts/gcc#360).
    json-parse takes 4% less time on the 68040 and 9% on the 68000, and qsort 5% and
    10%. Dhrystone takes 4% more on the 68040.
  - From the 68020 on, overlapping `memmove()`s at a known distance are inlined
    (AmigaPorts/gcc#340). memmove-small takes 65% less time.
  - Fewer functions are inlined at `-O2` when tuning for the 68000
    (AmigaPorts/gcc#339), which makes Benchwork 1.7% smaller there.
  - At `-O2`, the workloads take 6.4% less time on the 68000 and 0.4% less on the
    68040. At `-Os`, they take 10.8% less on the 68000.
  - [From rc28 to rc29](https://github.com/codewiz/benchwork-results/tree/main/since-rc28)
    has the changes of each PR.

[^releases]: The x86_64 Linux tarballs, with newlib, their default runtime.
[^p96cts]: rc5 cannot build p96cts, because it has no libpng for libnix.
