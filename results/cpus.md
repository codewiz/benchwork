# Comparing GCC code generation per CPU

Part of the [Benchwork results](README.md); see there for how they are
measured.

## 68000, 68020, 68020-60-FP, 68040-FP

The release binaries that run on a 68040, built with
m68k-amigaos-gcc 16.2-rc28[^rc28] by `make release`, all run on the same
emulated 68040. The columns therefore show what the compiler gains from
being allowed each CPU's instructions, not how fast those CPUs are.
68020-60-FP is benchwork-020-060fp, built with `-m68020-60 -m68881`, which
runs on any 68020 or later with an FPU.

`-m68020-60` cannot use the 32x32->64 `muls.l` and `mulu.l`, which the
68060 lacks, so chacha20poly1305 and x25519 build each such multiply from
16-bit `mulu.w`: 932 of them in curve25519.o, against 227 `muls.l` for the
68040.

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc release-binaries
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork-000 REPEAT 1
```

`benchwork-020`, `benchwork-020-060fp` and `benchwork-040` run the same way.

| benchmark | 68000 | 68020 | 68020-60-FP | 68040-FP |
|---|---:|---:|---:|---:|
| dhrystone | 383 | 379 (-1.05%) | 377 (-1.46%) | 375 (-2.09%) |
| scene-2d | 3768 | 1059 (-71.88%) | 1130 (-70.00%) | 1043 (-72.32%) |
| quantize-floyd | 1090 | 910 (-16.52%) | 932 (-14.50%) | 901 (-17.38%) |
| lha-pack | 1987 | 1905 (-4.14%) | 1868 (-5.98%) | 1874 (-5.68%) |
| lha-unpack | 389 | 379 (-2.59%) | 356 (-8.50%) | 368 (-5.54%) |
| zlib-deflate | 2190 | 2159 (-1.42%) | 2143 (-2.13%) | 2142 (-2.21%) |
| zlib-inflate | 321 | 319 (-0.66%) | 314 (-2.26%) | 313 (-2.53%) |
| png-encode | 1728 | 1683 (-2.62%) | 1663 (-3.74%) | 1686 (-2.40%) |
| png-decode | 1481 | 1371 (-7.48%) | 1387 (-6.34%) | 1358 (-8.33%) |
| ftgrays | 1190 | 868 (-27.07%) | 860 (-27.71%) | 869 (-26.98%) |
| memcpy-small | 4003 | 2550 (-36.30%) | 2549 (-36.31%) | 2557 (-36.11%) |
| memcpy-large | 5072 | 4654 (-8.23%) | 4654 (-8.23%) | 4654 (-8.23%) |
| memcpy-var-small | 2152 | 2075 (-3.56%) | 2067 (-3.93%) | 2101 (-2.38%) |
| memcpy-var-large | 6316 | 6332 (+0.25%) | 6328 (+0.19%) | 6327 (+0.17%) |
| memmove-small | 518 | 406 (-21.73%) | 406 (-21.61%) | 406 (-21.73%) |
| memmove-large | 1857 | 1857 | 1854 (-0.12%) | 1855 (-0.08%) |
| sort-long | 1024 | 1049 (+2.40%) | 1078 (+5.31%) | 1006 (-1.77%) |
| json-parse | 622 | 600 (-3.50%) | 587 (-5.70%) | 572 (-8.13%) |
| json-print | 866 | 760 (-12.23%) | 660 (-23.86%) | 647 (-25.28%) |
| wipeout-tris[^softfloat] | 3358 | 3364 (+0.18%) | 1955 (-41.77%) | 1890 (-43.71%) |
| strtod | 444 | 413 (-6.91%) | 363 (-18.21%) | 366 (-17.50%) |
| printf | 1253 | 988 (-21.13%) | 655 (-47.70%) | 659 (-47.44%) |
| qsort | 484 | 437 (-9.75%) | 427 (-11.69%) | 435 (-10.16%) |
| math-trans | 153 | 154 (+0.32%) | 29 (-81.39%) | 30 (-80.25%) |
| nfs3-project[^softfloat] | 3078 | 3014 (-2.08%) | 884 (-71.28%) | 864 (-71.93%) |
| nfs3-clip[^softfloat] | 2942 | 2687 (-8.68%) | 983 (-66.59%) | 954 (-67.56%) |
| sha512 | 6492 | 4984 (-23.24%) | 4979 (-23.30%) | 4731 (-27.13%) |
| aesgcm | 1258 | 1070 (-14.94%) | 1122 (-10.82%) | 1069 (-15.04%) |
| chacha20poly1305 | 721 | 409 (-43.27%) | 674 (-6.60%) | 418 (-42.07%) |
| x25519 | 5657 | 1232 (-78.22%) | 5512 (-2.58%) | 1243 (-78.03%) |
| **GEOMEAN** | **1381** | **1132 (-18.03%)** | **1019 (-26.19%)** | **946 (-31.52%)** |
| **CODE SIZE** | 485772 | 453164 (-6.71%) | 480008 (-1.19%) | 463780 (-4.53%) |

## On a 68060

There is no point in building with `-m68060`: it generates practically
the same code as `-m68020-60`, which also runs on every other 68020+. Emulated 50 MHz 68060 with its
caches modeled[^cache], built by rc28[^rc28] with each column's flags:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68020-60 -m68881" OPT=-O2
volamos --clock-mhz 50 --cpu 68060 --fpu --fpsp --cache --mem-wait 13.1,9.1 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

| benchmark | -m68020-60 -m68881 | -m68060 -m68881 |
|---|---:|---:|
| dhrystone | **165** | 170 (+3.40%) |
| scene-2d | **411** | **411** |
| quantize-floyd | **294** | 295 (+0.41%) |
| lha-pack | **548** | 559 (+1.88%) |
| lha-unpack | **136** | 138 (+1.14%) |
| zlib-deflate | **549** | 552 (+0.49%) |
| zlib-inflate | **87** | **87 (+0.32%)** |
| png-encode | **505** | 530 (+4.95%) |
| png-decode | **335** | 361 (+7.81%) |
| ftgrays | **295** | **295 (-0.01%)** |
| memcpy-small | **1001** | 1004 (+0.34%) |
| memcpy-large | **1127** | 1129 (+0.16%) |
| memcpy-var-small | **588** | 599 (+1.84%) |
| memcpy-var-large | **1443** | 1445 (+0.12%) |
| memmove-small | **185** | **185** |
| memmove-large | **161** | **161** |
| sort-long | **473** | **473 (+0.05%)** |
| json-parse | 197 | **195 (-0.94%)** |
| json-print | **124** | **124 (-0.30%)** |
| wipeout-tris | **556** | 569 (+2.41%) |
| strtod | 82 | **81 (-0.58%)** |
| printf | **167** | 168 (+0.67%) |
| qsort | **164** | 167 (+1.49%) |
| math-trans | **3** | **3 (+4.60%)** |
| nfs3-project | **318** | **318** |
| nfs3-clip | **398** | 409 (+2.75%) |
| sha512 | 374 | **333 (-10.96%)** |
| aesgcm | 303 | **281 (-7.17%)** |
| chacha20poly1305 | **176** | **176 (+0.22%)** |
| x25519 | 497 | **495 (-0.24%)** |
| **GEOMEAN** | **265** | **266 (+0.44%)** |
| **CODE SIZE** | 480008 | 475396 (-0.96%) |

[^rc28]: `m68k-amigaos-gcc (AmigaDev 16.2-rc28) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^cache]: volamos `--cache --mem-wait`: the 68060's 8 KB instruction and
    data caches, and the clocks of a line fill and of a write to the RAM of
    a BFG9060, as [README.md](README.md#timing) describes.
[^softfloat]: The 68000 and 68020 builds are soft float, and newlib's
    float arithmetic calls the mathieee libraries: every float operation of
    wipeout-tris and most of the work of the NFS3 kernels. volamos runs its
    own native versions of those at zero cycles, so these runs load the
    68k code of AmigaOS 3.2's instead (mathieeesingbas 47.1,
    mathieeedoubbas 47.3, mathieeesingtrans 45.11, mathieeedoubtrans 47.2,
    with `tools/regen-results.sh --libs-dir`). With the native ones, these
    three benchmarks measured 27% to 33% faster on the 68000.
