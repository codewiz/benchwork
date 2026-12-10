# GCC register arguments

Part of the [Benchwork results](README.md); see there for how they are
measured.

benchwork-040 built with m68k-amigaos-gcc 16.2-rc27[^rc27] and
`-O2 -m68040 -m68881`, with and without
`-mregparm`[^regparm], on the 68040.

Passing arguments in registers makes the code 2% smaller and Benchwork 0.6%
faster, and 1.0% with `-msasregparm`, which puts a third integer or pointer
argument on the stack instead of in a register of the other kind. Call-heavy
code gains most: Dhrystone 10 to 12%, LHa up to 3%, ftgrays 2 to 3%, and
math-trans 5 to 7% except with four register arguments. Some benchmarks lose
with `-mregparm=2`: aesgcm 3.8%, x25519 2.9% and wipeout-tris 2.1%.

Each bar is the stack-argument build's time divided by the build's, so
longer is faster; stack arguments are the line at 1.0. The other builds
add `-mregparm=2`, `-mregparm=4` or `-msasregparm` to `OPT`, and each runs
twice:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 2
```

![Speed of each benchmark relative to stack arguments](regparm-040.svg)

| benchmark | stack args | -mregparm=2 | -mregparm=4 | -msasregparm |
|---|---:|---:|---:|---:|
| dhrystone | 446 | 400 (-10.44%) | **395 (-11.51%)** | 399 (-10.62%) |
| scene-2d | **1058** | 1062 (+0.35%) | 1071 (+1.25%) | 1061 (+0.35%) |
| quantize-floyd | **900** | **900 (+0.04%)** | 901 (+0.12%) | **900 (+0.03%)** |
| lha-pack | 2013 | 1965 (-2.36%) | **1957 (-2.77%)** | **1957 (-2.77%)** |
| lha-unpack | 369 | **363 (-1.69%)** | 368 (-0.36%) | 364 (-1.40%) |
| zlib-deflate | 2212 | 2203 (-0.45%) | **2200 (-0.55%)** | **2200 (-0.57%)** |
| zlib-inflate | 321 | **320 (-0.26%)** | **320 (-0.23%)** | **320 (-0.19%)** |
| png-encode | 1704 | **1698 (-0.36%)** | 1699 (-0.29%) | 1701 (-0.20%) |
| png-decode | 1379 | 1380 (+0.10%) | 1380 (+0.05%) | **1369 (-0.75%)** |
| ftgrays | 861 | 847 (-1.59%) | 838 (-2.66%) | **836 (-2.89%)** |
| memcpy-small | 2564 | **2555 (-0.36%)** | **2555 (-0.35%)** | **2555 (-0.35%)** |
| memcpy-large | **4654** | **4654 (-0.01%)** | **4654** | **4654** |
| memcpy-var-small | **2063** | 2098 (+1.69%) | 2067 (+0.17%) | 2079 (+0.77%) |
| memcpy-var-large | **6329** | 6335 (+0.10%) | 6333 (+0.07%) | 6333 (+0.07%) |
| memmove-small | **904** | **904** | **904** | **904** |
| memmove-large | 2393 | **2384 (-0.35%)** | 2394 (+0.05%) | **2384 (-0.36%)** |
| json-parse | 549 | 535 (-2.53%) | 551 (+0.34%) | **534 (-2.71%)** |
| json-print | 647 | 643 (-0.58%) | 641 (-0.96%) | **639 (-1.31%)** |
| wipeout-tris | 1890 | 1930 (+2.08%) | 1890 (-0.01%) | **1884 (-0.32%)** |
| strtod | **359** | 363 (+1.00%) | 363 (+1.09%) | 361 (+0.53%) |
| printf | 673 | **671 (-0.26%)** | 672 (-0.02%) | 688 (+2.27%) |
| qsort | **435** | **435 (-0.08%)** | **435 (-0.04%)** | **435 (-0.05%)** |
| math-trans | 38 | **36 (-5.23%)** | 39 (+0.16%) | **36 (-6.72%)** |
| nfs3-project | 1058 | **1044 (-1.32%)** | 1048 (-0.95%) | 1050 (-0.76%) |
| nfs3-clip | 965 | **962 (-0.32%)** | 965 (-0.06%) | **962 (-0.33%)** |
| sha512 | 6192 | **6129 (-1.01%)** | 6130 (-1.00%) | **6129 (-1.01%)** |
| aesgcm | **1180** | 1225 (+3.79%) | 1198 (+1.52%) | 1197 (+1.38%) |
| chacha20poly1305 | **440** | 441 (+0.23%) | 441 (+0.19%) | 441 (+0.22%) |
| x25519 | **1263** | 1299 (+2.88%) | 1267 (+0.33%) | 1269 (+0.51%) |
| **GEOMEAN** | **1019** | **1013 (-0.62%)** | **1013 (-0.59%)** | **1009 (-0.97%)** |
| **CODE SIZE** | 460568 | 451128 (-2.05%) | 450716 (-2.14%) | 451984 (-1.86%) |

[^rc27]: `m68k-amigaos-gcc (AmigaDev 16.2-rc27) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^regparm]: The whole program is built with `-mregparm`; newlib, which
    is not, keeps stack arguments because its headers declare its
    functions `__stdargs`. So do the functions that newlib calls back,
    `qsort()`'s comparisons, and libpng's pointer to `longjmp()`.
