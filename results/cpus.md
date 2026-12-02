# Comparing GCC code generation per CPU

Part of the [Benchwork results](README.md); see there for how they are
measured.

## 68000, 68020, 68020-60-FP, 68040-FP

The release binaries that run on a 68040, built with
m68k-amigaos-gcc 16.2-rc27[^rc27] by `make release`, all run on the same
emulated 68040. The columns therefore show what the compiler gains from
being allowed each CPU's instructions, not how fast those CPUs are.
68020-60-FP is benchwork-020-060fp, built with `-m68020-60 -m68881`, which
runs on any 68020 or later with an FPU.

`-m68020-60` cannot use the 32x32->64 `muls.l` and `mulu.l`, which the
68060 lacks, so chacha20poly1305 and x25519 build each such multiply from
16-bit `mulu.w`: 897 of them in curve25519.o, against 226 `muls.l` for the
68040. Up to rc18 they were calls to `__muldi3`; rc19 inlines them
(AmigaPorts/gcc#112).

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc release-binaries
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp-emulate --libs-dir <Libs> --stack 65536 -- benchwork-000 REPEAT 1
```

`benchwork-020`, `benchwork-020-060fp` and `benchwork-040` run the same way.

| benchmark | 68000 | 68020 | 68020-60-FP | 68040-FP |
|---|---:|---:|---:|---:|
| dhrystone | 462 | 440 (-4.85%) | 432 (-6.58%) | 433 (-6.23%) |
| scene-2d | 3713 | 1041 (-71.95%) | 1121 (-69.79%) | 1017 (-72.61%) |
| quantize-floyd | 845 | 658 (-22.15%) | 678 (-19.80%) | 658 (-22.15%) |
| lha-pack | 1216 | 1129 (-7.12%) | 1089 (-10.46%) | 1103 (-9.25%) |
| lha-unpack | 309 | 300 (-2.84%) | 285 (-7.79%) | 297 (-3.77%) |
| zlib-deflate | 840 | 810 (-3.61%) | 797 (-5.18%) | 803 (-4.42%) |
| zlib-inflate | 212 | 211 (-0.14%) | 205 (-3.04%) | 205 (-3.33%) |
| png-encode | 1313 | 1263 (-3.80%) | 1279 (-2.55%) | 1290 (-1.71%) |
| png-decode | 1079 | 982 (-9.01%) | 992 (-8.06%) | 978 (-9.30%) |
| ftgrays | 962 | 662 (-31.27%) | 659 (-31.49%) | 656 (-31.83%) |
| memcpy-small | 2436 | 852 (-65.01%) | 852 (-65.01%) | 852 (-65.01%) |
| memcpy-large | 688 | 285 (-58.64%) | 285 (-58.64%) | 285 (-58.64%) |
| memcpy-var-small | 556 | 523 (-5.96%) | 515 (-7.38%) | 515 (-7.38%) |
| memcpy-var-large | 598 | 593 (-0.84%) | 592 (-1.04%) | 592 (-1.04%) |
| memmove-small | 919 | 904 (-1.67%) | 904 (-1.60%) | 904 (-1.67%) |
| memmove-large | 957 | 956 (-0.12%) | 956 (-0.11%) | 956 (-0.12%) |
| json-parse | 423 | 420 (-0.89%) | 411 (-3.00%) | 412 (-2.67%) |
| json-print | 370 | 289 (-21.82%) | 261 (-29.33%) | 262 (-29.13%) |
| wipeout-tris[^softfloat] | 2315 | 2305 (-0.43%) | 912 (-60.63%) | 873 (-62.30%) |
| nfs3-project[^softfloat] | 3302 | 3246 (-1.70%) | 1070 (-67.60%) | 1058 (-67.96%) |
| nfs3-clip[^softfloat] | 2742 | 2645 (-3.56%) | 989 (-63.95%) | 965 (-64.80%) |
| sha512 | 1089 | 1042 (-4.27%) | 1042 (-4.29%) | 1042 (-4.29%) |
| aesgcm | 953 | 824 (-13.47%) | 813 (-14.66%) | 803 (-15.73%) |
| chacha20poly1305 | 687 | 390 (-43.21%) | 652 (-5.10%) | 401 (-41.67%) |
| x25519 | 1720 | 546 (-68.28%) | 1746 (+1.53%) | 547 (-68.20%) |
| **GEOMEAN** | **947** | **732 (-22.76%)** | **688 (-27.34%)** | **640 (-32.40%)** |
| **CODE SIZE** | 483232 | 458020 (-5.22%) | 458948 (-5.03%) | 443960 (-8.13%) |

## On a 68060

There is no point in building with `-m68060`: it generates practically
the same code as `-m68020-60`, which also runs on every other 68020+. Emulated 50 MHz 68060 with its
caches modeled[^cache], built by rc27[^rc27] with each column's flags:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68020-60 -m68881" OPT="-O2 -fomit-frame-pointer"
volamos --clock-mhz 50 --cpu 68060 --fpu --cache --fpsp-emulate --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

| benchmark | -m68020-60 -m68881 | -m68060 -m68881 |
|---|---:|---:|
| dhrystone | **168** | **168** |
| scene-2d | **416** | **416** |
| quantize-floyd | **262** | **262** |
| lha-pack | 418 | **415 (-0.71%)** |
| lha-unpack | **115** | **115 (-0.01%)** |
| zlib-deflate | **291** | **291** |
| zlib-inflate | **73** | **73** |
| png-encode | **373** | **373 (-0.04%)** |
| png-decode | **274** | **274 (+0.19%)** |
| ftgrays | **263** | **263 (-0.04%)** |
| memcpy-small | **435** | **435** |
| memcpy-large | **123** | **123** |
| memcpy-var-small | **218** | **218** |
| memcpy-var-large | **176** | **176** |
| memmove-small | **235** | **235** |
| memmove-large | **182** | **182 (-0.11%)** |
| json-parse | 170 | **168 (-1.13%)** |
| json-print | **111** | **111 (+0.39%)** |
| wipeout-tris | **383** | **383** |
| nfs3-project | **443** | **443** |
| nfs3-clip | **410** | **410** |
| sha512 | **502** | **502** |
| aesgcm | **282** | **282** |
| chacha20poly1305 | **177** | **177** |
| x25519 | **502** | **502** |
| **GEOMEAN** | **248** | **248 (-0.06%)** |
| **CODE SIZE** | 458948 | 458064 (-0.19%) |

[^rc27]: `m68k-amigaos-gcc (AmigaDev 16.2-rc27) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^cache]: volamos `--cache`: a direct-mapped instruction cache, so a miss
    costs a memory fetch. It does not model the data cache or bus wait
    states.
[^softfloat]: The 68000 and 68020 builds are soft float, and newlib's
    float arithmetic calls the mathieee libraries: every float operation of
    wipeout-tris and most of the work of the NFS3 kernels. volamos runs its
    own native versions of those at zero cycles, so these runs load the
    68k code of AmigaOS 3.2's instead (mathieeesingbas 47.1,
    mathieeedoubbas 47.3, mathieeesingtrans 45.11, mathieeedoubtrans 47.2,
    with `tools/regen-results.sh --libs-dir`). With the native ones, these
    three benchmarks measured 27% to 33% faster on the 68000.
