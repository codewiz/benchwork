# Comparing m68k emulators

This page is part of the [Benchwork results](README.md). Unlike the
others, it measures the emulators rather than the code they run.

benchwork-040, built with m68k-amigaos-gcc 16.2-rc28[^gcc], runs on the
JIT or the fastest interpreter of each emulator. All of them but Emu68 run
on one host, an AMD Ryzen AI 9 HX 370 under Linux held at its nominal
2 GHz; Emu68 ran an older binary on the Raspberry Pi of a PiStorm[^emu68].
The first column is the same binary on the cycle-counted 25 MHz 68040 of
the other pages, with the caches and memory of an A3640, and each cell
gives the time and how many times faster than that 68040 the emulator ran.

The geomeans use the 20 benchmarks that every column ran correctly.
Emu68's older binary lacks the JSON benchmarks, sort-long and the C library
group, and its results for nfs3-project, nfs3-clip and memmove-small
differ. vamos's FPU emulation gets nfs3-clip and math-trans wrong.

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
| dhrystone | 378 | 225 (1.7x) | 137 (2.8x) | 98.4 (3.8x) | 4.47 (84.6x) | 11.9 (31.8x) |
| scene-2d | 1043 | 394 (2.6x) | 229 (4.6x) | 169 (6.2x) | 18.0 (57.9x) | 10.9 (95.7x) |
| quantize-floyd | 901 | 235 (3.8x) | 245 (3.7x) | 97.7 (9.2x) | 6.81 (132.2x) | 14.3 (62.8x) |
| lha-pack | 1876 | 515 (3.6x) | 329 (5.7x) | 176 (10.7x) | 14.7 (127.6x) | 33.8 (55.4x) |
| lha-unpack | 364 | 177 (2.1x) | 103 (3.5x) | 59.2 (6.1x) | 5.59 (65.0x) | 8.59 (42.3x) |
| zlib-deflate | 2142 | 423 (5.1x) | 267 (8.0x) | 121 (17.7x) | 13.3 (161.0x) | 21.4 (100.1x) |
| zlib-inflate | 313 | 94.5 (3.3x) | 80.9 (3.9x) | 37.4 (8.4x) | 3.44 (91.1x) | 7.06 (44.3x) |
| png-encode | 1681 | 311 (5.4x) | 442 (3.8x) | 142 (11.8x) | 16.7 (100.7x) | 40.2 (41.9x) |
| png-decode | 1367 | 319 (4.3x) | 336 (4.1x) | 105 (13.0x) | 16.7 (81.9x) | 27.3 (50.1x) |
| ftgrays | 868 | 358 (2.4x) | 234 (3.7x) | 137 (6.3x) | 10.8 (80.5x) | 20.0 (43.4x) |
| memcpy-small | 2559 | 662 (3.9x) | 475 (5.4x) | 332 (7.7x) | 7.42 (344.8x) | 19.0 (134.8x) |
| memcpy-large | 4654 | 123 (37.8x) | 165 (28.3x) | 58.2 (80.0x) | 3.48 (1335.9x) | 5.35 (870.1x) |
| memcpy-var-small | 2103 | 308 (6.8x) | 190 (11.1x) | 85.8 (24.5x) | 12.4 (170.0x) | 26.9 (78.2x) |
| memcpy-var-large | 6326 | 420 (15.1x) | 240 (26.4x) | 73.3 (86.4x) | 16.0 (394.9x) | 11.4 (554.3x) |
| memmove-small[^emu68memmove] | 406 | 188 (2.2x) | 157 (2.6x) | 81.9 (5.0x) | 9.20 (44.1x) | 19.8 (20.5x) |
| memmove-large | 1855 | 135 (13.7x) | 259 (7.2x) | 61.0 (30.4x) | 7.64 (242.9x) | 12.8 (144.4x) |
| sort-long | 1006 | 341 (2.9x) | 328 (3.1x) | 109 (9.2x) | 13.6 (74.1x) |  |
| json-parse | 574 | 225 (2.6x) | 140 (4.1x) | 114 (5.0x) | 6.36 (90.3x) |  |
| json-print | 647 | 133 (4.9x) | 104 (6.2x) | 91.9 (7.0x) | 3.82 (169.5x) |  |
| wipeout-tris | 1891 | 640 (3.0x) | 473 (4.0x) | 442 (4.3x) | 13.5 (139.8x) | 21.8 (86.6x) |
| strtod | 365 | 118 (3.1x) | 82.4 (4.4x) | 51.8 (7.0x) | 4.86 (75.1x) |  |
| printf | 662 | 209 (3.2x) | 144 (4.6x) | 99.9 (6.6x) | 6.53 (101.4x) |  |
| qsort | 435 | 151 (2.9x) | 127 (3.4x) | 54.7 (7.9x) | 5.76 (75.5x) |  |
| math-trans | 29.7 | 3.83 (7.7x) |  | 4.83 (6.1x) | 0.153 (193.9x) |  |
| nfs3-project[^emu68fpu] | 864 | 582 (1.5x) | 430 (2.0x) | 485 (1.8x) | 16.4 (52.6x) | 43.8 (19.7x) |
| nfs3-clip[^emu68fpu] | 953 | 587 (1.6x) | 431 (2.2x) | 412 (2.3x) | 16.8 (56.6x) | 27.7 (34.4x) |
| sha512 | 4730 | 698 (6.8x) | 440 (10.8x) | 340 (13.9x) | 21.8 (216.8x) | 21.3 (221.6x) |
| aesgcm | 1069 | 501 (2.1x) | 309 (3.5x) | 148 (7.2x) | 23.9 (44.7x) | 9.81 (109.0x) |
| chacha20poly1305 | 418 | 237 (1.8x) | 158 (2.6x) | 108 (3.9x) | 3.84 (108.7x) | 4.38 (95.4x) |
| x25519 | 1235 | 319 (3.9x) | 182 (6.8x) | 147 (8.4x) | 3.59 (344.1x) | 7.13 (173.2x) |
| **GEOMEAN** | **1360** | **309 (4.4x)** | **238 (5.7x)** | **120 (11.3x)** | **9.30 (146.2x)** | **14.1 (96.2x)** |

