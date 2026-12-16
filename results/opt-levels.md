# Comparing GCC optimization levels

Part of the [Benchwork results](README.md); see there for how they are
measured.

benchwork built with m68k-amigaos-gcc 16.2-rc28[^rc28] and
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
| dhrystone[^dhry-lto] | **2043** | 2261 (+10.69%) | 2103 (+2.98%) | 2067 (+1.21%) |
| scene-2d | 5243 | 9792 (+86.77%) | **3008 (-42.62%)** | 5230 (-0.25%) |
| quantize-floyd | 2942 | 3471 (+17.99%) | **2829 (-3.84%)** | 2934 (-0.28%) |
| lha-pack | 5030 | 6006 (+19.42%) | 4875 (-3.07%) | **4553 (-9.48%)** |
| lha-unpack | 1541 | 1562 (+1.36%) | 1476 (-4.21%) | **1249 (-18.94%)** |
| zlib-deflate | 4024 | 4617 (+14.75%) | **3754 (-6.70%)** | 4058 (+0.86%) |
| zlib-inflate | **845** | 1014 (+19.95%) | 856 (+1.34%) | 851 (+0.74%) |
| png-encode | 5945 | 6159 (+3.59%) | 5675 (-4.55%) | **5628 (-5.34%)** |
| png-decode | 4429 | 4642 (+4.80%) | **4277 (-3.44%)** | 4381 (-1.10%) |
| ftgrays | 3534 | 3677 (+4.05%) | **3365 (-4.78%)** | 3468 (-1.87%) |
| memcpy-small | 10668 | 11912 (+11.66%) | **10623 (-0.42%)** | **10623 (-0.42%)** |
| memcpy-large | **3939** | 4236 (+7.54%) | **3939** | **3939** |
| memcpy-var-small | 3136 | 3381 (+7.81%) | 3253 (+3.72%) | **3131 (-0.16%)** |
| memcpy-var-large | 5752 | 5769 (+0.29%) | **5717 (-0.60%)** | 5738 (-0.23%) |
| memmove-small | 2406 | 2456 (+2.07%) | 2396 (-0.43%) | **2363 (-1.81%)** |
| memmove-large | **5211** | 5220 (+0.17%) | 5213 (+0.04%) | 5213 (+0.03%) |
| sort-long | 3566 | 3683 (+3.28%) | **3483 (-2.33%)** | 3563 (-0.08%) |
| json-parse | 1404 | 1455 (+3.65%) | **1403 (-0.08%)** | 1409 (+0.38%) |
| json-print | 1292 | 1325 (+2.60%) | **1231 (-4.67%)** | 1286 (-0.47%) |
| wipeout-tris | 6443 | 7049 (+9.41%) | 6993 (+8.53%) | **5607 (-12.98%)** |
| strtod | **1023** | 1027 (+0.40%) | 1029 (+0.53%) | 1027 (+0.35%) |
| printf | 1926 | 1915 (-0.53%) | 1934 (+0.45%) | **1909 (-0.85%)** |
| qsort | **1611** | 1696 (+5.29%) | 1637 (+1.66%) | 1623 (+0.76%) |
| math-trans | **41** | 43 (+4.96%) | **41 (-0.30%)** | **41 (-0.23%)** |
| nfs3-project | 4650 | 15202 (+226.92%) | 4890 (+5.16%) | **4556 (-2.02%)** |
| nfs3-clip | 4254 | 12970 (+204.89%) | 4217 (-0.86%) | **4206 (-1.13%)** |
| sha512 | 4742 | 4923 (+3.83%) | 4749 (+0.16%) | **4722 (-0.41%)** |
| aesgcm | 4178 | 4778 (+14.37%) | 4313 (+3.23%) | **4118 (-1.42%)** |
| chacha20poly1305 | 2144 | 2478 (+15.61%) | **1993 (-7.03%)** | 2140 (-0.17%) |
| x25519 | **2613** | 2644 (+1.16%) | 2717 (+3.95%) | 2618 (+0.18%) |
| **GEOMEAN** | **2700** | **3160 (+17.03%)** | **2635 (-2.40%)** | **2648 (-1.94%)** |
| **CODE SIZE** | 463680 | 406504 (-12.33%) | 618188 (+33.32%) | 386788 (-16.58%) |

`-Os` calls `memcpy()` and `memset()` for constant-size copies and keeps
the NFS3 kernels' `GuardedFloatMath` operations out of line, which more
than doubles their time. `-O3` loses up to 8.5% where its larger code fits
the cache worse (wipeout, NFS3's projection, x25519, aesgcm), but wins
overall. LTO helps where a hot loop calls into another file (LHa, wipeout,
NFS3, ftgrays), does a little worse than `-O3` overall, and cuts the code by a
sixth.

## Code size relative to -O2

![Code size of each build relative to -O2](opt-levels-size-030.svg)

[^rc28]: `m68k-amigaos-gcc (AmigaDev 16.2-rc28) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^cache]: volamos `--cache --mem-wait`: the 68030's 256-byte instruction
    and data caches, and the clocks of a line fill and of a write to the
    A4000's motherboard RAM, as [README.md](README.md#timing) describes.
[^dhry-lto]: Dhrystone splits its procedures between dhry_1.c and
    dhry_2.c so that the compiler cannot inline across them, so the two
    files are built without LTO even in the LTO build.
