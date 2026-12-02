# Comparing GCC optimization levels

Part of the [Benchwork results](README.md); see there for how they are
measured.

benchwork built with m68k-amigaos-gcc 16.2-rc27[^rc27] and
`-fomit-frame-pointer -m68030 -m68881` at each level, run on a 68030 with
its 256-byte instruction cache modeled[^cache].

## Speed relative to -O2

Each bar is `-O2`'s time divided by the build's, so longer is faster;
`-O2` itself is the line at 1.0. The other builds replace `-O2` with
`-Os`, `-O3` or `-O2 -flto`.

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68030 -m68881" OPT="-O2 -fomit-frame-pointer"
volamos --clock-mhz 25 --cpu 68030 --fpu --cache --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

![Speed of each benchmark relative to -O2](opt-levels-030.svg)

| benchmark | -O2 | -Os | -O3 | -O2 -flto |
|---|---:|---:|---:|---:|
| dhrystone[^dhry-lto] | 1672 | 2322 (+38.85%) | **1661 (-0.67%)** | 1668 (-0.29%) |
| scene-2d | 5266 | 9061 (+72.07%) | **3899 (-25.96%)** | 5246 (-0.39%) |
| quantize-floyd | 2315 | 6068 (+162.13%) | **2235 (-3.46%)** | 2312 (-0.15%) |
| lha-pack | 3956 | 4284 (+8.31%) | 3975 (+0.49%) | **3591 (-9.23%)** |
| lha-unpack | 1086 | 1155 (+6.31%) | 1085 (-0.11%) | **932 (-14.21%)** |
| zlib-deflate | 3008 | 3293 (+9.48%) | **2925 (-2.78%)** | 3016 (+0.26%) |
| zlib-inflate | **778** | 869 (+11.75%) | 791 (+1.70%) | 809 (+4.02%) |
| png-encode | 4233 | 4768 (+12.65%) | **4210 (-0.54%)** | 4252 (+0.46%) |
| png-decode | 3076 | 3469 (+12.80%) | **2989 (-2.82%)** | 3076 (+0.01%) |
| ftgrays | 2605 | 2719 (+4.37%) | 2573 (-1.23%) | **2535 (-2.67%)** |
| memcpy-small | **5384** | 10748 (+99.64%) | **5384** | 5389 (+0.10%) |
| memcpy-large | **1765** | 2238 (+26.79%) | **1765** | 1776 (+0.59%) |
| memcpy-var-small | 2182 | 2352 (+7.79%) | **2038 (-6.63%)** | 2135 (-2.18%) |
| memcpy-var-large | **2878** | 2925 (+1.64%) | 2880 (+0.07%) | **2878 (+0.01%)** |
| memmove-small | **3080** | 3121 (+1.31%) | 3089 (+0.29%) | 3089 (+0.29%) |
| memmove-large | 3824 | 3826 (+0.05%) | **3822 (-0.05%)** | **3822 (-0.05%)** |
| json-parse | 1041 | 1073 (+3.04%) | **1002 (-3.78%)** | 1042 (+0.03%) |
| json-print | **965** | 986 (+2.16%) | 972 (+0.71%) | 969 (+0.33%) |
| wipeout-tris | 3825 | 5619 (+46.90%) | 4031 (+5.38%) | **3299 (-13.76%)** |
| nfs3-project | 4318 | 9866 (+128.48%) | **3414 (-20.94%)** | 3438 (-20.38%) |
| nfs3-clip | 3294 | 9090 (+175.98%) | 3257 (-1.11%) | **3202 (-2.78%)** |
| sha512 | 4538 | 4914 (+8.30%) | **4512 (-0.57%)** | 4528 (-0.22%) |
| aesgcm | 3303 | 3768 (+14.06%) | **3289 (-0.45%)** | 3312 (+0.26%) |
| chacha20poly1305 | 1790 | 1884 (+5.25%) | **1673 (-6.50%)** | 1800 (+0.58%) |
| x25519 | **2418** | 2895 (+19.75%) | 2441 (+0.98%) | 2419 (+0.03%) |
| **GEOMEAN** | **2568** | **3292 (+28.21%)** | **2491 (-2.97%)** | **2502 (-2.55%)** |
| **CODE SIZE** | 441944 | 394240 (-10.79%) | 580472 (+31.35%) | 369060 (-16.49%) |

`-Os` calls `memcpy()` and `memset()` for constant-size copies and keeps
the NFS3 kernels' `GuardedFloatMath` operations out of line, which more
than doubles their time. `-O3` loses up to 5.4% where its larger code fits
the cache worse (wipeout, zlib-inflate), but wins overall. LTO helps where a
hot loop calls into another file (LHa, wipeout, NFS3, ftgrays), comes within
0.4% of `-O3` overall, and cuts the code by a sixth.

## Code size relative to -O2

![Code size of each build relative to -O2](opt-levels-size-030.svg)

[^rc27]: `m68k-amigaos-gcc (AmigaDev 16.2-rc27) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^cache]: volamos `--cache`: a direct-mapped instruction cache, so a miss
    costs a memory fetch. It does not model the data cache or bus wait
    states, nor yet the 68040, so the other pages run without it.
[^dhry-lto]: Dhrystone splits its procedures between dhry_1.c and
    dhry_2.c so that the compiler cannot inline across them, so the two
    files are built without LTO even in the LTO build.
