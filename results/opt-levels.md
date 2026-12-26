# Comparing GCC optimization levels

Part of the [Benchwork results](README.md); see there for how they are
measured.

benchwork built with m68k-amigaos-gcc 16.2-rc29[^rc29] and
`-m68030 -m68881` at each level, run on a 68030 with
its 256-byte caches modeled[^cache].

## Speed relative to -O2

Each bar is `-O2`'s time divided by the build's, so longer is faster;
`-O2` itself is the line at 1.0. The other builds replace `-O2` with
`-Os`, `-O3` or `-O2 -flto`.

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68030 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68030 --fpu --cache --mem-wait 480ns,240ns --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

![Speed of each benchmark relative to -O2](opt-levels-030.svg)

| benchmark | -O2 | -Os | -O3 | -O2 -flto |
|---|---:|---:|---:|---:|
| dhrystone[^dhry-lto] | 1817 | 1976 (+8.76%) | **1732 (-4.67%)** | 1903 (+4.76%) |
| scene-2d | 5149 | 9462 (+83.78%) | **3066 (-40.46%)** | 5153 (+0.08%) |
| quantize-floyd | 2654 | 3072 (+15.74%) | **2441 (-8.05%)** | 2639 (-0.59%) |
| lha-pack | 4463 | 5390 (+20.77%) | 4379 (-1.87%) | **4011 (-10.11%)** |
| lha-unpack | 1348 | 1508 (+11.87%) | 1349 (+0.14%) | **1156 (-14.21%)** |
| zlib-deflate | 3617 | 4124 (+14.02%) | **3350 (-7.37%)** | 3649 (+0.90%) |
| zlib-inflate | 765 | 906 (+18.44%) | 756 (-1.26%) | **755 (-1.40%)** |
| png-encode | 5434 | 5599 (+3.03%) | 5162 (-5.01%) | **5154 (-5.16%)** |
| png-decode | 4069 | 4277 (+5.12%) | **3929 (-3.43%)** | 4034 (-0.85%) |
| ftgrays | 3080 | 3230 (+4.86%) | **2900 (-5.87%)** | 3016 (-2.10%) |
| memcpy-small | 9944 | 11353 (+14.17%) | **9899 (-0.45%)** | 9911 (-0.32%) |
| memcpy-large | **3689** | 3961 (+7.37%) | **3689** | **3689** |
| memcpy-var-small | 2995 | 3105 (+3.65%) | **2892 (-3.46%)** | 2900 (-3.17%) |
| memcpy-var-large | 5316 | 5380 (+1.19%) | 5327 (+0.21%) | **5310 (-0.11%)** |
| memmove-small | 1074 | 2258 (+110.25%) | **1066 (-0.72%)** | 1082 (+0.71%) |
| memmove-large | 4721 | 4725 (+0.09%) | **4718 (-0.05%)** | 4721 |
| sort-long | 3261 | 3366 (+3.23%) | **3083 (-5.46%)** | 3253 (-0.24%) |
| json-parse | 1191 | 1228 (+3.09%) | 1180 (-0.97%) | **1170 (-1.77%)** |
| json-print | 1214 | 1243 (+2.33%) | **1158 (-4.67%)** | 1219 (+0.38%) |
| wipeout-tris | 10981 | 11834 (+7.77%) | 11639 (+5.99%) | **9826 (-10.51%)** |
| strtod | 1006 | **990 (-1.60%)** | 1002 (-0.34%) | 993 (-1.25%) |
| printf | 1990 | 1987 (-0.18%) | **1981 (-0.43%)** | 2010 (+1.02%) |
| qsort | 1396 | 1445 (+3.48%) | **1387 (-0.65%)** | 1389 (-0.53%) |
| math-trans | **132** | 135 (+2.18%) | **132 (+0.24%)** | **132 (-0.14%)** |
| nfs3-project | **12434** | 27910 (+124.46%) | 12700 (+2.14%) | 12558 (+1.00%) |
| nfs3-clip | 9336 | 20030 (+114.55%) | **9298 (-0.41%)** | 9623 (+3.07%) |
| sha512 | 3789 | 3916 (+3.35%) | 3783 (-0.16%) | **3766 (-0.60%)** |
| aesgcm | **4162** | 4750 (+14.12%) | 4356 (+4.65%) | 4413 (+6.01%) |
| chacha20poly1305 | 1796 | 2048 (+14.01%) | **1667 (-7.22%)** | 1808 (+0.64%) |
| x25519 | **2267** | 2315 (+2.12%) | 2339 (+3.18%) | 2270 (+0.16%) |
| **GEOMEAN** | **2728** | **3185 (+16.76%)** | **2639 (-3.28%)** | **2694 (-1.23%)** |
| **CODE SIZE** | 462900 | 405436 (-12.41%) | 617256 (+33.35%) | 385904 (-16.63%) |

`-Os` calls `memcpy()`, `memmove()` and `memset()` for constant sizes and keeps
the NFS3 kernels' `GuardedFloatMath` operations out of line, which more
than doubles the time of memmove-small and the NFS3 kernels. `-O3` loses up to 6%
where its larger code fits the cache worse (wipeout, aesgcm, x25519, NFS3's
projection), but wins overall. LTO helps where a hot loop calls into another file
(LHa, wipeout, ftgrays), does a little worse than `-O3` overall, and cuts the code
by a sixth.

## Code size relative to -O2

![Code size of each build relative to -O2](opt-levels-size-030.svg)

[^rc29]: `m68k-amigaos-gcc (AmigaDev 16.2-rc29) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^cache]: volamos `--cache --mem-wait`: the 68030's 256-byte instruction
    and data caches, and the clocks of a line fill and of a write to the
    A4000's motherboard RAM, as [README.md](README.md#timing) describes.
[^dhry-lto]: Dhrystone splits its procedures between dhry_1.c and
    dhry_2.c so that the compiler cannot inline across them, so the two
    files are built without LTO even in the LTO build.