vamos and volamos are not Amiga emulators: they run one program on an
emulated CPU and implement the OS libraries in host code. That code runs
natively, which favors them in memcpy-var-small and memcpy-var-large, whose
copies go through exec's CopyMem(). Copperline and Amiberry boot AmigaOS
3.x on an emulated A4000 and emulate its chipset in real time alongside the
CPU. Emu68 replaces only the Amiga's CPU, and boots AmigaOS on its real
chipset.

Copperline and volamos share their CPU emulation, m68k-rs, yet volamos is
2.6 times as fast: Copperline runs the CPU alongside the chipset, at the
clock its governor sets, and volamos lets it run free.

Amiberry's JIT is 26 times as fast as vamos. Amiberry #2708 gave the JIT a
fast path for FPU instructions on x86-64 hosts, so wipeout-tris and the two
nfs3 benchmarks now gain as much over the 68040 as the integer ones.

## How the emulators were run

All times are host time. vamos and volamos derive the guest's E clock from
the host clock. Amiberry and Copperline keep the chipset, and with it the
E clock, in real time, and give the CPU the rest of the host's time, which
they only do in their fastest modes. Amiberry's JIT runs in bursts during
which the E clock stands still, so a short loop can finish before it moves.
Every emulator therefore runs `benchwork-040 REPEAT 3 MINTIME 1000`, which
raises each benchmark's loop count until one repetition lasts at least a
second, and then times three repetitions.

Amiberry and Copperline boot from a volume of their own rather than from
Workbench. Its startup sequence runs TinySetPatch[^tinysetpatch], which
loads MMULib's 68040.library[^mmulib]: the library turns the CPU caches on
and emulates the instructions the 68040 lacks, as SetPatch does on any
booted machine. The sequence then runs benchwork-040 and leaves the output
in a host directory. Nothing is printed until the end, so no screen opens
and the chipset fetches no bitplanes while the benchmarks run.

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
  set the CPU clock between 25 and 67 MHz, 35 MHz in the median. In 22% of
  its samples the host fell behind real time, by 44% on average, so the
  guest measured times about 5% shorter than the host time they took.

[^gcc]: `m68k-amigaos-gcc (AmigaDev 16.2-rc28) 16.2.1b 20261010182711`,
    with its default newlib runtime.
[^vamos]: vamos from cnvogelg/amitools a2fd4d36, with machine68k 0.5.2.
[^volamos]: volamos dc2106c, after 0.25.0, with m68k-rs 0.18.4.
[^amiberry]: Amiberry 4bbb7bff7, after v8.5.0.
[^copperline]: Copperline 65863419, after v1.3.0.
[^tinysetpatch]: TinySetPatch from reinauer/xSysInfo, a minimal
    SetPatch under the BSD 2-clause licence.
[^mmulib]: MMULib 47.11.2 by Thomas Richter, from Aminet.
[^emu68]: Emu68 1.1.beta.2 on a classic PiStorm (PocketStorm) with a
    Raspberry Pi 4 8 GB at 1800 MHz, measured by mschulz. Unlike the other
    columns, it ran a different binary on a different host: the
    benchwork-040 of the Benchwork 2.0 release, built with 16.2-rc19, which
    has no JSON benchmarks, sort-long or C library group. At 2100 MHz its geomean is 12.2 ms (112x).
[^emu68fpu]: Emu68's check values for nfs3-project and nfs3-clip are
    8599502a and 50ad9de3, where the 68040 and the other emulators give
    a12e9d08 and b256492e. Both kernels are floating point, so Emu68's FPU
    probably rounds some results differently.
[^emu68memmove]: Emu68's older binary runs memmove-small on differently
    aligned buffers, so its check value differs (cab20aa9, not 4ad1103c)
    and its time measures slightly different work.
