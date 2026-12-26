# Comparing GCC code generation per CPU

Part of the [Benchwork results](README.md); see there for how they are
measured.

## 68000, 68020, 68020-60-FP, 68040-FP

The release binaries that run on a 68040, built with
m68k-amigaos-gcc 16.2-rc29[^rc29] by `make release`, all run on the same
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

`benchwork-020` runs the same way, and `benchwork-020-060fp` and
`benchwork-040` without `--fpsp`.

| benchmark | 68000 | 68020 | 68020-60-FP | 68040-FP |
|---|---:|---:|---:|---:|
| dhrystone | 424 | 428 (+0.94%) | 424 | 422 (-0.38%) |
| scene-2d | 4180 | 2120 (-49.29%) | 2666 (-36.23%) | 2552 (-38.95%) |
| quantize-floyd | 1193 | 1082 (-9.31%) | 1101 (-7.67%) | 1073 (-10.09%) |
| lha-pack | 2013 | 1961 (-2.62%) | 1917 (-4.78%) | 1920 (-4.63%) |
| lha-unpack | 398 | 400 (+0.43%) | 390 (-2.13%) | 388 (-2.63%) |
| zlib-deflate | 2281 | 2276 (-0.21%) | 2266 (-0.63%) | 2254 (-1.18%) |
| zlib-inflate | 352 | 351 (-0.24%) | 348 (-0.99%) | 348 (-1.22%) |
| png-encode | 1841 | 1804 (-2.01%) | 1774 (-3.66%) | 1780 (-3.32%) |
| png-decode | 1586 | 1470 (-7.33%) | 1491 (-5.99%) | 1450 (-8.59%) |
| ftgrays | 1164 | 980 (-15.77%) | 978 (-15.94%) | 989 (-15.02%) |
| memcpy-small | 6186 | 3462 (-44.04%) | 3472 (-43.87%) | 3453 (-44.19%) |
| memcpy-large | 5573 | 4898 (-12.10%) | 4898 (-12.11%) | 4898 (-12.10%) |
| memcpy-var-small | 2235 | 2201 (-1.51%) | 2166 (-3.09%) | 2166 (-3.09%) |
| memcpy-var-large | 6656 | 6641 (-0.22%) | 6636 (-0.30%) | 6652 (-0.05%) |
| memmove-small | 636 | 175 (-72.54%) | 262 (-58.75%) | 175 (-72.54%) |
| memmove-large | 2147 | 2150 (+0.14%) | 2149 (+0.08%) | 2149 (+0.06%) |
| sort-long | 1054 | 1054 | 1091 (+3.50%) | 1011 (-4.05%) |
| json-parse | 590 | 594 (+0.66%) | 538 (-8.78%) | 559 (-5.17%) |
| json-print | 727 | 721 (-0.86%) | 690 (-5.09%) | 688 (-5.49%) |
| wipeout-tris[^softfloat] | 3245 | 3276 (+0.94%) | 2381 (-26.63%) | 3305 (+1.86%) |
| strtod | 455 | 457 (+0.32%) | 428 (-6.14%) | 429 (-5.73%) |
| printf | 1083 | 1024 (-5.36%) | 810 (-25.22%) | 811 (-25.04%) |
| qsort | 491 | 446 (-9.11%) | 448 (-8.68%) | 456 (-7.19%) |
| math-trans | 111 | 114 (+2.79%) | 38 (-66.02%) | 40 (-63.69%) |
| nfs3-project[^softfloat] | 2799 | 2815 (+0.57%) | 1504 (-46.25%) | 1960 (-29.95%) |
| nfs3-clip[^softfloat] | 2701 | 2669 (-1.20%) | 1602 (-40.68%) | 1806 (-33.13%) |
| sha512 | 6785 | 5214 (-23.16%) | 5211 (-23.19%) | 4957 (-26.94%) |
| aesgcm | 1597 | 1564 (-2.07%) | 1543 (-3.41%) | 1326 (-16.97%) |
| chacha20poly1305 | 971 | 550 (-43.40%) | 883 (-9.04%) | 557 (-42.64%) |
| x25519 | 6158 | 1468 (-76.16%) | 6042 (-1.89%) | 1478 (-75.99%) |
| **GEOMEAN** | **1445** | **1203 (-16.71%)** | **1182 (-18.16%)** | **1113 (-22.98%)** |
| **CODE SIZE** | 471960 | 450144 (-4.62%) | 478928 (+1.48%) | 462820 (-1.94%) |

