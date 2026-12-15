# Emu68 on PiStorm

This page is part of the [Benchwork results](README.md). It collects the
Emu68 results that users sent in; [the emulator comparison](emulators.md)
shows the latest one.

[Emu68](https://github.com/michalsc/Emu68) is a JIT that runs on the
Raspberry Pi of a PiStorm in place of the Amiga's CPU, while AmigaOS runs
on the Amiga's own chipset. Benchwork reads the time from the Amiga's E
clock, so the times are real time. Each run used the benchwork-040 binary
that was current then, so each is compared with the same binary on the
cycle-counted 25 MHz 68040 of the other pages, with the caches and memory
of an A3640:

```shell
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork-040 REPEAT 1
```

Each cell gives the time and, in parentheses, the speedup over the 68040
running the same binary. The geomeans use the 21 benchmarks that every
binary has and that Emu68 gets right: Benchwork 2.0 lacks the JSON
benchmarks, sort-long and the C library group, 2.1 lacks sort-long and the
C library group, and Emu68's FPU rounds the two nfs3 kernels
differently[^fpu].

![Speed of each benchmark relative to a 25 MHz 68040 running the same binary](emu68-040.svg)

The same data as a table, in milliseconds:

| benchmark | Pi 4, 1800 MHz | Pi 4, 2100 MHz | CM5 | CM5, rc28 |
|---|---:|---:|---:|---:|
| dhrystone | 11.9 (35.4x) | 10.8 (38.9x) | 5.15 (81.4x) | 4.70 (80.5x) |
| scene-2d | 10.9 (98.4x) | 9.00 (119.3x) | 6.07 (176.9x) | 6.87 (151.9x) |
| quantize-floyd | 14.3 (62.6x) | 12.8 (70.2x) | 7.09 (128.1x) | 6.75 (133.5x) |
| lha-pack | 33.8 (59.7x) | 27.6 (73.1x) | 14.5 (138.8x) | 13.4 (139.9x) |
| lha-unpack | 8.59 (43.7x) | 6.84 (54.9x) | 3.52 (104.8x) | 3.63 (100.4x) |
| zlib-deflate | 21.4 (103.1x) | 18.8 (117.4x) | 9.37 (235.6x) | 12.3 (174.3x) |
| zlib-inflate | 7.06 (49.9x) | 5.90 (59.7x) | 2.92 (120.2x) | 2.74 (114.3x) |
| png-encode | 40.2 (43.0x) | 36.3 (47.6x) | 18.2 (95.1x) | 19.1 (87.8x) |
| png-decode | 27.3 (51.7x) | 24.3 (57.9x) | 12.5 (112.4x) | 12.2 (112.3x) |
| ftgrays | 20.0 (43.3x) | 17.7 (48.9x) | 8.66 (100.4x) | 8.69 (99.9x) |
| memcpy-small | 19.0 (155.4x) | 15.1 (195.2x) | 11.2 (278.3x) | 10.3 (247.3x) |
| memcpy-large | 5.35 (878.4x) | 4.81 (976.9x) | 3.95 (1189.5x) | 3.92 (1185.9x) |
| memcpy-var-small | 26.9 (91.6x) | 22.9 (107.4x) | 10.9 (230.3x) | 11.3 (185.3x) |
| memcpy-var-large | 11.4 (561.6x) | 10.4 (618.3x) | 6.89 (927.8x) | 6.96 (909.6x) |
| memmove-small | 19.8 (46.8x) | 15.7 (58.8x) | 9.35 (98.8x) | 7.19 (56.4x) |
| memmove-large | 12.8 (187.3x) | 10.8 (222.0x) | 8.32 (288.9x) | 5.33 (348.4x) |
| sort-long |  |  |  | 13.9 (72.1x) |
| json-parse |  |  | 5.31 (97.6x) | 5.34 (107.6x) |
| json-print |  |  | 3.54 (182.3x) | 3.46 (187.5x) |
| wipeout-tris | 21.8 (87.0x) | 18.9 (100.6x) | 11.5 (169.7x) | 11.8 (160.0x) |
| strtod |  |  |  | 1.97 (187.2x) |
| printf |  |  |  | 3.81 (175.0x) |
| qsort |  |  |  | 6.48 (67.1x) |
| math-trans |  |  |  | 0.110 (269.4x) |
| nfs3-project[^fpu] | 43.8 (24.3x) | 37.2 (28.6x) | 17.0 (62.6x) | 14.3 (60.6x) |
| nfs3-clip[^fpu] | 27.7 (34.4x) | 22.7 (42.0x) | 12.4 (76.9x) | 12.8 (74.4x) |
| sha512 | 21.3 (286.4x) | 18.3 (334.0x) | 6.80 (899.2x) | 5.55 (852.0x) |
| aesgcm | 9.81 (117.9x) | 8.43 (137.1x) | 4.91 (234.8x) | 3.84 (278.4x) |
| chacha20poly1305 | 4.38 (100.3x) | 3.70 (118.7x) | 2.17 (202.8x) | 2.09 (199.6x) |
| x25519 | 7.13 (176.1x) | 6.17 (203.5x) | 3.25 (385.9x) | 2.86 (431.8x) |
| **GEOMEAN** | **14.4 (99.5x)** | **12.3 (116.0x)** | **6.91 (207.6x)** | **6.54 (196.4x)** |

## The runs

- Pi 4, 1800 MHz and 2100 MHz, sent by mschulz:
  - a classic PiStorm (PocketStorm) with a Raspberry Pi 4 8 GB
    (Cortex-A72), run at both clocks;
  - Emu68 1.1 beta 2, from late October 2026;
  - the Benchwork 2.0 release, built with 16.2-rc19.
- CM5, sent by @riker77 in
  [#11](https://github.com/codewiz/benchwork/issues/11):
  - a PiStorm32 Lite in an A1200 with a Raspberry Pi Compute Module 5
    Lite 2 GB (Cortex-A76 at 2400 MHz);
  - Emu68 1.1 beta 2, built on 2026-12-10 from 102f057 with local changes;
  - the Benchwork 2.1 release, built with 16.2-rc23.
- CM5, rc28: the same machine with the CI build of 4804802, built with
  16.2-rc28. Its code is the same as the binary on the
  [emulator comparison](emulators.md).

The CM5 is about twice as fast as the Pi 4 at 1800 MHz, with a clock only
1.33 times as high. Its Cortex-A76 does more per clock than the Pi 4's
Cortex-A72, but it also ran an Emu68 build a month newer, and these runs
cannot tell the two effects apart.

The two CM5 columns are the same machine with two binaries. rc28's binary
is 6% faster than 2.1's on Emu68 but 12% faster on the 68040, so its
speedups are lower. zlib-deflate is the exception: with rc28's binary it
is 31% slower on Emu68, and 3% faster on the 68040.

## Sending a run

Run the benchwork-040 of the [latest
release](https://github.com/codewiz/benchwork/releases/latest) from a
shell, with nothing else running:

```shell
benchwork-040 REPEAT 20 MINTIME 100 FASTMEM
```

Then open an issue with its output and that of `Emu68Info idstring` and
`Emu68Info board`, and say which PiStorm and Amiga it ran on.

[^fpu]: The 68040 gives a12e9d08 and b256492e for nfs3-project and
    nfs3-clip with every binary. Emu68 gives 8599502a and 50ad9de3 with
    Benchwork 2.0 and 2.1, and 630fd5e3 and 9a072ff4 with rc28's binary.
    Both kernels are floating point, so its FPU probably rounds some
    results differently.
