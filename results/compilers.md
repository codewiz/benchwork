# Comparing m68k compilers

Part of the [Benchwork results](README.md), which explain how the times are
measured.

Each compiler builds Benchwork optimized for speed, for the 68040 and the
68000, and optimized for size, for the 68040. The baseline of all percentages
is the last gcc 6.5.0b of AmigaDev. The numbers are in
[tables on a separate page](compilers-raw.md).

bebbo's gcc 6.5.0b generates the fastest code for the benchmarks that all
compilers can build: it takes 15.1% less time than the baseline on the 68040,
and 16.1% less on the 68000. gcc 16.2-rc29 is second, with 12.2% and 13.4%
less. It generates the smallest code, 3.4% smaller than the baseline; bebbo's
is 1.7% smaller.

These numbers don't include the benchmarks with 64-bit integers, C++ code,
`strtod()` and `printf()`, which not every compiler can build or get right. With them,
gcc 16.2-rc29 takes 1.1% less time than bebbo's gcc on the 68000, and 2.8% more on
the 68040. On the 68000, it leads in everything that calculates with floats
(wipeout-tris, NFS3, math-trans, printf), and bebbo's gcc in scene-2d,
quantize-floyd and zlib.

## Compilers

- **gcc 6.5.0b AmigaDev**, the baseline: `m68k-amigaos-gcc (AmigaDev
  amiga6-g0a5f82c43) 6.5.0b 20260819091705` with newlib, from the Docker image
  [stefanreinauer/amiga-gcc:gcc-v6.5.0b-20261119](https://hub.docker.com/r/stefanreinauer/amiga-gcc/tags?name=gcc-v6.5.0b).
  It's built from the `amiga6` branch of AmigaPorts/gcc at
  [0a5f82c43](https://github.com/AmigaPorts/gcc/commit/0a5f82c43)
  (2026-11-01).
- **gcc 6.5.0b bebbo**: gcc 6.5.0b 20261210095225, built from the `amiga6`
  branch of [bebbo's gcc](https://franke.ms/git/bebbo/gcc) at 2a73a8d0fb
  (2026-12-16) with amiga-gcc d6c2f35, and linked with the prebuilt newlib of
  amiga-gcc. It has newer 68k cost tables and optimizations than the baseline.
- **gcc 16.2-rc29**: `m68k-amigaos-gcc (AmigaDev 16.2-rc29) 16.2.1b
  20261010182711`, with newlib.
- **vbcc**: the source release of 2026-01-12 (`vbcc V0.9i pre`) from
  16.2-rc20, with the `vc` driver and libraries from 16.2-rc18.
- **SAS/C 6.58**, with sc.lib, amiga.lib, and scm040.lib for the 68040 or
  scmieee.lib for the 68000.

## Speed relative to AmigaDev's gcc 6.5.0b

Each compiler optimizes for speed:

- gcc: `-O2`, with `-fomit-frame-pointer` for gcc 6.5. It's the default in
  16.2.
- vbcc: `+aos68k -O3`, with `-cpu=68040 -fpu=68040` or `-cpu=68000`. Wipeout's
  kernel.c is built at `-O2`, because vbcc crashes on it at `-O3`.
- SAS/C: `OPTIMIZE OPTIMIZERTIME OPTIMIZERINLINELOCAL OPTIMIZERSCHEDULER
  OPTIMIZERCOMPLEXITY=8 OPTIMIZERDEPTH=8 OPTIMIZERRECURDEPTH=8
  PARAMETERS=REGISTERS CODE=FAR DATA=FAR`, with `CPU=68040 MATH=68881` or
  `CPU=68000 MATH=IEEE`.

Each compiler links its own C library, so the memcpy, memmove, strtod,
printf, qsort and math-trans benchmarks also measure the library.

Each bar shows the speed relative to the baseline, so longer is faster. The
geomean doesn't include the benchmarks that some of the compilers can't build
or get wrong: the notes below the [tables](compilers-raw.md) explain each one.

### 68040

These commands build and run the gcc versions:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68040 --fpu --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

The two gcc 6.5 versions also need `--fpsp`, because they use an FPU
instruction that the 68040 doesn't have. volamos emulates it in no time.

`make vbcc-release` and `make sasc-release` build the vbcc and SAS/C versions
(see [Building](../README.md#building)), which run with the same volamos
options.

![Speed of each benchmark on the 68040 relative to AmigaDev's gcc 6.5.0b](compilers-040.svg)

### 68000 (soft-float)

The 68000 has no FPU and no 32-bit multiply or divide, so these builds also
measure the functions that each compiler calls for them:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68000" OPT=-O2
volamos --clock-mhz 7.09 --cpu 68000 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

![Speed of each benchmark on the 68000 relative to AmigaDev's gcc 6.5.0b](compilers-000.svg)

## Code size

The size in bytes of the code and constant data, with each compiler
optimizing for size:

- gcc: `-Os -m68040 -m68881`, with `-fomit-frame-pointer` for gcc 6.5.
- vbcc: `-O1 -size`, which generates smaller code than `-O2 -size` and
  `-O3 -size`.
- SAS/C: `OPTIMIZERSIZE` instead of `OPTIMIZERTIME` and `OPTIMIZERSCHEDULER`.

The sizes don't include the C libraries, nor AmiSSL and the NFS3 kernels,
which some of the compilers can't build. The
[table](compilers-raw.md#code-size) has the size of each component.

![Code size with each compiler optimizing for size, relative to AmigaDev's gcc 6.5.0b](compilers-size-040.svg)
