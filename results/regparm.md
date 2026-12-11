# GCC register arguments

Part of the [Benchwork results](README.md); see there for how they are
measured.

benchwork-040 built with m68k-amigaos-gcc 16.2-rc28[^rc28] and
`-O2 -m68040 -m68881`, with and without
`-mregparm`[^regparm], on the 68040.

Passing arguments in registers makes the code 2% smaller and Benchwork 0.4%
faster, and 0.6% with `-msasregparm`, which puts a third integer or pointer
argument on the stack instead of in a register of the other kind. Call-heavy
code gains most: Dhrystone 10.5%, ftgrays 3 to 5%, x25519 up to 2.6% and LHa
up to 2%. Some benchmarks lose with `-mregparm=2` and `-mregparm=4`:
json-parse 5 to 6%, memcpy-small 5.5% and scene-2d up to 2%.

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
| dhrystone | 375 | 336 (-10.45%) | **335 (-10.67%)** | **335 (-10.67%)** |
| scene-2d | **1043** | 1051 (+0.78%) | 1063 (+1.98%) | 1051 (+0.78%) |
| quantize-floyd | 901 | 900 (-0.05%) | 900 (-0.09%) | **899 (-0.12%)** |
| lha-pack | 1874 | 1859 (-0.81%) | **1836 (-2.03%)** | 1842 (-1.71%) |
| lha-unpack | 368 | **360 (-2.04%)** | 361 (-1.72%) | **360 (-1.93%)** |
| zlib-deflate | 2142 | 2136 (-0.29%) | 2141 (-0.05%) | **2135 (-0.32%)** |
| zlib-inflate | **313** | **313 (+0.07%)** | **313 (+0.07%)** | **313 (+0.12%)** |
| png-encode | 1686 | **1676 (-0.63%)** | 1682 (-0.28%) | 1678 (-0.49%) |
| png-decode | **1357** | 1369 (+0.83%) | 1359 (+0.15%) | 1369 (+0.84%) |
| ftgrays | 869 | 846 (-2.68%) | **829 (-4.62%)** | 838 (-3.56%) |
| memcpy-small | 2557 | 2697 (+5.48%) | 2697 (+5.48%) | **2550 (-0.29%)** |
| memcpy-large | **4654** | **4654 (-0.01%)** | **4654 (-0.01%)** | **4654 (-0.01%)** |
| memcpy-var-small | 2100 | 2067 (-1.59%) | **2063 (-1.76%)** | **2063 (-1.76%)** |
| memcpy-var-large | 6327 | **6324 (-0.04%)** | 6344 (+0.27%) | 6330 (+0.06%) |
| memmove-small | **406** | **406** | **406** | **406** |
| memmove-large | 1855 | 1855 (+0.02%) | **1847 (-0.41%)** | 1855 (-0.01%) |
| sort-long | 1006 | **987 (-1.84%)** | **987 (-1.84%)** | **987 (-1.84%)** |
| json-parse | **572** | 606 (+5.98%) | 599 (+4.82%) | 582 (+1.80%) |
| json-print | 648 | **638 (-1.56%)** | 642 (-0.80%) | 648 (-0.02%) |
| wipeout-tris | **1889** | 1899 (+0.55%) | 1907 (+0.98%) | 1913 (+1.29%) |
| strtod | **366** | 367 (+0.50%) | 368 (+0.69%) | 369 (+0.93%) |
| printf | **659** | **659 (+0.11%)** | 663 (+0.66%) | 670 (+1.75%) |
| qsort | 435 | 435 (-0.03%) | 435 (+0.03%) | **434 (-0.07%)** |
| math-trans | **30** | **30 (+0.26%)** | 31 (+3.43%) | **30 (+0.19%)** |
| nfs3-project | 864 | **862 (-0.23%)** | **862 (-0.23%)** | **862 (-0.23%)** |
| nfs3-clip | **954** | 959 (+0.48%) | 955 (+0.03%) | 956 (+0.13%) |
| sha512 | 4730 | 4727 (-0.07%) | 4726 (-0.09%) | **4721 (-0.20%)** |
| aesgcm | 1069 | 1068 (-0.13%) | **1051 (-1.72%)** | 1053 (-1.48%) |
| chacha20poly1305 | 418 | **414 (-0.83%)** | **414 (-0.81%)** | 415 (-0.78%) |
| x25519 | 1242 | **1210 (-2.64%)** | 1229 (-1.05%) | 1232 (-0.83%) |
| **GEOMEAN** | **945** | **942 (-0.40%)** | **942 (-0.36%)** | **939 (-0.64%)** |
| **CODE SIZE** | 463780 | 454368 (-2.03%) | 454024 (-2.10%) | 455064 (-1.88%) |

[^rc28]: `m68k-amigaos-gcc (AmigaDev 16.2-rc28) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^regparm]: The whole program is built with `-mregparm`; newlib, which
    is not, keeps stack arguments because its headers declare its
    functions `__stdargs`. So do the functions that newlib calls back,
    `qsort()`'s comparisons, and libpng's pointer to `longjmp()`.
