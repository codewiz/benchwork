# Tables for the m68k compilers

These are the numbers shown in the charts of
[Comparing m68k compilers](compilers.md), which lists the
[version](compilers.md#compilers) and the options of each compiler. The
percentages are changes from AmigaDev's gcc 6.5.0b. The best result in each
row is in bold.

## benchwork-040 on a 68040

Optimized for speed, run on a 25 MHz 68040. Times are in ms, and the code
size in bytes.

| benchmark | 6.5.0b AmigaDev | 6.5.0b bebbo | 16.2-rc28 | vbcc 2026-01-12 | SAS/C 6.58 |
|---|---:|---:|---:|---:|---:|
| dhrystone | 422 | 436 (+3.41%) | **375 (-11.08%)** | 473 (+12.07%) | 576 (+36.50%) |
| scene-2d | 1501 | **1026 (-31.66%)** | 1043 (-30.51%) | 2288 (+52.46%) | 3195 (+112.86%) |
| quantize-floyd | 1124 | 936 (-16.75%) | **901 (-19.88%)** | 1506 (+34.00%) | 1343 (+19.45%) |
| lha-pack | 1983 | **1812 (-8.65%)** | 1874 (-5.49%) | 1948 (-1.79%) | 2118 (+6.76%) |
| lha-unpack | 372 | 357 (-4.05%) | 368 (-1.28%) | **352 (-5.48%)** | 397 (+6.70%) |
| zlib-deflate | 2097 | **2021 (-3.62%)** | 2142 (+2.12%) | 2454 (+17.03%) | 2297 (+9.52%) |
| zlib-inflate | 311 | 312 (+0.13%) | 313 (+0.48%) | **304 (-2.43%)** | 329 (+5.65%) |
| png-encode | **1588** | 1595 (+0.45%) | 1686 (+6.21%) | 2325 (+46.47%) | 2097 (+32.11%) |
| png-decode | 1325 | **1322 (-0.26%)** | 1358 (+2.49%) | 1896 (+43.13%) | 1668 (+25.89%) |
| ftgrays | 874 | 878 (+0.49%) | **869 (-0.59%)** | 1253 (+43.35%) | 931 (+6.51%) |
| memcpy-small | 2578 | 2738 (+6.22%) | **2557 (-0.79%)** | 5668 (+119.88%) | 3564 (+38.25%) |
| memcpy-large | 4660 | 4660 | **4654 (-0.12%)** | 5570 (+19.52%) | 4829 (+3.62%) |
| memcpy-var-small | 2148 | 2096 (-2.44%) | 2101 (-2.21%) | 2114 (-1.57%) | **1983 (-7.69%)** |
| memcpy-var-large | 6330 | 6347 (+0.26%) | **6327 (-0.05%)** | 7233 (+14.27%) | 6349 (+0.30%) |
| memmove-small | 906 | 490 (-45.94%) | **406 (-55.19%)** | 2132 (+135.38%) | 1530 (+68.98%) |
| memmove-large | 2460 | 1884 (-23.42%) | **1855 (-24.58%)** | 9686 (+293.78%) | 7292 (+196.44%) |
| sort-long | 1044 | 1024 (-1.96%) | 1006 (-3.68%) | **1001 (-4.13%)** | 1163 (+11.37%) |
| json-parse | 600 | 605 (+0.76%) | 572 (-4.76%) | **508 (-15.38%)** | 880 (+46.69%) |
| json-print | 645 | 694 (+7.55%) | 647 (+0.30%) | 477 (-26.07%) | **458 (-29.02%)** |
| wipeout-tris | 1910 | **1848 (-3.26%)** | 1890 (-1.02%) | 3173 (+66.17%) | 2368 (+24.02%) |
| strtod[^libc] | **350** | 369 (+5.56%) | 366 (+4.68%) | wrong output | wrong output |
| printf[^libc] | wrong output | wrong output | **659** | wrong output | wrong output |
| qsort | 441 | 449 (+1.79%) | **435 (-1.51%)** | 3859 (+774.27%) | 2491 (+464.47%) |
| math-trans[^trans] | 37 | 40 (+6.55%) | 30 (-19.01%) | wrong output | 23 (-39.55%) |
| nfs3-project[^cxx] | 1168 | **838 (-28.27%)** | 864 (-26.04%) | not built | not built |
| nfs3-clip[^cxx] | 1037 | **914 (-11.93%)** | 954 (-7.99%) | not built | not built |
| sha512[^longlong] | 7669 | 5401 (-29.57%) | **4731 (-38.31%)** | 10390 (+35.48%) | not built |
| aesgcm[^longlong] | 1383 | 1077 (-22.18%) | **1069 (-22.73%)** | 3403 (+145.97%) | not built |
| chacha20poly1305[^longlong] | 420 | **408 (-2.68%)** | 418 (-0.43%) | 1023 (+143.78%) | not built |
| x25519[^longlong] | **1190** | 1353 (+13.78%) | 1243 (+4.47%) | failed | not built |
| **GEOMEAN** | **1050** | **984 (-6.28%)** | **954 (-9.12%)** | | **1353 (+28.85%)** |
| **CODE SIZE**[^size] | 244840 | 291204 (+18.94%) | 250608 (+2.36%) | 328084 (+34.00%) | 213432 (-12.83%) |

## benchwork-000 on a 68000

Optimized for speed, soft float, run on a 7.09 MHz 68000 with AmigaOS's
mathieee libraries. Times are in ms.

| benchmark | 6.5.0b AmigaDev | 6.5.0b bebbo | 16.2-rc28 | vbcc 2026-01-12 | SAS/C 6.58 |
|---|---:|---:|---:|---:|---:|
| dhrystone | 11359 | 10715 (-5.66%) | **10429 (-8.19%)** | 12943 (+13.95%) | 13759 (+21.13%) |
| scene-2d | 146862 | **62086 (-57.72%)** | 72706 (-50.49%) | 154596 (+5.27%) | 181715 (+23.73%) |
| quantize-floyd | 24331 | 23604 (-2.99%) | **22372 (-8.05%)** | 80346 (+230.22%) | 62548 (+157.07%) |
| lha-pack | 29402 | **25661 (-12.72%)** | 26833 (-8.74%) | 32608 (+10.90%) | 35669 (+21.32%) |
| lha-unpack | 8481 | **8078 (-4.75%)** | 8303 (-2.09%) | 8705 (+2.65%) | 8883 (+4.74%) |
| zlib-deflate | 18125 | **17823 (-1.67%)** | 20080 (+10.79%) | 28157 (+55.35%) | 25049 (+38.20%) |
| zlib-inflate | 5532 | **5430 (-1.84%)** | 5452 (-1.45%) | 5456 (-1.36%) | 5560 (+0.51%) |
| png-encode | 29241 | **29120 (-0.41%)** | 29696 (+1.56%) | 50864 (+73.95%) | 42335 (+44.78%) |
| png-decode | **21164** | 21439 (+1.30%) | 21593 (+2.03%) | 29211 (+38.02%) | 31710 (+49.83%) |
| ftgrays | 28152 | 26526 (-5.78%) | **22597 (-19.73%)** | 30558 (+8.54%) | 27752 (-1.42%) |
| memcpy-small | **89701** | **89701** | 89820 (+0.13%) | 111881 (+24.73%) | 156070 (+73.99%) |
| memcpy-large | 27676 | 27678 (+0.01%) | **27663 (-0.05%)** | 32682 (+18.09%) | 73232 (+164.61%) |
| memcpy-var-small | 18132 | 18025 (-0.59%) | 17401 (-4.03%) | **15014 (-17.19%)** | 36670 (+102.24%) |
| memcpy-var-large | 26098 | 26079 (-0.07%) | **25997 (-0.39%)** | 41748 (+59.97%) | 130390 (+399.62%) |
| memmove-small | 20509 | 13933 (-32.06%) | **13770 (-32.86%)** | 44462 (+116.79%) | 33264 (+62.19%) |
| memmove-large | 32335 | 23748 (-26.56%) | **23730 (-26.61%)** | 170838 (+428.34%) | 129149 (+299.41%) |
| sort-long | 22101 | 22097 (-0.02%) | **21039 (-4.81%)** | 22094 (-0.03%) | 27801 (+25.79%) |
| json-parse | 7195 | **6690 (-7.02%)** | 7141 (-0.75%) | 7624 (+5.96%) | 13866 (+92.70%) |
| json-print | 10074 | 9584 (-4.87%) | 8346 (-17.15%) | 12237 (+21.48%) | **7495 (-25.60%)** |
| wipeout-tris | 179033 | **178085 (-0.53%)** | 180539 (+0.84%) | 200554 (+12.02%) | 337300 (+88.40%) |
| strtod[^libc] | 12313 | 10850 (-11.89%) | **7127 (-42.12%)** | wrong output | wrong output |
| printf[^libc] | 24419 | 22437 (-8.12%) | **20951 (-14.20%)** | wrong output | wrong output |
| qsort | 9318 | 9412 (+1.01%) | **9262 (-0.60%)** | 66014 (+608.46%) | 53039 (+469.21%) |
| math-trans[^trans] | 5562 | 5430 (-2.36%) | 5253 (-5.55%) | wrong output | wrong output |
| nfs3-project[^cxx] | 236892 | **226975 (-4.19%)** | 230332 (-2.77%) | not built | not built |
| nfs3-clip[^cxx] | 160189 | 158518 (-1.04%) | **157310 (-1.80%)** | not built | not built |
| sha512[^longlong] | 51324 | **39898 (-22.26%)** | 42303 (-17.58%) | 102221 (+99.17%) | not built |
| aesgcm[^longlong] | 46810 | **33407 (-28.63%)** | 35457 (-24.25%) | 89869 (+91.99%) | not built |
| chacha20poly1305[^longlong] | 37031 | 17637 (-52.37%) | **17509 (-52.72%)** | 48721 (+31.57%) | not built |
| x25519[^longlong] | failed | 41675 | **39733** | failed | not built |
| **GEOMEAN** | **22924** | **20801 (-9.26%)** | **20766 (-9.41%)** | **34070 (+48.62%)** | **39351 (+71.66%)** |

## Code size

The size in bytes of the code and constant data of the 68040 version,
optimized for size and without the C libraries. The total doesn't include
AmiSSL and the NFS3 kernels.

| component | 6.5.0b AmigaDev | 6.5.0b bebbo | 16.2-rc28 | vbcc 2026-01-12 | SAS/C 6.58 |
|---|---:|---:|---:|---:|---:|
| libpng | 109568 | 107312 (-2.1%) | **105472 (-3.7%)** | 133508 (+21.8%) | 112136 (+2.3%) |
| zlib | 34876 | 34360 (-1.5%) | **33276 (-4.6%)** | 40040 (+14.8%) | 34104 (-2.2%) |
| cJSON | 9704 | 9600 (-1.1%) | **9264 (-4.5%)** | 12944 (+33.4%) | 10432 (+7.5%) |
| LHa | 8948 | 8672 (-3.1%) | **8416 (-5.9%)** | 10796 (+20.7%) | 8796 (-1.7%) |
| FreeType's ftgrays | 4124 | 4132 (+0.2%) | **4056 (-1.6%)** | 5644 (+36.9%) | 4348 (+5.4%) |
| Dhrystone | 1392 | 1380 (-0.9%) | **1280 (-8.0%)** | 1832 (+31.6%) | 1300 (-6.6%) |
| Wipeout's kernel | 544 | **512 (-5.9%)** | **512 (-5.9%)** | 2144 (+294.1%) | 600 (+10.3%) |
| Benchwork's own code | 39188 | **38840 (-0.9%)** | 38920 (-0.7%) | 46160 (+17.8%) | 40788 (+4.1%) |
| AmiSSL | 96332 | 88460 (-8.2%) | **86084 (-10.6%)** | 147656 (+53.3%) | not built |
| NFS3 kernels | 3264 | **3164 (-3.1%)** | 3308 (+1.3%) | not built | not built |
| **TOTAL** | 208344 | 204808 (-1.7%) | **201196 (-3.4%)** | 253068 (+21.5%) | 212504 (+2.0%) |

[^libc]: The strtod functions of vbcc and SAS/C read some numbers wrong, and
    the printf functions of vbcc, SAS/C and, on the 68040, gcc 6.5 print some
    wrong. The geomean doesn't include these two benchmarks.
[^trans]: vbcc's check value for math-trans differs. The geomean for the
    68040 includes this benchmark, so vbcc doesn't have one. On the 68000, a
    logarithm in the SAS/C build is also accurate to only seven digits, and
    the geomean doesn't include the benchmark.
[^cxx]: The NFS3 kernels are C++, and only gcc builds them. The geomean
    doesn't include them.
[^longlong]: These benchmarks use 64-bit integers, which SAS/C 6.58 doesn't
    support. The geomean doesn't include them. The self-test of x25519 fails
    where the compiler miscompiles it: vbcc from `-O1` up, and AmigaDev's
    gcc 6.5 for the 68000.
[^size]: The size of the same files as the total in [Code size](#code-size),
    but optimized for speed.