## On a 68060

There is little point in building with `-m68060`: it takes only 1% less time than
`-m68020-60`, which also runs on every other CPU from the 68020 on. Only sha512
(10%), png-decode (6%) and nfs3-clip (4%) gain more than 2%. Emulated 50 MHz 68060
with its caches modeled[^cache], built by rc29[^rc29] with each column's flags:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68020-60 -m68881" OPT=-O2
volamos --clock-mhz 50 --cpu 68060 --fpu --cache --mem-wait 13.1,9.1 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

| benchmark | -m68020-60 -m68881 | -m68060 -m68881 |
|---|---:|---:|
| dhrystone | 163 | **162 (-0.49%)** |
| scene-2d | **858** | **858** |
| quantize-floyd | **279** | **279 (+0.07%)** |
| lha-pack | 518 | **517 (-0.27%)** |
| lha-unpack | **139** | **139** |
| zlib-deflate | 576 | **572 (-0.76%)** |
| zlib-inflate | **94** | **94 (-0.48%)** |
| png-encode | 520 | **513 (-1.52%)** |
| png-decode | 395 | **371 (-6.09%)** |
| ftgrays | 296 | **293 (-1.15%)** |
| memcpy-small | 1248 | **1245 (-0.26%)** |
| memcpy-large | 1255 | **1243 (-0.98%)** |
| memcpy-var-small | 664 | **660 (-0.54%)** |
| memcpy-var-large | 1639 | **1637 (-0.10%)** |
| memmove-small | **137** | **137** |
| memmove-large | **328** | **328 (-0.02%)** |
| sort-long | **442** | **442 (-0.05%)** |
| json-parse | 169 | **167 (-0.95%)** |
| json-print | **116** | **116 (-0.16%)** |
| wipeout-tris | 1017 | **1009 (-0.82%)** |
| strtod | **76** | **76 (+0.43%)** |
| printf | 144 | **142 (-0.87%)** |
| qsort | 182 | **181 (-0.17%)** |
| math-trans | **5** | **5 (-1.18%)** |
| nfs3-project | **452** | **452** |
| nfs3-clip | 439 | **423 (-3.76%)** |
| sha512 | 381 | **343 (-9.96%)** |
| aesgcm | **354** | 358 (+1.08%) |
| chacha20poly1305 | 186 | **183 (-1.76%)** |
| x25519 | 486 | **482 (-0.89%)** |
| **GEOMEAN** | **296** | **293 (-1.08%)** |
| **CODE SIZE** | 478928 | 474300 (-0.97%) |

[^rc29]: `m68k-amigaos-gcc (AmigaDev 16.2-rc29) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^cache]: volamos `--cache --mem-wait`: the 68060's 8 KB instruction and
    data caches, and the clocks of a line fill and of a write to the RAM of
    a BFG9060, as [README.md](README.md#timing) describes.
[^softfloat]: The 68000 and 68020 builds are soft float: they call a function
    for each float operation, which is every operation of wipeout-tris and most of
    the work of the NFS3 kernels. On a CPU with an FPU, as here, gcc's functions use
    it. The times of 68020-60-FP are too low for these three benchmarks: it
    multiplies and divides with `fsglmul` and `fsgldiv`, for which volamos 0.28.0 has
    no 68040 timing.
