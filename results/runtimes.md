# Comparing C runtimes

Part of the [Benchwork results](README.md); see there for how they are
measured.

benchwork-040 built with `-O2 -m68020-60 -m68881` and
each of m68k-amigaos-gcc's C runtimes: newlib, its default, libnix
(`-mcrt=nix20`) and clib2 (`-mcrt=clib2`), by 16.2-rc29[^rc29]. Unlike the
other pages, this one is measured on Amiberry, cycle-exact, running AmigaOS
3.2.3[^amiberry]: libnix's `memcpy()` and `realloc()` call exec's
`CopyMem()`, which volamos runs natively in no time at all.

libnix is as fast as newlib and makes the program 14% smaller; clib2 takes 14%
more time and is 12% smaller. The C library's own functions decide it:

- `memcpy()`: libnix calls `CopyMem()`, the fastest for large copies, but the
  library call makes small ones take 38% longer. clib2 takes 51% longer for small
  copies.
- `memmove()`: small moves take 86% longer with libnix and 18% longer with clib2.
  Large ones are as fast with libnix as with newlib, and take 12% longer with
  clib2.
- `strtod()` takes half the time with libnix, and 3.5 times as long with clib2.
- `printf()` takes 21% less time with libnix, and 88% more with clib2.
- `qsort()` takes 2.7 times as long with libnix, and 53% longer with clib2.
- math-trans takes 5% less time with libnix, and 21% more with clib2.
- json-parse, a `malloc()` for every value and a `strtod()` for every number,
  takes 34% less time with libnix and 32% more with clib2.
- json-print, a `sprintf()` for every number, takes 3% less time with libnix and
  46% more with clib2.

Every other benchmark is within 3% of newlib.

