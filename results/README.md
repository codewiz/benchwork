## Results

- [m68k compilers](compilers.md): two builds of gcc 6.5, gcc 16.2, vbcc
  and SAS/C on the same benchmarks.
- [GCC 16.2 releases](gcc-releases.md): every AmigaDev release
  since rc5.
- [GCC optimization levels](opt-levels.md): `-O2`, `-Os`, `-O3` and
  LTO on a 68030 with its instruction cache.
- [GCC code generation per CPU](cpus.md): the release binaries for
  the 68000, 68020, 68020 to 68060 with FPU and 68040, and `-m68060`
  against `-m68020-60` on a 68060.
- [GCC register arguments](regparm.md): `-mregparm` and
  `-msasregparm` against stack arguments.
- [C runtimes](runtimes.md): newlib, libnix and clib2 on AmigaOS
  3.2.3, measured on Amiberry.
- [m68k emulators](emulators.md): vamos, volamos, Amiberry and
  Copperline on the same host, and Emu68 on a PiStorm, against a 68040.
- [Emu68 on PiStorm](emu68.md): every Emu68 run sent in, each against
  its own binary on a 68040.

## Methodology

### Timing

Every number is the fastest repetition of a benchmark, in milliseconds,
under [volamos](https://github.com/sidick/volamos) 0.28.0 with `--clock-mhz`:
the emulated time is derived from the CPU's cycle count, so all repetitions
of a run time the same and host load changes nothing. Each page shows how
its builds were made and run, above its chart or table, for example:

```shell
make CC=<toolchain>/bin/m68k-amigaos-gcc CPUFLAGS="-m68040 -m68881" OPT=-O2
volamos --clock-mhz 25 --cpu 68040 --fpu --cache --mem-wait a3640 --libs-dir <Libs> --stack 65536 -- benchwork REPEAT 1
```

`<toolchain>` is the compiler's installation, and `<Libs>` a directory with
the 68k code of the four mathieee libraries, so that the soft-float builds
pay for their floating point (see [Raw data](#raw-data)).

Each CPU has its own clock and memory settings, and a compiler option that
matches it:

| CPU | volamos options | compiler options |
|---|---|---|
| 68000 | `--clock-mhz 7.09 --cpu 68000` | `-m68000` |
| 68030 | `--clock-mhz 25 --cpu 68030 --fpu --cache --mem-wait 480ns,240ns` | `-m68030 -m68881` |
| 68040 | `--clock-mhz 25 --cpu 68040 --fpu --cache --mem-wait a3640` | `-m68040 -m68881` |
| 68060 | `--clock-mhz 50 --cpu 68060 --fpu --cache --mem-wait 13.1,9.1` | `-m68060 -m68881` |

Code that uses FPU instructions that the 68040 and 68060 don't have also needs
`--fpsp`: gcc 6.5, gcc 16.2 up to rc17, and soft float on the 68040, whose
mathieee libraries use them. volamos emulates these instructions in no time.

Each volamos version can have other timings for the 68030, 68040 and 68060, so
results of different versions can't be compared. The emulators and Emu68 pages
were measured with versions between 0.25.0 and 0.26.0, in which the 68040's
geomean is about 22% lower. C runtimes were measured on Amiberry.

The compiler options are those of the release binaries, except for the 68030,
which has no release binary of its own. The pages that run other builds on a
CPU say so.

`--cache --mem-wait` model the instruction and data caches of the 68030,
68040 and 68060, and the cost of a cache line fill and of a write to memory,
which Copperline's accelprobe measured on an A4000. The 68030 and 68040 use
its motherboard RAM, which takes the same time at any CPU clock: `a3640` is
1304 ns and 368 ns. The 68060 uses the RAM of a BFG9060, which runs at the
CPU's clock, so its cost is in clocks. The 68000 has no cache, and
fast RAM has no wait states. volamos runs the other native library calls in
zero cycles, so absolute times are a little lower than on hardware; the
comparisons between builds are what these pages are for.

On the 68040 and 68060, a change that moves code or data by a few bytes can
change which cache lines compete, and with it the time of a benchmark by a
few percent, while the geomean barely moves.

### What is timed

Only each benchmark's work: checking its output and computing the check
value happen after every repetition, outside the timing.

The check value must be the same for every compiler and setting. The two NFS3
benchmarks have a second valid one, for soft-float builds that call
`mathieeesingbas.library`, which rounds some floats wrongly.

### Reading the tables

Percentages are against the first column. The fastest result in a row is
in bold, every one of them when several tie at whole milliseconds.
GEOMEAN is the geometric mean of a column, which weighs a 10% change in a
short benchmark the same as in a long one. CODE SIZE is the text size
`m68k-amigaos-size` reports for the whole binary, in bytes; the
[compilers' tables](compilers-raw.md) count only the files that every
compiler builds.

### Compilers

The gcc 16.2 releases are AmigaDev's x86_64 Linux tarballs,
with their default newlib runtime; each page names the exact version.

### Raw data

`tools/regen-results.sh --results-dir results/raw --libs-dir <Libs>` reruns
every benchmark and regenerates the tables and charts, with the mathieee
libraries from an AmigaOS or AROS `Libs/` directory. It writes the output of
each run to `results/raw`, named
`<compiler>-<version>-<build>-<emulated CPU>[-cache].txt`.
