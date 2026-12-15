# Comparing m68k emulators

This page is part of the [Benchwork results](README.md). Unlike the
others, it measures the emulators rather than the code they run.

benchwork-040, built with m68k-amigaos-gcc 16.2-rc28[^gcc], runs on the
JIT or the fastest interpreter of each emulator. All of them but Emu68 run
on one host, an AMD Ryzen AI 9 HX 370 under Linux held at its nominal
2 GHz; Emu68 ran on the Raspberry Pi of a PiStorm[^emu68].
The first column is the same binary on the cycle-counted 25 MHz 68040 of
the other pages, with the caches and memory of an A3640, and each cell
gives the time and how many times faster than that 68040 the emulator ran.

The geomeans use the 27 benchmarks that every column ran correctly: Emu68's
FPU emulation rounds the two nfs3 kernels differently, and vamos's gets
nfs3-clip and math-trans wrong.

Each bar is the 68040's time divided by the emulator's, so longer bars are
faster. The axis is logarithmic: the emulators are up to three orders of
magnitude apart. The 68040 column and the volamos one run as below, the
other emulators as [How the emulators were run](#how-the-emulators-were-run)
describes:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68040 --fpu --fpsp --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
volamos --jit --cpu 68040 --stack 65536 -- benchwork REPEAT 3 MINTIME 1000
```

![Speed of each benchmark relative to a 25 MHz 68040](emulators-040.svg)

The same data as a table, in milliseconds:

| benchmark | 25 MHz 68040 | Copperline | vamos | volamos | Amiberry | Emu68[^emu68] |
|---|---:|---:|---:|---:|---:|---:|
| dhrystone | 378 | 184 (2.1x) | 137 (2.8x) | 98.4 (3.8x) | 4.72 (80.1x) | 4.70 (80.5x) |
| scene-2d | 1043 | 363 (2.9x) | 229 (4.6x) | 169 (6.2x) | 17.9 (58.4x) | 6.87 (151.9x) |
| quantize-floyd | 901 | 215 (4.2x) | 245 (3.7x) | 97.7 (9.2x) | 6.79 (132.7x) | 6.75 (133.5x) |
| lha-pack | 1876 | 301 (6.2x) | 329 (5.7x) | 176 (10.7x) | 14.9 (125.9x) | 13.4 (139.9x) |
| lha-unpack | 364 | 113 (3.2x) | 103 (3.5x) | 59.2 (6.1x) | 5.63 (64.6x) | 3.63 (100.4x) |
| zlib-deflate | 2142 | 202 (10.6x) | 267 (8.0x) | 121 (17.7x) | 13.2 (161.8x) | 12.3 (174.3x) |
| zlib-inflate | 313 | 70.7 (4.4x) | 80.9 (3.9x) | 37.4 (8.4x) | 3.42 (91.5x) | 2.74 (114.3x) |
| png-encode | 1681 | 251 (6.7x) | 442 (3.8x) | 142 (11.8x) | 16.6 (101.2x) | 19.1 (87.8x) |
| png-decode | 1367 | 178 (7.7x) | 336 (4.1x) | 105 (13.0x) | 16.6 (82.5x) | 12.2 (112.3x) |
| ftgrays | 868 | 295 (2.9x) | 234 (3.7x) | 137 (6.3x) | 10.7 (81.1x) | 8.69 (99.9x) |
| memcpy-small | 2559 | 371 (6.9x) | 475 (5.4x) | 332 (7.7x) | 7.38 (346.9x) | 10.3 (247.3x) |
| memcpy-large | 4654 | 69.0 (67.5x) | 165 (28.3x) | 58.2 (80.0x) | 3.45 (1349.1x) | 3.92 (1185.9x) |
| memcpy-var-small | 2103 | 138 (15.2x) | 190 (11.1x) | 85.8 (24.5x) | 12.4 (170.2x) | 11.3 (185.3x) |
| memcpy-var-large | 6326 | 84.7 (74.7x) | 240 (26.4x) | 73.3 (86.4x) | 16.0 (394.8x) | 6.96 (909.6x) |
| memmove-small | 406 | 126 (3.2x) | 157 (2.6x) | 81.9 (5.0x) | 9.24 (43.9x) | 7.19 (56.4x) |
| memmove-large | 1855 | 65.2 (28.4x) | 259 (7.2x) | 61.0 (30.4x) | 7.66 (242.1x) | 5.33 (348.4x) |
| sort-long | 1006 | 259 (3.9x) | 328 (3.1x) | 109 (9.2x) | 13.4 (74.9x) | 13.9 (72.1x) |
| json-parse | 574 | 216 (2.7x) | 140 (4.1x) | 114 (5.0x) | 6.46 (88.9x) | 5.34 (107.6x) |
| json-print | 647 | 133 (4.9x) | 104 (6.2x) | 91.9 (7.0x) | 3.76 (172.3x) | 3.46 (187.5x) |
| wipeout-tris | 1891 | 640 (3.0x) | 473 (4.0x) | 442 (4.3x) | 13.7 (138.3x) | 11.8 (160.0x) |
| strtod | 365 | 105 (3.5x) | 82.4 (4.4x) | 51.8 (7.0x) | 4.81 (75.8x) | 1.97 (187.2x) |
| printf | 662 | 197 (3.4x) | 144 (4.6x) | 99.9 (6.6x) | 6.45 (102.6x) | 3.81 (175.0x) |
| qsort | 435 | 112 (3.9x) | 127 (3.4x) | 54.7 (7.9x) | 5.63 (77.1x) | 6.48 (67.1x) |
| math-trans | 29.7 | 3.83 (7.7x) |  | 4.83 (6.1x) | 0.153 (193.9x) | 0.110 (269.4x) |
| nfs3-project[^emu68fpu] | 864 | 582 (1.5x) | 430 (2.0x) | 485 (1.8x) | 16.4 (52.8x) | 14.3 (60.6x) |
| nfs3-clip[^emu68fpu] | 953 | 587 (1.6x) | 431 (2.2x) | 412 (2.3x) | 16.7 (57.1x) | 12.8 (74.4x) |
| sha512 | 4730 | 642 (7.4x) | 440 (10.8x) | 340 (13.9x) | 21.9 (215.9x) | 5.55 (852.0x) |
| aesgcm | 1069 | 299 (3.6x) | 309 (3.5x) | 148 (7.2x) | 23.6 (45.4x) | 3.84 (278.4x) |
| chacha20poly1305 | 418 | 199 (2.1x) | 158 (2.6x) | 108 (3.9x) | 3.86 (108.3x) | 2.09 (199.6x) |
| x25519 | 1235 | 294 (4.2x) | 182 (6.8x) | 147 (8.4x) | 3.62 (341.5x) | 2.86 (431.8x) |
| **GEOMEAN** | **1077** | **189 (5.7x)** | **208 (5.2x)** | **109 (9.9x)** | **8.51 (126.6x)** | **6.11 (176.5x)** |

vamos and volamos are not Amiga emulators: they run one program on an
emulated CPU and implement the OS libraries in host code. That code runs
natively, which favors them in memcpy-var-small and memcpy-var-large, whose
copies go through exec's CopyMem(). Copperline and Amiberry boot AmigaOS
3.x on an emulated A4000 and emulate its chipset in real time alongside the
CPU. Emu68 replaces only the Amiga's CPU, and boots AmigaOS on its real
chipset.

Copperline and volamos share their CPU emulation, m68k-rs, yet volamos is
1.7 times as fast: Copperline runs the CPU alongside the chipset, at the
clock its governor sets, and volamos lets it run free.

Amiberry's JIT is 24 times as fast as vamos. Amiberry #2708 gave the JIT a
fast path for FPU instructions on x86-64 hosts, so wipeout-tris and the two
nfs3 benchmarks now gain as much over the 68040 as the integer ones.

Emu68 on a Compute Module 5 is the fastest, 1.4 times as fast as Amiberry.
[Emu68 on PiStorm](emu68.md) has all the Emu68 results that users sent in,
including older Pis and binaries.

## How the emulators were run

All times are host time. vamos and volamos derive the guest's E clock from
the host clock. Amiberry and Copperline keep the chipset, and with it the
E clock, in real time, and give the CPU the rest of the host's time, which
they only do in their fastest modes. Amiberry's JIT runs in bursts during
which the E clock stands still, so a short loop can finish before it moves.
Every emulator on this host therefore runs `benchwork-040 REPEAT 3 MINTIME 1000`, which
raises each benchmark's loop count until one repetition lasts at least a
second, and then times three repetitions.

The 68040's MMU stays off in every emulator. vamos and volamos never turn
it on, and Amiberry's is not emulated. Copperline emulates it, so its boot
volume loads no SetPatch or MMULib, which would turn it on: with them,
Copperline took 38% longer.

Amiberry and Copperline boot from a volume of their own rather than from
Workbench. Its startup sequence runs benchwork-040 and leaves the output in
a host directory. Nothing is printed until the end, so no screen opens and
the chipset fetches no bitplanes while the benchmarks run.

Each emulator runs the 68040 on one host core. With boost, the host's clock
would depend on its temperature and on which core that is, so
`tools/bench-host-prep.sh` turns boost off first, which holds every core at
its nominal 2 GHz; on this host, boost reaches 5.2 GHz on four of its
twelve cores.

- vamos[^vamos], which emulates the CPU with Musashi: `vamos --cpu 68040
  -m 8192 -s 64`.
- volamos[^volamos], as above.
- Amiberry[^amiberry]: an A4000 with a 68040 and its FPU, 32 MB of fast
  memory, no MMU and `cpu_speed=max`, the JIT with its FPU and a 16 MB
  translation cache, and no sound.
- Copperline[^copperline]: an A4000 with a 68040 and 16 MB of fast memory,
  `jit = true` and `speed = "fastest"` from a 25 MHz floor. Its governor
  set the CPU clock between 25 and 115 MHz, 40 MHz in the median. In 22%
  of its samples the host fell behind real time, by 45% on average, so the
  guest measured times about 5% shorter than the host time they took.

[^gcc]: `m68k-amigaos-gcc (AmigaDev 16.2-rc28) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^vamos]: vamos from cnvogelg/amitools a2fd4d36, with machine68k 0.5.2.
[^volamos]: volamos dc2106c, after 0.25.0, with m68k-rs 0.18.4.
[^amiberry]: Amiberry 4bbb7bff7, after v8.5.0.
[^copperline]: Copperline 65863419, after v1.3.0.
[^emu68]: Emu68 1.1 beta 2, built from 102f057 with local changes, on a
    PiStorm32 Lite in an A1200 with a Raspberry Pi Compute Module 5 at
    2400 MHz, measured by @riker77
    ([#11](https://github.com/codewiz/benchwork/issues/11)) with
    `benchwork-040 REPEAT 20 MINTIME 100 FASTMEM`. Benchwork reads the time
    from the Amiga's E clock, so the shorter repetitions are accurate. It
    ran the CI build of 4804802, which has the same code as the binary of
    the other columns. Its speedups are against that build on the 68040,
    where it runs 0.1% slower than the page's own build.
[^emu68fpu]: Emu68's check values for nfs3-project and nfs3-clip are
    630fd5e3 and 9a072ff4, where the 68040 and the other emulators give
    a12e9d08 and b256492e. Both kernels are floating point, so Emu68's FPU
    probably rounds some results differently.
