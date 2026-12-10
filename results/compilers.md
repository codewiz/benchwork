# Comparing m68k compilers

Part of the [Benchwork results](README.md); see there for how they are
measured.

All runs done with benchwork-040: gcc with `-O2 -m68040 -m68881`, vbcc and
SAS/C with their full optimizers for the 68040 (see the notes under the
table). gcc 6.5 also has `-fomit-frame-pointer`, which is the default in
16.2. Each compiler links its own C library, so the memcpy and memmove rows compare the compiler together with
its runtime.

## Speed relative to gcc 6.5.0b

Each bar is gcc 6.5.0b's time divided by the compiler's, so longer is faster.
gcc builds and runs as below; vbcc and SAS/C build `benchwork-040` with
`make vbcc-release` and `make sasc-release` (see
[Building](../README.md#building)), and run the same way.

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

![Speed of each benchmark relative to gcc 6.5.0b](compilers-040.svg)

Same data in tabular form (time in milliseconds):

| benchmark | 6.5.0b[^gcc6] | 16.2-rc27[^rc27] | vbcc 2026-01-12[^vbcc] | SAS/C 6.58[^sasc] |
|---|---:|---:|---:|---:|
| dhrystone | **422** | 446 (+5.85%) | 473 (+12.08%) | 577 (+36.88%) |
| scene-2d | 1501 | **1058 (-29.52%)** | 2288 (+52.45%) | 3195 (+112.86%) |
| quantize-floyd | 1124 | **900 (-19.90%)** | 1506 (+34.03%) | 1342 (+19.46%) |
| lha-pack | 1987 | 2014 (+1.37%) | **1947 (-1.98%)** | 2115 (+6.48%) |
| lha-unpack | 372 | 369 (-0.76%) | **351 (-5.63%)** | 397 (+6.86%) |
| zlib-deflate | **2099** | 2212 (+5.38%) | 2455 (+16.96%) | 2297 (+9.43%) |
| zlib-inflate | 311 | 321 (+3.01%) | **304 (-2.44%)** | 329 (+5.65%) |
| png-encode | **1588** | 1704 (+7.33%) | 2324 (+46.33%) | 2098 (+32.12%) |
| png-decode | **1345** | 1378 (+2.44%) | 1897 (+41.03%) | 1665 (+23.73%) |
| ftgrays | **856** | 861 (+0.55%) | 1260 (+47.21%) | 914 (+6.81%) |
| memcpy-small | 2574 | **2563 (-0.43%)** | 5662 (+119.94%) | 3546 (+37.75%) |
| memcpy-large | 4661 | **4655 (-0.13%)** | 5567 (+19.44%) | 4832 (+3.67%) |
| memcpy-var-small | 2095 | 2064 (-1.48%) | 2114 (+0.95%) | **1965 (-6.17%)** |
| memcpy-var-large | 6336 | **6329 (-0.11%)** | 7231 (+14.13%) | 6350 (+0.21%) |
| memmove-small | 906 | **904 (-0.21%)** | 2132 (+135.37%) | 1530 (+68.98%) |
| memmove-large | 2459 | **2393 (-2.70%)** | 9685 (+293.79%) | 7291 (+196.44%) |
| json-parse | 516 | 549 (+6.30%) | **501 (-3.06%)** | 889 (+72.22%) |
| json-print | 678 | 648 (-4.50%) | 478 (-29.45%) | **453 (-33.24%)** |
| wipeout-tris | 1907 | **1891 (-0.82%)** | 3171 (+66.27%) | 2383 (+24.99%) |
| strtod[^libc] | **350** | 359 (+2.67%) | wrong output | wrong output |
| printf[^libc] | wrong output | **672** | wrong output | wrong output |
| qsort | 441 | **435 (-1.39%)** | 3859 (+774.25%) | 2491 (+464.40%) |
| math-trans | 45 | 38 (-15.46%) | wrong output | 22 (-50.97%) |
| nfs3-project[^cxx] | 1168 | **1058 (-9.41%)** | not built | not built |
| nfs3-clip[^cxx] | 1023 | **965 (-5.66%)** | not built | not built |
| sha512[^longlong] | 7657 | **6192 (-19.14%)** | 10476 (+36.81%) | not built |
| aesgcm[^longlong] | 1350 | **1181 (-12.54%)** | 3414 (+152.84%) | not built |
| chacha20poly1305[^longlong] | **419** | 440 (+4.95%) | 1023 (+143.96%) | not built |
| x25519[^longlong] | **1190** | 1263 (+6.11%) | failed | not built |
| **GEOMEAN** | **1054** | **1026 (-2.60%)** | | **1360 (+29.11%)** |

[^gcc6]: gcc 6.5.0b 20260819091705, with newlib, built from AmigaPorts'
    m68k-amigaos-gcc at f34b4e1, whose gcc 6 fixes include one for a
    miscompile of zlib's deflate. (Its `--version` says `AmigaDev
    v16.2-rc18-21-gf34b4e1`, the toolchain tree's own version.)
[^rc27]: `m68k-amigaos-gcc (AmigaDev 16.2-rc27) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^vbcc]: vbcc from Volker Barthelmann's source release of 2026-01-12, as
    16.2-rc20 ships it (it reports `vbcc V0.9i pre`), with rc18's vc, vc.lib,
    m040.lib and amiga.lib: `make vbcc-release`, that is `vc +aos68k -O3
    -cpu=68040 -fpu=68040`. Only `-O3` inlines, unrolls and optimizes
    across functions. Wipeout's kernel.c is built at `-O2`, as `-O3` crashes
    vbcc on it. x25519 fails its self-test (miscompiled from `-O1` up).
[^sasc]: SAS/C 6.58, `make sasc-release`: `CPU=68040 MATH=68881` with
    `OPTIMIZE OPTIMIZERTIME OPTIMIZERINLINELOCAL OPTIMIZERSCHEDULER` and the
    optimizer depths at 8, `PARAMETERS=REGISTERS CODE=FAR DATA=FAR`, linked
    with scm040.lib, sc.lib and amiga.lib.
[^cxx]: The NFS3 kernels are C++, which of these compilers only gcc builds.
    The geomean of this table leaves them out, so that it covers the same
    benchmarks for every compiler; the other tables include them.
[^longlong]: SHA-512, GHASH, Poly1305 and X25519 are built on 64-bit
    integers, and SAS/C 6.58 has no `long long`. The geomean of this table
    leaves them out as it does the NFS3 kernels.
[^libc]: The C libraries of SAS/C 6.58 and of gcc 6.5 read or print some of
    the numbers wrong, which the checks of these benchmarks catch. The
    geomean of this table leaves them out too.
