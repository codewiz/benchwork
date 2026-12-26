# Tables for the m68k compilers

These are the numbers shown in the charts of
[Comparing m68k compilers](compilers.md), which lists the
[version](compilers.md#compilers) and the options of each compiler. The
percentages are changes from AmigaDev's gcc 6.5.0b. The best result in each
row is in bold.

## benchwork-040 on a 68040

Optimized for speed, run on a 25 MHz 68040. Times are in ms, and the code
size in bytes.

| benchmark | 6.5.0b AmigaDev | 6.5.0b bebbo | 16.2-rc29 | vbcc 2026-01-12 | SAS/C 6.58 |
|---|---:|---:|---:|---:|---:|
| dhrystone | 466 | **379 (-18.68%)** | 422 (-9.35%) | 518 (+11.13%) | 652 (+39.92%) |
| scene-2d | 2960 | **2060 (-30.38%)** | 2552 (-13.77%) | 5626 (+90.10%) | 6574 (+122.12%) |
| quantize-floyd | 1483 | **985 (-33.55%)** | 1073 (-27.66%) | 1961 (+32.26%) | 2647 (+78.55%) |
| lha-pack | 2021 | 1937 (-4.18%) | **1920 (-5.01%)** | 2002 (-0.97%) | 2118 (+4.81%) |
| lha-unpack | 396 | 378 (-4.67%) | 388 (-2.14%) | **370 (-6.60%)** | 402 (+1.56%) |
| zlib-deflate | 2250 | **2204 (-2.05%)** | 2254 (+0.16%) | 2552 (+13.41%) | 2419 (+7.50%) |
| zlib-inflate | 346 | 343 (-0.78%) | 348 (+0.49%) | **335 (-3.08%)** | 367 (+6.17%) |
| png-encode | **1675** | 1690 (+0.90%) | 1780 (+6.28%) | 2387 (+42.52%) | 2172 (+29.69%) |
| png-decode | 1408 | **1403 (-0.36%)** | 1450 (+2.96%) | 1863 (+32.34%) | 1628 (+15.60%) |
| ftgrays | 1000 | 994 (-0.58%) | **989 (-1.11%)** | 1439 (+43.82%) | 1080 (+8.02%) |
| memcpy-small | **3283** | 3308 (+0.75%) | 3453 (+5.15%) | 7242 (+120.56%) | 4378 (+33.34%) |
| memcpy-large | 4899 | 4904 (+0.10%) | **4898 (-0.02%)** | 5615 (+14.61%) | 5039 (+2.86%) |
| memcpy-var-small | 2193 | 2112 (-3.71%) | 2166 (-1.25%) | 2145 (-2.20%) | **2081 (-5.13%)** |
| memcpy-var-large | 6661 | **6425 (-3.54%)** | 6652 (-0.12%) | 7243 (+8.74%) | 6627 (-0.51%) |
| memmove-small | 1034 | 184 (-82.17%) | **175 (-83.10%)** | 2134 (+106.46%) | 1544 (+49.34%) |
| memmove-large | 2609 | **2038 (-21.90%)** | 2149 (-17.65%) | 9686 (+271.24%) | 7292 (+179.48%) |
| sort-long | 1056 | 1001 (-5.26%) | 1011 (-4.27%) | **982 (-7.06%)** | 1121 (+6.09%) |
| json-parse | 626 | **499 (-20.34%)** | 559 (-10.63%) | 523 (-16.51%) | 995 (+59.02%) |
| json-print | 671 | 681 (+1.48%) | 688 (+2.42%) | **522 (-22.28%)** | 536 (-20.22%) |
| wipeout-tris | 3374 | 3315 (-1.74%) | **3305 (-2.03%)** | 4871 (+44.37%) | 4029 (+19.42%) |
| strtod[^libc] | 430 | **390 (-9.25%)** | 429 (-0.13%) | wrong output | wrong output |
| printf[^libc] | wrong output | **800** | 811 | wrong output | wrong output |
| qsort | 473 | 476 (+0.53%) | **456 (-3.72%)** | 4889 (+933.27%) | 2581 (+445.60%) |
| math-trans[^trans] | 48 | 40 (-17.83%) | 40 (-16.40%) | wrong output | 37 (-22.85%) |
| nfs3-project[^cxx] | 2376 | 2020 (-14.98%) | **1960 (-17.51%)** | not built | not built |
| nfs3-clip[^cxx] | 2005 | 1945 (-2.98%) | **1806 (-9.90%)** | not built | not built |
| sha512[^longlong] | 7882 | 4988 (-36.72%) | **4957 (-37.11%)** | 10230 (+29.78%) | not built |
| aesgcm[^longlong] | 1871 | 1579 (-15.65%) | **1326 (-29.13%)** | 3463 (+85.04%) | not built |
| chacha20poly1305[^longlong] | 566 | **536 (-5.18%)** | 557 (-1.58%) | 1309 (+131.38%) | not built |
| x25519[^longlong] | 1442 | **1196 (-17.03%)** | 1478 (+2.53%) | failed | not built |
| **GEOMEAN** | **1209** | **1026 (-15.13%)** | **1061 (-12.20%)** | | **1587 (+31.29%)** |
| **CODE SIZE**[^size] | 244852 | 286328 (+16.94%) | 250772 (+2.42%) | 328100 (+34.00%) | 213444 (-12.83%) |

## benchwork-000 on a 68000

Optimized for speed, soft float, run on a 7.09 MHz 68000 with AmigaOS's
mathieee libraries. Times are in ms.

| benchmark | 6.5.0b AmigaDev | 6.5.0b bebbo | 16.2-rc29 | vbcc 2026-01-12 | SAS/C 6.58 |
|---|---:|---:|---:|---:|---:|
| dhrystone | 11359 | 10292 (-9.39%) | **9989 (-12.06%)** | 12943 (+13.95%) | 13759 (+21.13%) |
| scene-2d | 146862 | **52385 (-64.33%)** | 66477 (-54.74%) | 154596 (+5.27%) | 181715 (+23.73%) |
| quantize-floyd | 24331 | **17478 (-28.17%)** | 20784 (-14.58%) | 80346 (+230.22%) | 62548 (+157.07%) |
| lha-pack | 29402 | **25664 (-12.71%)** | 26270 (-10.65%) | 32608 (+10.90%) | 35669 (+21.32%) |
| lha-unpack | 8481 | **7890 (-6.97%)** | 8303 (-2.09%) | 8705 (+2.65%) | 8883 (+4.74%) |
| zlib-deflate | 18125 | **17823 (-1.67%)** | 20075 (+10.76%) | 28157 (+55.35%) | 25049 (+38.20%) |
| zlib-inflate | 5532 | **5280 (-4.56%)** | 5451 (-1.46%) | 5456 (-1.36%) | 5560 (+0.51%) |
| png-encode | 29241 | **29120 (-0.41%)** | 29674 (+1.48%) | 50864 (+73.95%) | 42335 (+44.78%) |
| png-decode | 21164 | **19732 (-6.77%)** | 21547 (+1.81%) | 29211 (+38.02%) | 31710 (+49.83%) |
| ftgrays | 28152 | 22039 (-21.72%) | **20868 (-25.87%)** | 30558 (+8.54%) | 27752 (-1.42%) |
| memcpy-small | **89701** | **89701** | 89820 (+0.13%) | 111881 (+24.73%) | 156070 (+73.99%) |
| memcpy-large | 27676 | **26742 (-3.38%)** | 27663 (-0.05%) | 32682 (+18.09%) | 73232 (+164.61%) |
| memcpy-var-small | 18132 | 15614 (-13.89%) | 17401 (-4.03%) | **15014 (-17.19%)** | 36670 (+102.24%) |
| memcpy-var-large | 26098 | **23843 (-8.64%)** | 25997 (-0.39%) | 41748 (+59.97%) | 130390 (+399.62%) |
| memmove-small | 20509 | **11460 (-44.12%)** | 13770 (-32.86%) | 44462 (+116.79%) | 33264 (+62.19%) |
| memmove-large | 32335 | 23748 (-26.56%) | **23730 (-26.61%)** | 170838 (+428.34%) | 129149 (+299.41%) |
| sort-long | 22101 | 21491 (-2.76%) | **21039 (-4.81%)** | 22094 (-0.03%) | 27801 (+25.79%) |
| json-parse | 7195 | **6451 (-10.34%)** | 6517 (-9.43%) | 7624 (+5.96%) | 13866 (+92.70%) |
| json-print | 10074 | 7508 (-25.47%) | **6786 (-32.63%)** | 12237 (+21.48%) | 7495 (-25.60%) |
| wipeout-tris | 179033 | 178085 (-0.53%) | **143909 (-19.62%)** | 200554 (+12.02%) | 337300 (+88.40%) |
| strtod[^libc] | 12313 | 7080 (-42.50%) | **6593 (-46.45%)** | wrong output | wrong output |
| printf[^libc] | 24419 | 21800 (-10.73%) | **16304 (-33.23%)** | wrong output | wrong output |
| qsort | 9318 | 9031 (-3.08%) | **8373 (-10.15%)** | 66014 (+608.46%) | 53039 (+469.21%) |
| math-trans[^trans] | 5562 | 5387 (-3.14%) | 3864 (-30.53%) | wrong output | wrong output |
| nfs3-project[^cxx] | 236892 | 227187 (-4.10%) | **182907 (-22.79%)** | not built | not built |
| nfs3-clip[^cxx] | 160189 | 159496 (-0.43%) | **131804 (-17.72%)** | not built | not built |
| sha512[^longlong] | 51324 | **39898 (-22.26%)** | 42303 (-17.58%) | 102221 (+99.17%) | not built |
| aesgcm[^longlong] | 46810 | **33407 (-28.63%)** | 35457 (-24.25%) | 89869 (+91.99%) | not built |
| chacha20poly1305[^longlong] | 37031 | **17323 (-53.22%)** | 17698 (-52.21%) | 48721 (+31.57%) | not built |
| x25519[^longlong] | failed | 41675 | **39737** | failed | not built |
| **GEOMEAN** | **22924** | **19235 (-16.09%)** | **19860 (-13.36%)** | **34070 (+48.62%)** | **39351 (+71.66%)** |

## Code size

The size in bytes of the code and constant data of the 68040 version,
optimized for size and without the C libraries. The total doesn't include
AmiSSL and the NFS3 kernels.

| component | 6.5.0b AmigaDev | 6.5.0b bebbo | 16.2-rc29 | vbcc 2026-01-12 | SAS/C 6.58 |
|---|---:|---:|---:|---:|---:|
| libpng | 109568 | 107228 (-2.1%) | **105480 (-3.7%)** | 133508 (+21.8%) | 112136 (+2.3%) |
| zlib | 34876 | 34480 (-1.1%) | **33276 (-4.6%)** | 40040 (+14.8%) | 34104 (-2.2%) |
| cJSON | 9704 | 9600 (-1.1%) | **9296 (-4.2%)** | 12944 (+33.4%) | 10432 (+7.5%) |
| LHa | 8948 | 8676 (-3.0%) | **8416 (-5.9%)** | 10796 (+20.7%) | 8796 (-1.7%) |
| FreeType's ftgrays | 4124 | 4116 (-0.2%) | **4056 (-1.6%)** | 5644 (+36.9%) | 4348 (+5.4%) |
| Dhrystone | 1392 | 1376 (-1.1%) | **1284 (-7.8%)** | 1832 (+31.6%) | 1300 (-6.6%) |
| Wipeout's kernel | 544 | **512 (-5.9%)** | **512 (-5.9%)** | 2144 (+294.1%) | 600 (+10.3%) |
| Benchwork's own code | 39200 | **38836 (-0.9%)** | 38920 (-0.7%) | 46160 (+17.8%) | 40788 (+4.1%) |
| AmiSSL | 96332 | 86148 (-10.6%) | **86084 (-10.6%)** | 147656 (+53.3%) | not built |
| NFS3 kernels | 3264 | **3132 (-4.0%)** | 3308 (+1.3%) | not built | not built |
| **TOTAL** | 208356 | 204824 (-1.7%) | **201240 (-3.4%)** | 253068 (+21.5%) | 212504 (+2.0%) |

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
