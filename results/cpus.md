# Comparing GCC code generation per CPU

Part of the [Benchwork results](README.md); see there for how they are
measured.

## 68000, 68020, 68020-60-FP, 68040-FP

The release binaries that run on a 68040, built with
m68k-amigaos-gcc 16.2-rc27[^rc27] by `make release`, all run on the same
emulated 68040. The columns therefore show what the compiler gains from
being allowed each CPU's instructions, not how fast those CPUs are.
68020-60-FP is benchwork-020-060fp, built with `-m68020-60 -m68881`, which
runs on any 68020 or later with an FPU.

`-m68020-60` cannot use the 32x32->64 `muls.l` and `mulu.l`, which the
68060 lacks, so chacha20poly1305 and x25519 build each such multiply from
16-bit `mulu.w`: 897 of them in curve25519.o, against 226 `muls.l` for the
68040.

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc release-binaries
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork-000 REPEAT 1
```

`benchwork-020`, `benchwork-020-060fp` and `benchwork-040` run the same way.

| benchmark | 68000 | 68020 | 68020-60-FP | 68040-FP |
|---|---:|---:|---:|---:|
| dhrystone | 465 | 449 (-3.45%) | 442 (-4.99%) | 446 (-3.96%) |
| scene-2d | 3754 | 1082 (-71.17%) | 1163 (-69.03%) | 1058 (-71.82%) |
| quantize-floyd | 1088 | 900 (-17.29%) | 920 (-15.48%) | 900 (-17.29%) |
| lha-pack | 2117 | 2025 (-4.34%) | 1989 (-6.04%) | 2014 (-4.85%) |
| lha-unpack | 388 | 375 (-3.38%) | 356 (-8.21%) | 369 (-4.97%) |
| zlib-deflate | 2242 | 2220 (-0.98%) | 2200 (-1.91%) | 2212 (-1.35%) |
| zlib-inflate | 328 | 328 (-0.10%) | 322 (-1.91%) | 321 (-2.17%) |
| png-encode | 1733 | 1679 (-3.14%) | 1696 (-2.16%) | 1704 (-1.67%) |
| png-decode | 1486 | 1405 (-5.48%) | 1395 (-6.18%) | 1378 (-7.27%) |
| ftgrays | 1174 | 855 (-27.16%) | 862 (-26.61%) | 861 (-26.69%) |
| memcpy-small | 4054 | 2555 (-36.97%) | 2555 (-36.98%) | 2563 (-36.77%) |
| memcpy-large | 5070 | 4655 (-8.19%) | 4655 (-8.18%) | 4655 (-8.18%) |
| memcpy-var-small | 2140 | 2071 (-3.18%) | 2087 (-2.46%) | 2064 (-3.55%) |
| memcpy-var-large | 6338 | 6332 (-0.09%) | 6306 (-0.50%) | 6329 (-0.13%) |
| memmove-small | 919 | 904 (-1.67%) | 904 (-1.60%) | 904 (-1.67%) |
| memmove-large | 2395 | 2395 (-0.02%) | 2394 (-0.04%) | 2393 (-0.08%) |
| json-parse | 571 | 574 (+0.68%) | 550 (-3.59%) | 549 (-3.81%) |
| json-print | 838 | 738 (-11.97%) | 648 (-22.60%) | 648 (-22.69%) |
| wipeout-tris[^softfloat] | 3302 | 3299 (-0.07%) | 1930 (-41.53%) | 1891 (-42.72%) |
| strtod | 425 | 413 (-2.80%) | 357 (-15.96%) | 359 (-15.44%) |
| printf | 1254 | 980 (-21.82%) | 685 (-45.38%) | 672 (-46.41%) |
| qsort | 480 | 436 (-9.30%) | 428 (-10.93%) | 435 (-9.38%) |
| math-trans | 161 | 161 (+0.25%) | 38 (-76.02%) | 38 (-76.04%) |
| nfs3-project[^softfloat] | 3433 | 3246 (-5.43%) | 1070 (-68.82%) | 1058 (-69.17%) |
| nfs3-clip[^softfloat] | 2784 | 2666 (-4.27%) | 989 (-64.49%) | 965 (-65.33%) |
| sha512 | 6441 | 6192 (-3.85%) | 6188 (-3.92%) | 6192 (-3.86%) |
| aesgcm | 1335 | 1203 (-9.94%) | 1176 (-11.93%) | 1181 (-11.57%) |
| chacha20poly1305 | 727 | 430 (-40.95%) | 692 (-4.86%) | 440 (-39.47%) |
| x25519 | 5651 | 1265 (-77.61%) | 5613 (-0.67%) | 1263 (-77.65%) |
| **GEOMEAN** | **1449** | **1206 (-16.76%)** | **1094 (-24.48%)** | **1019 (-29.67%)** |
| **CODE SIZE** | 503684 | 478140 (-5.07%) | 475544 (-5.59%) | 460568 (-8.56%) |

## On a 68060

There is no point in building with `-m68060`: it generates practically
the same code as `-m68020-60`, which also runs on every other 68020+. Emulated 50 MHz 68060 with its
caches modeled[^cache], built by rc27[^rc27] with each column's flags:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68020-60 -m68881" OPT=-O2
volamos --clock-mhz 50 --cpu 68060 --fpu --fpsp --cache --mem-wait 13.1,9.1 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

| benchmark | -m68020-60 -m68881 | -m68060 -m68881 |
|---|---:|---:|
| dhrystone | **183** | **183** |
| scene-2d | **426** | **426** |
| quantize-floyd | **291** | **291 (+0.06%)** |
| lha-pack | **608** | **608 (-0.10%)** |
| lha-unpack | **137** | **137 (-0.04%)** |
| zlib-deflate | **580** | **580** |
| zlib-inflate | **92** | **92 (-0.01%)** |
| png-encode | **505** | **505 (-0.01%)** |
| png-decode | **336** | **336 (+0.06%)** |
| ftgrays | **295** | **295 (+0.07%)** |
| memcpy-small | **1004** | **1004** |
| memcpy-large | **1127** | 1128 (+0.05%) |
| memcpy-var-small | **587** | **587** |
| memcpy-var-large | **1439** | **1439 (+0.04%)** |
| memmove-small | 238 | **235 (-1.21%)** |
| memmove-large | 188 | **185 (-1.56%)** |
| json-parse | **196** | 197 |
| json-print | **129** | **129 (+0.32%)** |
| wipeout-tris | **556** | 562 (+1.09%) |
| strtod | **83** | 84 (+0.74%) |
| printf | **176** | 177 (+0.50%) |
| qsort | **164** | **164 (+0.01%)** |
| math-trans | **4** | **4 (-6.35%)** |
| nfs3-project | **472** | **472** |
| nfs3-clip | **410** | **410** |
| sha512 | **502** | **502 (+0.01%)** |
| aesgcm | **320** | **320** |
| chacha20poly1305 | **186** | **186 (+0.01%)** |
| x25519 | **504** | **504** |
| **GEOMEAN** | **279** | **278 (-0.23%)** |
| **CODE SIZE** | 475544 | 474652 (-0.19%) |

[^rc27]: `m68k-amigaos-gcc (AmigaDev 16.2-rc27) 16.2.1b 20261010182711`,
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
