# GCC register arguments

Part of the [Benchwork results](README.md); see there for how they are
measured.

benchwork-040 built with m68k-amigaos-gcc 16.2-rc29[^rc29] and
`-O2 -m68040 -m68881`, with and without
`-mregparm`[^regparm], on the 68040.

Passing arguments in registers makes the code 2% smaller and Benchwork 0.6%
faster, and 0.7% with `-msasregparm`, which puts a third integer or pointer
argument on the stack instead of in a register of the other kind. Call-heavy
code gains most: Dhrystone 7%, math-trans 4 to 5%, ftgrays 3 to 4%, LHa up to 2.5%
and x25519 up to 2%. A few benchmarks lose with `-mregparm=2` or `-mregparm=4`:
json-parse 2 to 4%, aesgcm up to 2% and printf 1%.

Each bar is the stack-argument build's time divided by the build's, so
longer is faster; stack arguments are the line at 1.0. The other builds
add `-mregparm=2`, `-mregparm=4` or `-msasregparm` to `OPT`, and each runs
twice:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68040 --fpu --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 2
```

![Speed of each benchmark relative to stack arguments](regparm-040.svg)

| benchmark | stack args | -mregparm=2 | -mregparm=4 | -msasregparm |
|---|---:|---:|---:|---:|
| dhrystone | 422 | 393 (-7.01%) | **391 (-7.39%)** | **391 (-7.39%)** |
| scene-2d | **2552** | 2560 (+0.32%) | 2573 (+0.81%) | 2560 (+0.32%) |
| quantize-floyd | 1073 | **1072 (-0.08%)** | **1072 (-0.06%)** | **1072 (-0.06%)** |
| lha-pack | 1920 | 1904 (-0.85%) | **1900 (-1.06%)** | 1906 (-0.73%) |
| lha-unpack | 387 | **378 (-2.47%)** | 382 (-1.45%) | 382 (-1.51%) |
| zlib-deflate | **2254** | 2259 (+0.22%) | 2258 (+0.14%) | 2255 (+0.02%) |
| zlib-inflate | **348** | **348 (+0.09%)** | **348 (+0.11%)** | **348 (+0.07%)** |
| png-encode | **1780** | 1787 (+0.39%) | 1790 (+0.59%) | 1791 (+0.64%) |
| png-decode | 1456 | 1461 (+0.36%) | **1452 (-0.25%)** | 1462 (+0.44%) |
| ftgrays | 991 | 959 (-3.20%) | **956 (-3.55%)** | **956 (-3.52%)** |
| memcpy-small | **3451** | 3459 (+0.24%) | 3459 (+0.23%) | 3460 (+0.25%) |
| memcpy-large | **4898** | **4898** | **4898 (-0.01%)** | **4898** |
| memcpy-var-small | 2166 | 2166 | **2162 (-0.17%)** | 2186 (+0.94%) |
| memcpy-var-large | 6652 | **6615 (-0.56%)** | 6630 (-0.33%) | 6617 (-0.52%) |
| memmove-small | **175** | **175** | **175** | **175** |
| memmove-large | 2151 | 2150 (-0.04%) | **2144 (-0.32%)** | 2150 (-0.07%) |
| sort-long | 1011 | **1000 (-1.10%)** | **1000 (-1.10%)** | **1000 (-1.10%)** |
| json-parse | 566 | 578 (+1.97%) | 587 (+3.58%) | **559 (-1.30%)** |
| json-print | 684 | **681 (-0.52%)** | 691 (+0.90%) | 687 (+0.41%) |
| wipeout-tris | 3309 | 3282 (-0.79%) | 3286 (-0.67%) | **3281 (-0.83%)** |
| strtod | 434 | 431 (-0.75%) | **429 (-1.05%)** | 430 (-0.91%) |
| printf | 794 | 803 (+1.13%) | 805 (+1.42%) | **791 (-0.41%)** |
| qsort | **455** | **455 (-0.02%)** | 456 (+0.03%) | **455 (-0.04%)** |
| math-trans | 40 | **38 (-4.53%)** | **38 (-4.93%)** | 39 (-4.09%) |
| nfs3-project | 1960 | **1958 (-0.10%)** | **1958 (-0.10%)** | **1958 (-0.10%)** |
| nfs3-clip | 1808 | 1811 (+0.17%) | **1806 (-0.07%)** | 1811 (+0.16%) |
| sha512 | 4962 | **4958 (-0.08%)** | 4960 (-0.03%) | 4960 (-0.04%) |
| aesgcm | 1327 | 1352 (+1.87%) | **1321 (-0.44%)** | 1330 (+0.22%) |
| chacha20poly1305 | 557 | **553 (-0.64%)** | **553 (-0.65%)** | **553 (-0.62%)** |
| x25519 | 1477 | **1445 (-2.15%)** | 1465 (-0.79%) | 1471 (-0.43%) |
| **GEOMEAN** | **1113** | **1106 (-0.62%)** | **1107 (-0.57%)** | **1105 (-0.69%)** |
| **CODE SIZE** | 462824 | 453392 (-2.04%) | 453044 (-2.11%) | 454088 (-1.89%) |

[^rc29]: `m68k-amigaos-gcc (AmigaDev 16.2-rc29) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^regparm]: The whole program is built with `-mregparm`; newlib, which
    is not, keeps stack arguments because its headers declare its
    functions `__stdargs`. So do the functions that newlib calls back,
    `qsort()`'s comparisons, and libpng's pointer to `longjmp()`.
