# Comparing m68k compilers

Part of the [Benchwork results](README.md); see there for how they are
measured.

All runs done with benchwork-040: gcc with `-O2 -m68040 -m68881`, vbcc and
SAS/C with their full optimizers for the 68040 (see the notes under the
table). gcc 6.5 also has `-fomit-frame-pointer`, which is the default in
16.2. Each compiler links its own C library, so the memcpy and memmove rows
compare the compiler together with its runtime.

There are two builds of gcc 6.5.0b: AmigaPorts' of August 2026, the
reference, and bebbo's own of December 2026, whose 68k cost tables have
been tuned since. bebbo's is 6.5% faster, and 16.2-rc28 9.8%.

## Speed relative to gcc 6.5.0b

Each bar is the time of AmigaPorts' gcc 6.5.0b divided by the compiler's, so
longer is faster.
gcc builds and runs as below; vbcc and SAS/C build `benchwork-040` with
`make vbcc-release` and `make sasc-release` (see
[Building](../README.md#building)), and run the same way.

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

![Speed of each benchmark relative to gcc 6.5.0b](compilers-040.svg)

Same data in tabular form (time in milliseconds):

| benchmark | 6.5.0b[^gcc6] | 6.5.0b bebbo[^bebbo] | 16.2-rc28[^rc28] | vbcc 2026-01-12[^vbcc] | SAS/C 6.58[^sasc] |
|---|---:|---:|---:|---:|---:|
| dhrystone | 422 | 436 (+3.41%) | **375 (-11.08%)** | 473 (+12.08%) | 576 (+36.50%) |
| scene-2d | 1501 | **1026 (-31.66%)** | 1043 (-30.52%) | 2288 (+52.45%) | 3195 (+112.85%) |
| quantize-floyd | 1124 | 936 (-16.74%) | **901 (-19.85%)** | 1506 (+34.04%) | 1343 (+19.48%) |
| lha-pack | 1992 | **1818 (-8.73%)** | 1874 (-5.91%) | 1948 (-2.23%) | 2118 (+6.29%) |
| lha-unpack | 372 | 357 (-4.09%) | 368 (-1.13%) | **352 (-5.34%)** | 397 (+6.86%) |
| zlib-deflate | 2096 | **2022 (-3.54%)** | 2142 (+2.18%) | 2454 (+17.10%) | 2297 (+9.58%) |
| zlib-inflate | 311 | 312 (+0.16%) | 313 (+0.49%) | **304 (-2.42%)** | 329 (+5.66%) |
| png-encode | **1585** | 1597 (+0.76%) | 1686 (+6.40%) | 2325 (+46.72%) | 2097 (+32.34%) |
| png-decode | 1345 | **1321 (-1.79%)** | 1358 (+0.94%) | 1896 (+40.96%) | 1668 (+23.99%) |
| ftgrays | **861** | 873 (+1.38%) | 869 (+0.92%) | 1253 (+45.52%) | 931 (+8.13%) |
| memcpy-small | 2567 | 2738 (+6.68%) | **2557 (-0.36%)** | 5668 (+120.84%) | 3564 (+38.85%) |
| memcpy-large | 4660 | 4660 (+0.01%) | **4654 (-0.12%)** | 5570 (+19.52%) | 4829 (+3.63%) |
| memcpy-var-small | 2106 | 2119 (+0.62%) | 2101 (-0.27%) | 2114 (+0.38%) | **1983 (-5.86%)** |
| memcpy-var-large | 6342 | 6335 (-0.11%) | **6327 (-0.23%)** | 7233 (+14.06%) | 6349 (+0.12%) |
| memmove-small | 906 | 490 (-45.94%) | **406 (-55.19%)** | 2132 (+135.38%) | 1530 (+68.98%) |
| memmove-large | 2460 | 1883 (-23.44%) | **1855 (-24.59%)** | 9686 (+293.72%) | 7292 (+196.39%) |
| sort-long | 1044 | 1024 (-1.96%) | 1006 (-3.68%) | **1001 (-4.13%)** | 1163 (+11.37%) |
| json-parse | 528 | 624 (+18.13%) | 572 (+8.22%) | **508 (-3.85%)** | 880 (+66.68%) |
| json-print | 691 | 686 (-0.67%) | 647 (-6.33%) | 477 (-30.96%) | **458 (-33.71%)** |
| wipeout-tris | 1916 | **1843 (-3.85%)** | 1890 (-1.37%) | 3173 (+65.59%) | 2368 (+23.59%) |
| strtod[^libc] | **352** | 363 (+3.24%) | 366 (+4.06%) | wrong output | wrong output |
| printf[^libc] | wrong output | wrong output | **659** | wrong output | wrong output |
| qsort | 441 | 449 (+1.80%) | **435 (-1.50%)** | 3859 (+774.31%) | 2491 (+464.49%) |
| math-trans | 47 | 43 (-8.32%) | 30 (-35.63%) | wrong output | 23 (-51.95%) |
| nfs3-project[^cxx] | 1168 | **838 (-28.27%)** | 864 (-26.04%) | not built | not built |
| nfs3-clip[^cxx] | 1069 | **914 (-14.51%)** | 954 (-10.71%) | not built | not built |
| sha512[^longlong] | 7676 | 5414 (-29.47%) | **4731 (-38.36%)** | 10390 (+35.36%) | not built |
| aesgcm[^longlong] | 1363 | 1092 (-19.88%) | **1069 (-21.59%)** | 3403 (+149.61%) | not built |
| chacha20poly1305[^longlong] | 420 | **408 (-2.64%)** | 418 (-0.39%) | 1023 (+143.88%) | not built |
| x25519[^longlong] | **1188** | failed | 1243 (+4.65%) | failed | not built |
| **GEOMEAN** | **1057** | **989 (-6.49%)** | **954 (-9.75%)** | | **1353 (+27.96%)** |

[^gcc6]: gcc 6.5.0b 20260819091705, with newlib, built from AmigaPorts'
    m68k-amigaos-gcc at f34b4e1, whose gcc 6 fixes include one for a
    miscompile of zlib's deflate. (Its `--version` says `AmigaDev
    v16.2-rc18-21-gf34b4e1`, the toolchain tree's own version.)
[^bebbo]: gcc 6.5.0b 20261210095225, with newlib: the `amiga6` branch of
    [bebbo's gcc](https://franke.ms/git/bebbo/gcc) at 1d62ed3871, built with
    amiga-gcc 5977ff5. x25519 fails its self-test because curve25519.c is
    miscompiled at `-O2 -m68040`. It passes at `-O1` and `-Os`, and at `-O2`
    with `-fno-peephole2`.
[^rc28]: `m68k-amigaos-gcc (AmigaDev 16.2-rc28) 16.2.1b 20261010182711`,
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
