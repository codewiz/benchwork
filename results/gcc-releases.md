# Comparing GCC 16.2 releases

This page is part of the [Benchwork results](README.md), which describe how
the benchmarks are measured.

Benchwork was built with each AmigaPorts release[^releases] since rc5, the
oldest one still published, in two configurations: benchwork-040, with
`-O2 -fomit-frame-pointer -m68040 -m68881`, runs on a 68040, and
benchwork-000, with `-m68000` and soft float, runs on a 68000. The tables
behind the charts are on [a separate page](gcc-releases-raw.md), and the
[history](#history-of-notable-performance-changes) at the end lists the
releases that changed them.

rc28-pre is a provisional preview of the next release: a local build of
2026-12-07, with two changes that are still in review, AmigaPorts/gcc#285 and
AmigaPorts/newlib-cygwin#76.

## Application workloads

The charts plot the time of each benchmark, so lower is better. They omit
the releases in which no benchmark changed by more than 1% from the
previous release, except the latest one; rc20 stands in for rc19, which
generates the same code. The vertical axes are logarithmic, so equal slopes
are equal percentage changes.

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

The copy benchmarks, Dhrystone and the C library functions have charts of
their own, with their own geomean, so that their large swings do not hide
the application workloads.

### 68040 (FPU)

The same runs as the [application workloads](#68040-fpu) on the 68040.

![Time of each memory and C library benchmark in the 16.2 releases from rc5 to rc28-pre, in ms](gcc-releases-memory-040.svg)

### 68000 (soft-float)

The same runs as the [application workloads](#68000-soft-float) on the 68000.

![Time of each memory and C library benchmark in the 16.2 releases on a 68000, in seconds](gcc-releases-memory-000.svg)

## Code size

The charts show the size of the code (`text`) that each release generates
for a few programs and objects, each built the same way in every release.

rc28-pre inlines larger functions at `-O2`, which makes Benchwork 8% to 9%
larger: cJSON.o grows by 53% and deflate.o by 22%. Without that, Benchwork's
own code would be 0.5% smaller than with rc27. In a program built with `-Os`,
only the libraries built with `-O2`, such as newlib, are larger.

### Benchwork and other programs

![Code size of each program and object in the 16.2 releases from rc5 to rc28-pre, in bytes](gcc-releases-size-040.svg)

- **benchwork-040**: [Benchwork](../README.md) built with
  `-O2 -fomit-frame-pointer -m68040 -m68881` and linked with newlib.
- **benchwork-000**: the same program built for the 68000 with `-m68000`
  and soft float.
- **objects**: the sum of benchwork-040's own objects, without the libraries
  they link against, so that only the compiler's output for Benchwork's
  sources counts.
- **curve25519.o**: AmiSSL's [X25519](../third_party/amissl/curve25519.c),
  which computes with 32x32->64 multiplies and carries over ten 26-bit
  limbs.
- **pngread.o**: libpng's [decoder](../third_party/libpng/pngread.c).
- **cJSON.o**: [cJSON](../third_party/cjson/cJSON.c), the parser and printer
  of the JSON benchmarks.
- **deflate.o**: zlib's [compressor](../third_party/zlib/deflate.c).
- **ODFileSystem**: the [CD-ROM filesystem](https://github.com/reinauer/ODFileSystem)
  handler at v1.0.0-beta3, built with `make amiga AMIGA_OPT=-Os`, which
  optimizes its normal build for size, as its ROM build is by default.
- **p96cts**: the [Picasso96 test suite](https://github.com/codewiz/p96cts)
  at v1.0.1, built with its own `-O3 -m68020-60` and libnix. rc5 cannot
  build it, because it has no libpng for libnix.

### 68000 (soft-float)

The same Benchwork objects built for the 68000 with `-m68000`. rc27 made
curve25519.o 21% larger with its 64-bit products inline, which made x25519
2.7 times as fast.

![Code size of Benchwork and its objects built for the 68000 in the 16.2 releases, in bytes](gcc-releases-size-000.svg)

## History of notable performance changes

On the 68040 unless otherwise noted:

- rc11: LRA is the default register allocator, and small constant-size
  copies are inlined.
- rc12: block duplication in the reordering pass is bounded, which makes the
  program 6% smaller.
- rc14: Bebbo's code generation work (costs, dbra, inline block copies).
- rc17: GCC 16.2.1, and 64-bit integer operations split into 32-bit ones.
- rc18: a merge of upstream newlib, with a faster `memmove()`; a 68040 cost
  fix for sha512; and the `-m68020-60` multilibs.
- rc19: doloop loops end in `dbne`, and `-m68020-60` and `-m68060` inline
  32x32->64 multiplies.
- rc22: newlib is built without multibyte support, which makes the program
  8% smaller.
- rc25: from the 68020 on, byte-aligned block copies use long moves.
  memcpy-small is 6% faster, and scene-2d 2%.
- rc26: Bebbo's table-driven cost model, tuned with CMA-ES
  (AmigaPorts/gcc#138). zlib-inflate is 11% and aesgcm 2.8% faster, but
  sha512 9% slower, because its 64-bit halves move through address registers.
- rc27: on the 68000, a division or remainder by a constant multiplies by
  its reciprocal, and a 64-bit product is inline, instead of a call
  (AmigaPorts/gcc#260); libgcc has the soft-float compares, in assembly, and
  newlib takes them and the float conversions from it (AmigaPorts/gcc#262).
  On the 68000, benchwork-000 is 13% faster and 3.3% larger: x25519 64%
  faster, chacha20poly1305 50%, scene-2d 38%, ftgrays 16% and json-print
  12%.
- rc28-pre: at `-O2`, larger functions are inlined early, which makes the
  program 8% larger; from the 68020 on, the register renaming pass runs at
  `-O2` and `-Os`; unrolled accesses use post-increment addressing; and newlib
  has Bebbo's `memmove()`. The workloads take 5.2% less time on the 68040:
  nfs3-project 18%, zlib-deflate 15% and lha-pack 13%. memmove-small and
  memmove-large take 55% to 57% less. On the 68000, the workloads take 4.5%
  less time: zlib-deflate 17%, lha-pack 13% and scene-2d 12%.

[^releases]: The released x86_64 Linux tarballs, with their default newlib
    runtime, except for rc28-pre.
