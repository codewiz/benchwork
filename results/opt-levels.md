# Comparing GCC optimization levels

Part of the [Benchwork results](README.md); see there for how they are
measured.

benchwork built with m68k-amigaos-gcc 16.2-rc27[^rc27] and
`-m68030 -m68881` at each level, run on a 68030 with
its 256-byte caches modeled[^cache].

## Speed relative to -O2

Each bar is `-O2`'s time divided by the build's, so longer is faster;
`-O2` itself is the line at 1.0. The other builds replace `-O2` with
`-Os`, `-O3` or `-O2 -flto`.

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68030 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68030 --fpu --cache --mem-wait 12,6 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

![Speed of each benchmark relative to -O2](opt-levels-030.svg)

| benchmark | -O2 | -Os | -O3 | -O2 -flto |
|---|---:|---:|---:|---:|
| dhrystone[^dhry-lto] | 2315 | 3119 (+34.77%) | **2233 (-3.53%)** | 2303 (-0.52%) |
| scene-2d | 5504 | 9786 (+77.78%) | **4039 (-26.63%)** | 5484 (-0.37%) |
| quantize-floyd | 2938 | 6787 (+131.04%) | **2803 (-4.58%)** | 2954 (+0.56%) |
| lha-pack | 5702 | 6154 (+7.92%) | 5596 (-1.87%) | **5127 (-10.09%)** |
| lha-unpack | 1567 | 1588 (+1.35%) | 1517 (-3.22%) | **1264 (-19.31%)** |
| zlib-deflate | 4210 | 4547 (+8.00%) | **4101 (-2.60%)** | 4264 (+1.27%) |
| zlib-inflate | **933** | 1022 (+9.48%) | 949 (+1.67%) | 957 (+2.54%) |
| png-encode | 5708 | 6371 (+11.62%) | 5698 (-0.18%) | **5622 (-1.50%)** |
| png-decode | 4472 | 4828 (+7.95%) | **4345 (-2.84%)** | 4429 (-0.98%) |
| ftgrays | 3554 | 3684 (+3.66%) | 3494 (-1.69%) | **3407 (-4.14%)** |
| memcpy-small | 10791 | 16973 (+57.28%) | **10735 (-0.52%)** | 10772 (-0.17%) |
| memcpy-large | **3930** | 4424 (+12.56%) | **3930** | 3942 (+0.31%) |
| memcpy-var-small | 3243 | 3216 (-0.82%) | 3087 (-4.82%) | **3065 (-5.48%)** |
| memcpy-var-large | **5729** | 5759 (+0.52%) | 5748 (+0.33%) | 5747 (+0.31%) |
| memmove-small | 4485 | 4529 (+0.98%) | 4520 (+0.77%) | **4397 (-1.97%)** |
| memmove-large | 6494 | 6496 (+0.03%) | 6493 (-0.01%) | **6490 (-0.06%)** |
| json-parse | 1436 | 1453 (+1.17%) | **1384 (-3.63%)** | 1437 (+0.06%) |
| json-print | 1323 | 1351 (+2.11%) | 1331 (+0.59%) | **1298 (-1.91%)** |
| wipeout-tris | 6515 | 8726 (+33.94%) | 7085 (+8.74%) | **5898 (-9.47%)** |
| strtod | 1033 | **1031 (-0.13%)** | 1033 (-0.01%) | 1034 (+0.14%) |
| printf | 1963 | 1963 | 1974 (+0.54%) | **1960 (-0.14%)** |
| qsort | 1544 | 1550 (+0.41%) | **1513 (-1.98%)** | 1575 (+2.04%) |
| math-trans | **48** | 50 (+3.40%) | **48 (+0.20%)** | **48 (-0.81%)** |
| nfs3-project | 6538 | 16318 (+149.59%) | **4782 (-26.86%)** | 4818 (-26.31%) |
| nfs3-clip | 4214 | 13136 (+211.71%) | 4318 (+2.47%) | **4116 (-2.33%)** |
| sha512 | 5255 | 5599 (+6.55%) | 5237 (-0.34%) | **5197 (-1.10%)** |
| aesgcm | 4745 | 5473 (+15.34%) | 4691 (-1.15%) | **4453 (-6.15%)** |
| chacha20poly1305 | 2137 | 2246 (+5.11%) | **1978 (-7.44%)** | 2148 (+0.50%) |
| x25519 | 2727 | 3373 (+23.65%) | 2790 (+2.28%) | **2726 (-0.04%)** |
| **GEOMEAN** | **2877** | **3496 (+21.51%)** | **2793 (-2.93%)** | **2786 (-3.16%)** |
| **CODE SIZE** | 458564 | 410648 (-10.45%) | 598420 (+30.50%) | 386516 (-15.71%) |

`-Os` calls `memcpy()` and `memset()` for constant-size copies and keeps
the NFS3 kernels' `GuardedFloatMath` operations out of line, which more
than doubles their time. `-O3` loses up to 8.7% where its larger code fits
the cache worse (wipeout, NFS3's clipping, x25519), but wins overall. LTO
helps where a hot loop calls into another file (LHa, wipeout, NFS3, ftgrays),
does a little better than `-O3` overall, and cuts the code by a sixth.

## Code size relative to -O2

![Code size of each build relative to -O2](opt-levels-size-030.svg)

[^rc27]: `m68k-amigaos-gcc (AmigaDev 16.2-rc27) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^cache]: volamos `--cache --mem-wait`: the 68030's 256-byte instruction
    and data caches, and the clocks of a line fill and of a write to the
    A4000's motherboard RAM, as [README.md](README.md#timing) describes.
[^dhry-lto]: Dhrystone splits its procedures between dhry_1.c and
    dhry_2.c so that the compiler cannot inline across them, so the two
    files are built without LTO even in the LTO build.
