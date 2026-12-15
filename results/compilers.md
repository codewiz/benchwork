# Comparing m68k compilers

Part of the [Benchwork results](README.md), which explain how the times are
measured.

Each compiler builds Benchwork for the 68040 twice, optimized for speed and
for size. There are two builds of gcc 6.5.0b. All percentages are relative to
the AmigaPorts build of August 2026. bebbo's build of December 2026 has newer
68k cost tables.

gcc 16.2-rc28 generates the fastest and the smallest code: it takes 9.8% less
time than the reference, and its code is 3.4% smaller. bebbo's gcc 6.5.0b is
second in both, with 6.9% less time and 1.7% smaller code.

## Speed relative to gcc 6.5.0b

gcc uses `-O2 -m68040 -m68881`. gcc 6.5 also needs `-fomit-frame-pointer`,
which is the default in 16.2. vbcc and SAS/C use their highest optimization
settings, listed below the table.

Each compiler links its own C library, so the memcpy, memmove, strtod,
printf, qsort and math-trans benchmarks also measure the library.

Each bar shows the speed relative to the AmigaPorts build of gcc 6.5.0b, so
longer is faster. These commands build and run the gcc versions:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

`make vbcc-release` and `make sasc-release` build the vbcc and SAS/C versions
(see [Building](../README.md#building)), which run with the same volamos
options.

![Speed of each benchmark relative to gcc 6.5.0b](compilers-040.svg)

The times in milliseconds, and the code size in bytes:

| benchmark | 6.5.0b[^gcc6] | 6.5.0b bebbo[^bebbo] | 16.2-rc28[^rc28] | vbcc 2026-01-12[^vbcc] | SAS/C 6.58[^sasc] |
|---|---:|---:|---:|---:|---:|
| dhrystone | 422 | 436 (+3.41%) | **375 (-11.08%)** | 473 (+12.08%) | 576 (+36.50%) |
| scene-2d | 1501 | **1026 (-31.66%)** | 1043 (-30.52%) | 2288 (+52.45%) | 3195 (+112.85%) |
| quantize-floyd | 1124 | 936 (-16.73%) | **901 (-19.85%)** | 1506 (+34.04%) | 1343 (+19.48%) |
| lha-pack | 1992 | **1812 (-9.06%)** | 1874 (-5.91%) | 1948 (-2.23%) | 2118 (+6.29%) |
| lha-unpack | 372 | 357 (-3.91%) | 368 (-1.13%) | **352 (-5.34%)** | 397 (+6.86%) |
| zlib-deflate | 2096 | **2021 (-3.56%)** | 2142 (+2.18%) | 2454 (+17.10%) | 2297 (+9.58%) |
| zlib-inflate | 311 | 312 (+0.14%) | 313 (+0.49%) | **304 (-2.42%)** | 329 (+5.66%) |
| png-encode | **1585** | 1595 (+0.63%) | 1686 (+6.40%) | 2325 (+46.72%) | 2097 (+32.34%) |
| png-decode | 1345 | **1322 (-1.77%)** | 1358 (+0.94%) | 1896 (+40.96%) | 1668 (+23.99%) |
| ftgrays | **861** | 878 (+2.01%) | 869 (+0.92%) | 1253 (+45.52%) | 931 (+8.13%) |
| memcpy-small | 2567 | 2738 (+6.69%) | **2557 (-0.36%)** | 5668 (+120.84%) | 3564 (+38.85%) |
| memcpy-large | 4660 | 4660 (+0.01%) | **4654 (-0.12%)** | 5570 (+19.52%) | 4829 (+3.63%) |
| memcpy-var-small | 2106 | 2096 (-0.50%) | 2101 (-0.27%) | 2114 (+0.38%) | **1983 (-5.86%)** |
| memcpy-var-large | 6342 | 6347 (+0.08%) | **6327 (-0.23%)** | 7233 (+14.06%) | 6349 (+0.12%) |
| memmove-small | 906 | 490 (-45.94%) | **406 (-55.19%)** | 2132 (+135.38%) | 1530 (+68.98%) |
| memmove-large | 2460 | 1884 (-23.43%) | **1855 (-24.59%)** | 9686 (+293.72%) | 7292 (+196.39%) |
| sort-long | 1044 | 1024 (-1.96%) | 1006 (-3.68%) | **1001 (-4.13%)** | 1163 (+11.37%) |
| json-parse | 528 | 605 (+14.49%) | 572 (+8.22%) | **508 (-3.85%)** | 880 (+66.68%) |
| json-print | 691 | 694 (+0.44%) | 647 (-6.33%) | 477 (-30.96%) | **458 (-33.71%)** |
| wipeout-tris | 1916 | **1848 (-3.60%)** | 1890 (-1.37%) | 3173 (+65.59%) | 2368 (+23.59%) |
| strtod[^libc] | **352** | 369 (+4.94%) | 366 (+4.06%) | wrong output | wrong output |
| printf[^libc] | wrong output | wrong output | **659** | wrong output | wrong output |
| qsort | 441 | 449 (+1.79%) | **435 (-1.50%)** | 3859 (+774.31%) | 2491 (+464.49%) |
| math-trans | 47 | 40 (-15.31%) | 30 (-35.63%) | wrong output | 23 (-51.95%) |
| nfs3-project[^cxx] | 1168 | **838 (-28.27%)** | 864 (-26.04%) | not built | not built |
| nfs3-clip[^cxx] | 1069 | **914 (-14.53%)** | 954 (-10.71%) | not built | not built |
| sha512[^longlong] | 7676 | 5401 (-29.63%) | **4731 (-38.36%)** | 10390 (+35.36%) | not built |
| aesgcm[^longlong] | 1363 | 1077 (-21.02%) | **1069 (-21.59%)** | 3403 (+149.61%) | not built |
| chacha20poly1305[^longlong] | 420 | **408 (-2.64%)** | 418 (-0.39%) | 1023 (+143.88%) | not built |
| x25519[^longlong] | **1188** | 1353 (+13.96%) | 1243 (+4.65%) | failed | not built |
| **GEOMEAN** | **1057** | **984 (-6.92%)** | **954 (-9.75%)** | | **1353 (+27.96%)** |
| **CODE SIZE**[^size] | 244844 | 291204 (+18.93%) | 250608 (+2.35%) | 328084 (+34.00%) | 213432 (-12.83%) |

## Code size

The size in bytes of the code and constant data, with each compiler
optimizing for size:

- gcc: `-Os -m68040 -m68881`, with `-fomit-frame-pointer` for gcc 6.5.
- vbcc: `-O1 -size`, which generates smaller code than `-O2 -size` and
  `-O3 -size`.
- SAS/C: `OPTIMIZERSIZE` instead of `OPTIMIZERTIME` and `OPTIMIZERSCHEDULER`.

The sizes don't include the C libraries. The total doesn't include AmiSSL and
the NFS3 kernels, which some of the compilers can't build.

| component | 6.5.0b | 6.5.0b bebbo | 16.2-rc28 | vbcc 2026-01-12 | SAS/C 6.58 |
|---|---:|---:|---:|---:|---:|
| libpng | 109568 | 107312 (-2.1%) | **105472 (-3.7%)** | 133508 (+21.8%) | 112136 (+2.3%) |
| zlib | 34876 | 34360 (-1.5%) | **33276 (-4.6%)** | 40040 (+14.8%) | 34104 (-2.2%) |
| cJSON | 9704 | 9600 (-1.1%) | **9264 (-4.5%)** | 12944 (+33.4%) | 10432 (+7.5%) |
| LHa | 8948 | 8672 (-3.1%) | **8416 (-5.9%)** | 10796 (+20.7%) | 8796 (-1.7%) |
| FreeType's ftgrays | 4124 | 4132 (+0.2%) | **4056 (-1.6%)** | 5644 (+36.9%) | 4348 (+5.4%) |
| Dhrystone | 1392 | 1380 (-0.9%) | **1280 (-8.0%)** | 1832 (+31.6%) | 1300 (-6.6%) |
| Wipeout's kernel | 544 | **512 (-5.9%)** | **512 (-5.9%)** | 2144 (+294.1%) | 600 (+10.3%) |
| Benchwork's own code | 39208 | **38840 (-0.9%)** | 38920 (-0.7%) | 46160 (+17.7%) | 40788 (+4.0%) |
| AmiSSL | 96332 | 88460 (-8.2%) | **86084 (-10.6%)** | 147656 (+53.3%) | not built |
| NFS3 kernels | 3264 | **3164 (-3.1%)** | 3308 (+1.3%) | not built | not built |
| **TOTAL** | 208364 | 204808 (-1.7%) | **201196 (-3.4%)** | 253068 (+21.5%) | 212504 (+2.0%) |

[^gcc6]: gcc 6.5.0b 20260819091705 with newlib, built from AmigaPorts'
    m68k-amigaos-gcc at f34b4e1. `--version` also shows `AmigaDev
    v16.2-rc18-21-gf34b4e1`, the version of the toolchain sources.
[^bebbo]: gcc 6.5.0b 20261210095225, built from the `amiga6` branch of
    [bebbo's gcc](https://franke.ms/git/bebbo/gcc) at c2014014d7
    (2026-12-15) with amiga-gcc 67eb02b, and linked with the prebuilt newlib
    of amiga-gcc.
[^rc28]: `m68k-amigaos-gcc (AmigaDev 16.2-rc28) 16.2.1b 20261010182711`, with
    newlib.
[^vbcc]: The vbcc source release of 2026-01-12 (`vbcc V0.9i pre`) from
    16.2-rc20, with the `vc` driver and libraries from 16.2-rc18. The options
    are `+aos68k -O3 -cpu=68040 -fpu=68040`. Wipeout's kernel.c is built at
    `-O2`, because vbcc crashes on it at `-O3`. vbcc miscompiles x25519 from
    `-O1` up, so its self-test fails. vbcc has no geomean, because its check
    value for math-trans differs.
[^sasc]: The options are `CPU=68040 MATH=68881 OPTIMIZE OPTIMIZERTIME
    OPTIMIZERINLINELOCAL OPTIMIZERSCHEDULER OPTIMIZERCOMPLEXITY=8
    OPTIMIZERDEPTH=8 OPTIMIZERRECURDEPTH=8 PARAMETERS=REGISTERS CODE=FAR
    DATA=FAR`. The libraries are scm040.lib, sc.lib and amiga.lib.
[^libc]: The strtod functions of vbcc and SAS/C read some numbers wrong, and
    the printf functions of gcc 6.5, vbcc and SAS/C print some wrong. The
    geomean doesn't include these two benchmarks.
[^cxx]: The NFS3 kernels are C++, and only gcc builds them. The geomean
    doesn't include them.
[^longlong]: These benchmarks use 64-bit integers, which SAS/C 6.58 doesn't
    support. The geomean doesn't include them.
[^size]: The size of the same files as the total in [Code size](#code-size),
    but optimized for speed.