Each bar is newlib's time divided by the runtime's, so longer is faster;
newlib is the line at 1.0. Each runtime is built with its `-mcrt`, and run
from an AmigaDOS shell on the emulated A4000[^amiberry]:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68020-60 -m68881 -mcrt=nix20" OPT=-O2
```

```
stack 65536
benchwork REPEAT 3 MINTIME 1000
```

![Speed of each benchmark relative to newlib](runtimes-040.svg)

| benchmark | newlib | libnix | clib2 |
|---|---:|---:|---:|
| dhrystone | 420 | **418 (-0.41%)** | 420 (-0.04%) |
| scene-2d | **639** | **639** | **639** |
| quantize-floyd | 911 | **910 (-0.12%)** | 911 (-0.06%) |
| lha-pack | **973** | 988 (+1.52%) | 988 (+1.59%) |
| lha-unpack | 311 | **310 (-0.32%)** | 311 (-0.08%) |
| zlib-deflate | 806 | **804 (-0.25%)** | 805 (-0.14%) |
| zlib-inflate | 275 | **274 (-0.22%)** | **274 (-0.12%)** |
| png-encode | 1597 | 1618 (+1.32%) | **1595 (-0.09%)** |
| png-decode | 1270 | **1258 (-0.93%)** | 1269 (-0.09%) |
| ftgrays | 649 | **632 (-2.57%)** | 635 (-2.10%) |
| memcpy-small | **1242** | **1242** | **1242** |
| memcpy-large | **448** | **448** | **448** |
| memcpy-var-small | **565** | 779 (+37.92%) | 854 (+51.24%) |
| memcpy-var-large | 737 | **409 (-44.45%)** | 709 (-3.70%) |
| memmove-small | **245** | 456 (+86.11%) | 288 (+17.60%) |
| memmove-large | 617 | **615 (-0.28%)** | 692 (+12.23%) |
| sort-long | **1257** | **1257 (-0.01%)** | **1257** |
| json-parse | 382 | **251 (-34.21%)** | 504 (+31.88%) |
| json-print | 250 | **243 (-2.50%)** | 364 (+46.04%) |
| wipeout-tris | **3405** | **3405** | **3405** |
| strtod | 257 | **127 (-50.54%)** | 897 (+249.51%) |
| printf | 410 | **325 (-20.65%)** | 772 (+88.30%) |
| qsort | **403** | 1077 (+167.41%) | 617 (+53.28%) |
| math-trans | 24 | **23 (-5.25%)** | 30 (+21.29%) |
| nfs3-project | **2844** | **2844** | **2844** |
| nfs3-clip | **2098** | **2098** | **2098** |
| sha512 | **1392** | **1392** | **1392** |
| aesgcm | **1134** | **1134** | **1134** |
| chacha20poly1305 | **785** | **785** | **785** |
| x25519 | **1823** | 1825 (+0.07%) | **1823** |
| **GEOMEAN** | **662** | **660 (-0.39%)** | **752 (+13.51%)** |
| **CODE SIZE** | 478940 | 410188 (-14.36%) | 421128 (-12.07%) |

## JSON across releases

json-parse and json-print alone, built the same way by each release from
rc21 to rc29, each time in ms with its change from the release before:

- rc29 inlines `strlen()`, `strcmp()` and `strncmp()`: json-parse takes 3% to 5%
  less time with every runtime.
- In rc28, json-parse takes 20% less time with libnix, and json-print 7% less.
- rc22 brought libnix's new printf and scanf engines, with which json-parse takes
  15% more time and json-print 34% more.
- The clib2 of rc22 hangs the machine in the benchmarks' setup, and rc21's no longer
  links with this version of Benchwork.
- ixemul (`-mcrt=ixemul`) cannot build Benchwork in any of them: its headers clash
  with the C++ headers of the NFS3 kernels.

Built as above with each release, and run with:

```
stack 65536
benchwork REPEAT 3 MINTIME 1000 json-parse json-print
```

| json-parse | rc21 | rc22 | rc23 | rc24 | rc25 | rc26 | rc27 | rc28 | rc29 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| newlib | 414 | 414 (-0.01%) | 414 (+0.01%) | 415 (+0.42%) | 407 (-1.91%) | 409 (+0.29%) | 409 | 400 (-2.09%) | 382 (-4.52%) |
| libnix | 282 | 323 (+14.64%) | 320 (-0.94%) | 327 (+2.18%) | 328 (+0.40%) | 329 (+0.29%) | 331 (+0.36%) | 264 (-20.23%) | 250 (-5.02%) |
| clib2 | hangs | hangs | 535 | 537 (+0.37%) | 534 (-0.63%) | 534 (+0.05%) | 534 | 522 (-2.29%) | 504 (-3.45%) |

| json-print | rc21 | rc22 | rc23 | rc24 | rc25 | rc26 | rc27 | rc28 | rc29 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| newlib | 263 | 253 (-3.78%) | 253 | 253 (-0.19%) | 250 (-0.91%) | 254 (+1.31%) | 253 (-0.01%) | 252 (-0.59%) | 250 (-0.96%) |
| libnix | 190 | 254 (+33.86%) | 255 (+0.21%) | 259 (+1.45%) | 262 (+1.47%) | 262 (-0.22%) | 262 (+0.16%) | 243 (-7.18%) | 243 |
| clib2 | hangs | hangs | 375 | 374 (-0.10%) | 369 (-1.46%) | 372 (+0.94%) | 372 | 369 (-0.90%) | 365 (-1.18%) |

[^rc29]: `m68k-amigaos-gcc (AmigaDev 16.2-rc29) 16.2.1b 20261010182711`,
    the release tarball.
[^amiberry]: Amiberry 9d3fc06bd, after v8.6.0: an A4000 with a 25 MHz
    68040, `cpu_cycle_exact`, 2 MB of chip and 128 MB of motherboard RAM,
    Kickstart 47.115 and Workbench 3.2.3. Each benchmark is the fastest of
    three repetitions, of at least a second each.
