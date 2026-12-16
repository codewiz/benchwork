# Comparing m68k compilers

Part of the [Benchwork results](README.md), which explain how the times are
measured.

Each compiler builds Benchwork optimized for speed, for the 68040 and the
68000, and optimized for size, for the 68040.

The baseline of all percentages is the last gcc 6.5.0b of AmigaDev, built
from the `amiga6` branch at
[0a5f82c43](https://github.com/AmigaPorts/gcc/commit/0a5f82c43) (2026-11-01),
from the Docker image `stefanreinauer/amiga-gcc:gcc-v6.5.0b-20261119`. The
other gcc 6.5.0b is bebbo's, of December 2026, which has newer 68k cost
tables.

On the 68040, gcc 16.2-rc28 generates the fastest and the smallest code: it
takes 9.1% less time than the baseline, and its code is 3.4% smaller. bebbo's
gcc 6.5.0b is second in both, with 6.3% less time and 1.7% smaller code. On
the 68000, the two are equally fast: gcc 16.2-rc28 takes 9.4% less time than
the baseline, and bebbo's gcc 9.3%.

## Speed relative to AmigaDev's gcc 6.5.0b

gcc uses `-O2`. gcc 6.5 also needs `-fomit-frame-pointer`, which is the
default in 16.2. vbcc and SAS/C use their highest optimization settings,
listed below the tables.

Each compiler links its own C library, so the memcpy, memmove, strtod,
printf, qsort and math-trans benchmarks also measure the library.

Each bar shows the speed relative to the baseline, so longer is faster.

### 68040

These commands build and run the gcc versions:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

`make vbcc-release` and `make sasc-release` build the vbcc and SAS/C versions
(see [Building](../README.md#building)), which run with the same volamos
options.

![Speed of each benchmark on the 68040 relative to AmigaDev's gcc 6.5.0b](compilers-040.svg)

The times in milliseconds, and the code size in bytes:

| benchmark | 6.5.0b AmigaDev[^gcc6] | 6.5.0b bebbo[^bebbo] | 16.2-rc28[^rc28] | vbcc 2026-01-12[^vbcc] | SAS/C 6.58[^sasc] |
|---|---:|---:|---:|---:|---:|
| dhrystone | 422 | 436 (+3.41%) | **375 (-11.08%)** | 473 (+12.07%) | 576 (+36.50%) |
| scene-2d | 1501 | **1026 (-31.66%)** | 1043 (-30.51%) | 2288 (+52.46%) | 3195 (+112.86%) |
| quantize-floyd | 1124 | 936 (-16.75%) | **901 (-19.88%)** | 1506 (+34.00%) | 1343 (+19.45%) |
| lha-pack | 1983 | **1812 (-8.65%)** | 1874 (-5.49%) | 1948 (-1.79%) | 2118 (+6.76%) |
| lha-unpack | 372 | 357 (-4.05%) | 368 (-1.28%) | **352 (-5.48%)** | 397 (+6.70%) |
| zlib-deflate | 2097 | **2021 (-3.62%)** | 2142 (+2.12%) | 2454 (+17.03%) | 2297 (+9.52%) |
| zlib-inflate | 311 | 312 (+0.13%) | 313 (+0.48%) | **304 (-2.43%)** | 329 (+5.65%) |
| png-encode | **1588** | 1595 (+0.45%) | 1686 (+6.21%) | 2325 (+46.47%) | 2097 (+32.11%) |
| png-decode | 1325 | **1322 (-0.26%)** | 1358 (+2.49%) | 1896 (+43.13%) | 1668 (+25.89%) |
| ftgrays | 874 | 878 (+0.49%) | **869 (-0.59%)** | 1253 (+43.35%) | 931 (+6.51%) |
| memcpy-small | 2578 | 2738 (+6.22%) | **2557 (-0.79%)** | 5668 (+119.88%) | 3564 (+38.25%) |
| memcpy-large | 4660 | 4660 | **4654 (-0.12%)** | 5570 (+19.52%) | 4829 (+3.62%) |
| memcpy-var-small | 2148 | 2096 (-2.44%) | 2101 (-2.21%) | 2114 (-1.57%) | **1983 (-7.69%)** |
| memcpy-var-large | 6330 | 6347 (+0.26%) | **6327 (-0.05%)** | 7233 (+14.27%) | 6349 (+0.30%) |
| memmove-small | 906 | 490 (-45.94%) | **406 (-55.19%)** | 2132 (+135.38%) | 1530 (+68.98%) |
| memmove-large | 2460 | 1884 (-23.42%) | **1855 (-24.58%)** | 9686 (+293.78%) | 7292 (+196.44%) |
| sort-long | 1044 | 1024 (-1.96%) | 1006 (-3.68%) | **1001 (-4.13%)** | 1163 (+11.37%) |
| json-parse | 600 | 605 (+0.76%) | 572 (-4.76%) | **508 (-15.38%)** | 880 (+46.69%) |
| json-print | 645 | 694 (+7.55%) | 647 (+0.30%) | 477 (-26.07%) | **458 (-29.02%)** |
| wipeout-tris | 1910 | **1848 (-3.26%)** | 1890 (-1.02%) | 3173 (+66.17%) | 2368 (+24.02%) |
| strtod[^libc] | **350** | 369 (+5.56%) | 366 (+4.68%) | wrong output | wrong output |
| printf[^libc] | wrong output | wrong output | **659** | wrong output | wrong output |
| qsort | 441 | 449 (+1.79%) | **435 (-1.51%)** | 3859 (+774.27%) | 2491 (+464.47%) |
| math-trans | 37 | 40 (+6.55%) | 30 (-19.01%) | wrong output | 23 (-39.55%) |
| nfs3-project[^cxx] | 1168 | **838 (-28.27%)** | 864 (-26.04%) | not built | not built |
| nfs3-clip[^cxx] | 1037 | **914 (-11.93%)** | 954 (-7.99%) | not built | not built |
| sha512[^longlong] | 7669 | 5401 (-29.57%) | **4731 (-38.31%)** | 10390 (+35.48%) | not built |
| aesgcm[^longlong] | 1383 | 1077 (-22.18%) | **1069 (-22.73%)** | 3403 (+145.97%) | not built |
| chacha20poly1305[^longlong] | 420 | **408 (-2.68%)** | 418 (-0.43%) | 1023 (+143.78%) | not built |
| x25519[^longlong] | **1190** | 1353 (+13.78%) | 1243 (+4.47%) | failed | not built |
| **GEOMEAN** | **1050** | **984 (-6.28%)** | **954 (-9.12%)** | | **1353 (+28.85%)** |
| **CODE SIZE**[^size] | 244840 | 291204 (+18.94%) | 250608 (+2.36%) | 328084 (+34.00%) | 213432 (-12.83%) |

### 68000 (soft-float)

The 68000 has no FPU and no 32-bit multiply or divide, so these builds also
measure the functions that each compiler calls for them:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68000" OPT=-O2
volamos --clock-mhz 7.09 --cpu 68000 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

![Speed of each benchmark on the 68000 relative to AmigaDev's gcc 6.5.0b](compilers-000.svg)

The times in milliseconds:

| benchmark | 6.5.0b AmigaDev[^gcc6] | 6.5.0b bebbo[^bebbo] | 16.2-rc28[^rc28] | vbcc 2026-01-12[^vbcc] | SAS/C 6.58[^sasc] |
|---|---:|---:|---:|---:|---:|
| dhrystone | 11359 | 10715 (-5.66%) | **10429 (-8.19%)** | 12943 (+13.95%) | 13759 (+21.13%) |
| scene-2d | 146862 | **62086 (-57.72%)** | 72706 (-50.49%) | 154596 (+5.27%) | 181715 (+23.73%) |
| quantize-floyd | 24331 | 23604 (-2.99%) | **22372 (-8.05%)** | 80346 (+230.22%) | 62548 (+157.07%) |
| lha-pack | 29402 | **25661 (-12.72%)** | 26833 (-8.74%) | 32608 (+10.90%) | 35669 (+21.32%) |
| lha-unpack | 8481 | **8078 (-4.75%)** | 8303 (-2.09%) | 8705 (+2.65%) | 8883 (+4.74%) |
| zlib-deflate | 18125 | **17823 (-1.67%)** | 20080 (+10.79%) | 28157 (+55.35%) | 25049 (+38.20%) |
| zlib-inflate | 5532 | **5430 (-1.84%)** | 5452 (-1.45%) | 5456 (-1.36%) | 5560 (+0.51%) |
| png-encode | 29241 | **29120 (-0.41%)** | 29696 (+1.56%) | 50864 (+73.95%) | 42335 (+44.78%) |
| png-decode | **21164** | 21439 (+1.30%) | 21593 (+2.03%) | 29211 (+38.02%) | 31710 (+49.83%) |
| ftgrays | 28152 | 26526 (-5.78%) | **22597 (-19.73%)** | 30558 (+8.54%) | 27752 (-1.42%) |
| memcpy-small | **89701** | **89701** | 89820 (+0.13%) | 111881 (+24.73%) | 156070 (+73.99%) |
| memcpy-large | 27676 | 27678 (+0.01%) | **27663 (-0.05%)** | 32682 (+18.09%) | 73232 (+164.61%) |
| memcpy-var-small | 18132 | 18025 (-0.59%) | 17401 (-4.03%) | **15014 (-17.19%)** | 36670 (+102.24%) |
| memcpy-var-large | 26098 | 26079 (-0.07%) | **25997 (-0.39%)** | 41748 (+59.97%) | 130390 (+399.62%) |
| memmove-small | 20509 | 13933 (-32.06%) | **13770 (-32.86%)** | 44462 (+116.79%) | 33264 (+62.19%) |
| memmove-large | 32335 | 23748 (-26.56%) | **23730 (-26.61%)** | 170838 (+428.34%) | 129149 (+299.41%) |
| sort-long | 22101 | 22097 (-0.02%) | **21039 (-4.81%)** | 22094 (-0.03%) | 27801 (+25.79%) |
| json-parse | 7195 | **6690 (-7.02%)** | 7141 (-0.75%) | 7624 (+5.96%) | 13866 (+92.70%) |
| json-print | 10074 | 9584 (-4.87%) | 8346 (-17.15%) | 12237 (+21.48%) | **7495 (-25.60%)** |
| wipeout-tris | 179033 | **178085 (-0.53%)** | 180539 (+0.84%) | 200554 (+12.02%) | 337300 (+88.40%) |
| strtod[^libc] | 12313 | 10850 (-11.89%) | **7127 (-42.12%)** | wrong output | wrong output |
| printf[^libc] | 24419 | 22437 (-8.12%) | **20951 (-14.20%)** | wrong output | wrong output |
| qsort | 9318 | 9412 (+1.01%) | **9262 (-0.60%)** | 66014 (+608.46%) | 53039 (+469.21%) |
| math-trans[^trans] | 5562 | 5430 (-2.36%) | 5253 (-5.55%) | wrong output | wrong output |
| nfs3-project[^cxx] | 236892 | **226975 (-4.19%)** | 230332 (-2.77%) | not built | not built |
| nfs3-clip[^cxx] | 160189 | 158518 (-1.04%) | **157310 (-1.80%)** | not built | not built |
| sha512[^longlong] | 51324 | **39898 (-22.26%)** | 42303 (-17.58%) | 102221 (+99.17%) | not built |
| aesgcm[^longlong] | 46810 | **33407 (-28.63%)** | 35457 (-24.25%) | 89869 (+91.99%) | not built |
| chacha20poly1305[^longlong] | 37031 | 17637 (-52.37%) | **17509 (-52.72%)** | 48721 (+31.57%) | not built |
| x25519[^longlong] | failed | 41675 | **39733** | failed | not built |
| **GEOMEAN** | **22924** | **20801 (-9.26%)** | **20766 (-9.41%)** | **34070 (+48.62%)** | **39351 (+71.66%)** |

## Code size

The size in bytes of the code and constant data, with each compiler
optimizing for size:

- gcc: `-Os -m68040 -m68881`, with `-fomit-frame-pointer` for gcc 6.5.
- vbcc: `-O1 -size`, which generates smaller code than `-O2 -size` and
  `-O3 -size`.
- SAS/C: `OPTIMIZERSIZE` instead of `OPTIMIZERTIME` and `OPTIMIZERSCHEDULER`.

The sizes don't include the C libraries. The total doesn't include AmiSSL and
the NFS3 kernels, which some of the compilers can't build.

| component | 6.5.0b AmigaDev | 6.5.0b bebbo | 16.2-rc28 | vbcc 2026-01-12 | SAS/C 6.58 |
|---|---:|---:|---:|---:|---:|
| libpng | 109568 | 107312 (-2.1%) | **105472 (-3.7%)** | 133508 (+21.8%) | 112136 (+2.3%) |
| zlib | 34876 | 34360 (-1.5%) | **33276 (-4.6%)** | 40040 (+14.8%) | 34104 (-2.2%) |
| cJSON | 9704 | 9600 (-1.1%) | **9264 (-4.5%)** | 12944 (+33.4%) | 10432 (+7.5%) |
| LHa | 8948 | 8672 (-3.1%) | **8416 (-5.9%)** | 10796 (+20.7%) | 8796 (-1.7%) |
| FreeType's ftgrays | 4124 | 4132 (+0.2%) | **4056 (-1.6%)** | 5644 (+36.9%) | 4348 (+5.4%) |
| Dhrystone | 1392 | 1380 (-0.9%) | **1280 (-8.0%)** | 1832 (+31.6%) | 1300 (-6.6%) |
| Wipeout's kernel | 544 | **512 (-5.9%)** | **512 (-5.9%)** | 2144 (+294.1%) | 600 (+10.3%) |
| Benchwork's own code | 39188 | **38840 (-0.9%)** | 38920 (-0.7%) | 46160 (+17.8%) | 40788 (+4.1%) |
| AmiSSL | 96332 | 88460 (-8.2%) | **86084 (-10.6%)** | 147656 (+53.3%) | not built |
| NFS3 kernels | 3264 | **3164 (-3.1%)** | 3308 (+1.3%) | not built | not built |
| **TOTAL** | 208344 | 204808 (-1.7%) | **201196 (-3.4%)** | 253068 (+21.5%) | 212504 (+2.0%) |

[^gcc6]: `m68k-amigaos-gcc (AmigaDev amiga6-g0a5f82c43) 6.5.0b
    20260819091705` with newlib, from the Docker image
    [stefanreinauer/amiga-gcc:gcc-v6.5.0b-20261119](https://hub.docker.com/r/stefanreinauer/amiga-gcc/tags?name=gcc-v6.5.0b).
    It's built from the `amiga6` branch of AmigaPorts/gcc at 0a5f82c43
    (2026-11-01).
[^bebbo]: gcc 6.5.0b 20261210095225, built from the `amiga6` branch of
    [bebbo's gcc](https://franke.ms/git/bebbo/gcc) at c2014014d7
    (2026-12-15) with amiga-gcc 67eb02b, and linked with the prebuilt newlib
    of amiga-gcc.
[^rc28]: `m68k-amigaos-gcc (AmigaDev 16.2-rc28) 16.2.1b 20261010182711`, with
    newlib.
[^vbcc]: The vbcc source release of 2026-01-12 (`vbcc V0.9i pre`) from
    16.2-rc20, with the `vc` driver and libraries from 16.2-rc18. The options
    are `+aos68k -O3`, with `-cpu=68040 -fpu=68040` or `-cpu=68000`.
    Wipeout's kernel.c is built at `-O2`, because vbcc crashes on it at
    `-O3`. vbcc miscompiles x25519 from `-O1` up, so its self-test fails.
    vbcc has no geomean on the 68040, because its check value for math-trans
    differs.
[^sasc]: The options are `OPTIMIZE OPTIMIZERTIME OPTIMIZERINLINELOCAL
    OPTIMIZERSCHEDULER OPTIMIZERCOMPLEXITY=8 OPTIMIZERDEPTH=8
    OPTIMIZERRECURDEPTH=8 PARAMETERS=REGISTERS CODE=FAR DATA=FAR`, with
    `CPU=68040 MATH=68881` or `CPU=68000 MATH=IEEE`. The libraries are
    scm040.lib or scmieee.lib, sc.lib and amiga.lib.
[^libc]: The strtod functions of vbcc and SAS/C read some numbers wrong, and
    the printf functions of vbcc, SAS/C and, on the 68040, gcc 6.5 print some
    wrong. The geomean doesn't include these two benchmarks.
[^trans]: On the 68000, a logarithm in the SAS/C build is accurate to only
    seven digits, and vbcc's check value differs. The geomean for the 68000
    doesn't include this benchmark.
[^cxx]: The NFS3 kernels are C++, and only gcc builds them. The geomean
    doesn't include them.
[^longlong]: These benchmarks use 64-bit integers, which SAS/C 6.58 doesn't
    support. The geomean doesn't include them. AmigaDev's gcc 6.5
    miscompiles x25519 for the 68000, and its self-test fails.
[^size]: The size of the same files as the total in [Code size](#code-size),
    but optimized for speed.
