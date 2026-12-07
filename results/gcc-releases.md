# Comparing GCC 16.2 releases

This page is part of the [Benchwork results](README.md), which describe how
the benchmarks are measured.

Benchwork was built with each AmigaPorts release[^releases] since rc5, the
oldest one still published, in two configurations: benchwork-040, with
`-O2 -fomit-frame-pointer -m68040 -m68881`, runs on a 68040, and
benchwork-000, with `-m68000` and soft float, runs on a 68000. The numbers
are in [tables on a separate page](gcc-releases-raw.md), and the
[history](#history-of-notable-performance-changes) at the end lists the
changes that affected performance.

rc28-pre is a preview of the next release: a local build of 2026-12-08, from
AmigaPorts/gcc@4260dc92102 and AmigaPorts/newlib-cygwin@12d399b69.

## Application workloads

The charts plot the time of each benchmark, so lower is better. They omit
the releases in which no benchmark changed by more than 1% from the
previous release, except the latest one. They also omit rc19, which
generates the same code as rc20. The vertical axes are logarithmic, so equal
slopes are equal percentage changes.

### 68040 (FPU)

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT="-O2 -fomit-frame-pointer"
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp-emulate --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

![Time of each application workload in the 16.2 releases from rc5 to rc28-pre, in ms](gcc-releases-040.svg)

### 68000 (soft-float)

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68000" OPT="-O2 -fomit-frame-pointer"
volamos --clock-mhz 7.09 --cpu 68000 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

![Time of each application workload in the 16.2 releases on a 68000, in seconds](gcc-releases-000.svg)

## Memory and C library

The copy benchmarks, Dhrystone and the C library functions have separate
charts and geomeans, because their large changes would hide those of the
application workloads.

### 68040 (FPU)

The same runs as the [application workloads](#68040-fpu) on the 68040.

![Time of each memory and C library benchmark in the 16.2 releases from rc5 to rc28-pre, in ms](gcc-releases-memory-040.svg)

### 68000 (soft-float)

The same runs as the [application workloads](#68000-soft-float) on the 68000.

![Time of each memory and C library benchmark in the 16.2 releases on a 68000, in seconds](gcc-releases-memory-000.svg)

## Code size

The charts show the code size (`text`) of a few programs and object files.

rc28-pre inlines larger functions at `-O2`, which makes Benchwork 8% to 9%
larger: cJSON.o grows by 53% and deflate.o by 22%. Without the additional
inlining, Benchwork's object files would be 0.5% smaller than with rc27. At
`-Os`, they are 0.5% smaller, but the executable is 1.8% larger, because
newlib is built with `-O2`. ODFileSystem, also built with `-Os`, is 0.7%
smaller on the 68000, and the same size on the 68020.

### Benchwork and other programs

Each program is built with its default options, except ODFileSystem, which
is built with `-Os`, the default of its ROM version, instead of `-O2`:

| name | description | compiler options |
|---|---|---|
| benchwork-040 | [Benchwork](../README.md), with newlib | `-O2 -fomit-frame-pointer -m68040 -m68881` |
| benchwork-000 | Benchwork, with newlib and soft float | `-O2 -fomit-frame-pointer -m68000` |
| objects | the sum of benchwork-040's object files, without libraries | same as benchwork-040 |
| curve25519.o | AmiSSL's [X25519](../third_party/amissl/curve25519.c), mostly 32x32->64 multiplies and additions | same as benchwork-040 |
| pngread.o | libpng's [decoder](../third_party/libpng/pngread.c) | same as benchwork-040 |
| cJSON.o | [cJSON](../third_party/cjson/cJSON.c), the JSON parser and printer | same as benchwork-040 |
| deflate.o | zlib's [compressor](../third_party/zlib/deflate.c) | same as benchwork-040 |
| ODFileSystem | the [CD-ROM filesystem](https://github.com/reinauer/ODFileSystem) v1.0.0-rc1, 68020 version | `-Os -m68020 -msoft-float -mregparm=2` |
| p96cts[^p96cts] | the [Picasso96 test suite](https://github.com/codewiz/p96cts) v1.2, with libnix | `-O3 -flto -m68020-60` |

![Code size of each program and object in the 16.2 releases from rc5 to rc28-pre, in bytes](gcc-releases-size-040.svg)

### 68000 (soft-float)

The same Benchwork object files, built with `-m68000`, and the 68000 version
of ODFileSystem, built with `-Os -m68000 -msoft-float -mregparm=2`. In rc27,
inlining the 64-bit multiplications made curve25519.o 21% larger and x25519
2.7 times as fast.

![Code size of Benchwork, its objects and ODFileSystem built for the 68000 in the 16.2 releases, in bytes](gcc-releases-size-000.svg)

## History of notable performance changes

On the 68040 unless otherwise noted:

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
  memcpy-small takes 6% less time, and scene-2d 2%.
- rc26: Bebbo's table-driven cost model, tuned with CMA-ES
  (AmigaPorts/gcc#138). zlib-inflate takes 11% less time and aesgcm 2.8%, but
  sha512 takes 9% more, because its 64-bit values are moved through address
  registers.
- rc27, on the 68000:
  - Division by a constant is replaced with multiplication by its reciprocal,
    and 64-bit multiplication is inlined (AmigaPorts/gcc#260).
  - The soft-float comparisons are in assembly, in libgcc. newlib uses them
    and libgcc's float conversions (AmigaPorts/gcc#262).
  - benchwork-000 is 3.3% larger, and the workloads take 13% less time: x25519
    64%, chacha20poly1305 50%, scene-2d 38%, ftgrays 16% and json-print 12%.
- rc28-pre:
  - At `-O2`, larger functions are inlined, which makes Benchwork 8% larger
    on the 68040 and 9% on the 68000.
  - At `-Os`, loops are tested at the bottom, and constant-size blocks are
    copied by a loop instead of `memcpy()` (AmigaPorts/gcc#283).
  - On the 68020 and later, register renaming is enabled at `-O2` and `-Os`.
  - Unrolled memory accesses use post-increment addressing.
  - newlib uses Bebbo's `memmove()`. memmove-small takes 57% less time, and
    memmove-large 55%.
  - At `-O2`, the workloads take 5.2% less time on the 68040 (nfs3-project
    18%, zlib-deflate 15%, lha-pack 13%) and 4.5% less on the 68000
    (zlib-deflate 17%, lha-pack 13%, scene-2d 12%).
  - At `-Os`, the workloads take 5.8% less time on the 68040 and 2.2% less on
    the 68000. memcpy-small takes 44% and 19% less.

[^releases]: The x86_64 Linux tarballs, with newlib, their default runtime.
    rc28-pre is built locally.
[^p96cts]: rc5 cannot build p96cts, because it has no libpng for libnix.
