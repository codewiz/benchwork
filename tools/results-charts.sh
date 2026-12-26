#!/bin/bash
# SPDX-License-Identifier: 0BSD
#
# Regenerate the charts in the results pages and README.md.
#
# Redraws results/*.svg from the raw results in --results-dir, usually
# results/raw.

set -Eeuo pipefail
trap 'echo "$0: line $LINENO: $BASH_COMMAND failed" >&2' ERR

if [ $# -ne 2 ] || [ "$1" != --results-dir ]; then
    echo "Usage: $0 --results-dir <dir>" >&2
    exit 1
fi

R=$(realpath -m "$2")
cd "$(dirname "$0")/.."

G=$R/gcc-16.2
size() { cut -d' ' -f2 "$R/sizes/gcc-16.2-$1"; }

# The compilers, with the geomeans of results-tables.sh: the name of the CPU's
# build, the benchmarks to leave out of the geomean and the run of each
# compiler.
compilers_skip=strtod,printf,nfs3-project,nfs3-clip,sha512,aesgcm,chacha20poly1305,x25519
compilers_chart() {
    tools/results-chart.py --geomean-skip="$2" -o "results/compilers-$1.svg" \
        -t "m68k compilers on benchwork-$1, speed relative to AmigaDev's gcc 6.5.0b" \
        "6.5 AmigaDev=$3" "6.5 bebbo=$4" "16.2-rc29=$5" "vbcc=$6" "SAS/C 6.58=$7"
}
compilers_chart 040 "$compilers_skip" \
    "$R/gcc-6.5.0b-O2-040.txt" "$R/gcc-6.5.0b-bebbo-O2-040.txt" \
    "$G-rc29-O2-040.txt" "$R/vbcc-20260112-O3-040.txt" "$R/sasc-6.58-040-040.txt"
compilers_chart 000 "$compilers_skip,math-trans" \
    "$R/gcc-6.5.0b-O2-000.txt" "$R/gcc-6.5.0b-bebbo-O2-000.txt" \
    "$R/releases/gcc-16.2-rc29-000-O2-000.txt" "$R/vbcc-20260112-O3-000.txt" \
    "$R/sasc-6.58-000-000.txt"
# Their code sizes when optimizing for size, the totals of the table.
common_size() { awk 'NR == 1 { print $2 }' "$R/sizes/common-$1"; }
tools/results-chart.py --sizes -o results/compilers-size-040.svg \
    -t "Code size with each compiler optimizing for size, relative to AmigaDev's gcc 6.5.0b" \
    "6.5 AmigaDev=$(common_size gcc-6.5.0b-Os-040)" \
    "6.5 bebbo=$(common_size gcc-6.5.0b-bebbo-Os-040)" \
    "16.2-rc29=$(common_size gcc-16.2-rc29-Os-040)" \
    "vbcc=$(common_size vbcc-20260112-Os-040)" \
    "SAS/C 6.58=$(common_size sasc-6.58-Os-040)"

# The releases, the application workloads apart from the memory and libc
# groups: each chart has the releases in which one of its benchmarks moves by
# more than 2%, and the latest.
L=$R/releases/gcc-16.2
tools/results-chart.py --lines --skip-groups=memory,libc -o results/gcc-releases-040.svg \
    -t "GCC 16.2 releases on benchwork-040, time in ms" \
    "rc5=$L-rc5-O2-040.txt" "rc11=$L-rc11-O2-040.txt" "rc12=$L-rc12-O2-040.txt" \
    "rc14=$L-rc14-O2-040.txt" "rc15=$L-rc15-O2-040.txt" "rc17=$L-rc17-O2-040.txt" \
    "rc18=$L-rc18-O2-040.txt" "rc20=$L-rc20-O2-040.txt" "rc22=$L-rc22-O2-040.txt" \
    "rc23=$L-rc23-O2-040.txt" "rc24=$L-rc24-O2-040.txt" "rc25=$L-rc25-O2-040.txt" \
    "rc26=$L-rc26-O2-040.txt" "rc27=$L-rc27-O2-040.txt" "rc28=$L-rc28-O2-040.txt" \
    "rc29=$L-rc29-O2-040.txt"
tools/results-chart.py --lines --groups=memory,libc -o results/gcc-releases-memory-040.svg \
    -t "GCC 16.2 releases on benchwork-040, memory and C library benchmarks, time in ms" \
    "rc5=$L-rc5-O2-040.txt" "rc11=$L-rc11-O2-040.txt" "rc12=$L-rc12-O2-040.txt" \
    "rc14=$L-rc14-O2-040.txt" "rc17=$L-rc17-O2-040.txt" \
    "rc18=$L-rc18-O2-040.txt" "rc20=$L-rc20-O2-040.txt" \
    "rc22=$L-rc22-O2-040.txt" "rc24=$L-rc24-O2-040.txt" "rc25=$L-rc25-O2-040.txt" \
    "rc26=$L-rc26-O2-040.txt" "rc27=$L-rc27-O2-040.txt" "rc28=$L-rc28-O2-040.txt" \
    "rc29=$L-rc29-O2-040.txt"
# The same on the 68000.
r000() { for r in "$@"; do echo "$r=$L-$r-000-O2-000.txt"; done; }
# shellcheck disable=SC2046 # one word per release
tools/results-chart.py --lines --skip-groups=memory,libc -o results/gcc-releases-000.svg \
    -t "GCC 16.2 releases on benchwork-000 on a 68000, time in ms" \
    $(r000 rc5 rc11 rc12 rc14 rc17 rc18 rc20 rc21 rc22 rc24 rc25 rc26 rc27 rc28 rc29)
# shellcheck disable=SC2046
tools/results-chart.py --lines --groups=memory,libc -o results/gcc-releases-memory-000.svg \
    -t "GCC 16.2 releases on benchwork-000 on a 68000, memory and C library benchmarks, time in ms" \
    $(r000 rc5 rc11 rc14 rc18 rc20 rc21 rc22 rc24 rc26 rc27 rc28 rc29)
tools/results-chart.py --size-lines "$R/releases/release-sizes.txt" \
    -o results/gcc-releases-size-040.svg \
    -t "Code size in the GCC 16.2 releases, in bytes"
tools/results-chart.py --size-lines "$R/releases/release-sizes-000.txt" \
    -o results/gcc-releases-size-000.svg \
    -t "Code size in the GCC 16.2 releases, built for the 68000, in bytes"

tools/results-chart.py --hide-base -o results/opt-levels-030.svg \
    -t "GCC 16.2-rc29 optimization levels on a 68030 with cache, speed relative to -O2" \
    -- "-O2=$G-rc29-030-O2-030-cache.txt" "-Os=$G-rc29-030-Os-030-cache.txt" \
    "-O3=$G-rc29-030-O3-030-cache.txt" \
    "-O2 -flto=$G-rc29-030-O2-lto-030-cache.txt"

tools/results-chart.py --sizes -o results/opt-levels-size-030.svg \
    -t "Code size of each optimization level relative to -O2" \
    -- "-O2=$(size rc29-030-O2-030-cache)" "-Os=$(size rc29-030-Os-030-cache)" \
    "-O3=$(size rc29-030-O3-030-cache)" \
    "-O2 -flto=$(size rc29-030-O2-lto-030-cache)"

tools/results-chart.py --hide-base -o results/regparm-040.svg \
    -t "GCC 16.2-rc29 register arguments on a 68040, speed relative to stack arguments" \
    -- "stack args=$G-rc29-base-040.txt" "-mregparm=2=$G-rc29-regparm2-040.txt" \
    "-mregparm=4=$G-rc29-regparm4-040.txt" \
    "-msasregparm=$G-rc29-sasregparm-040.txt"

C=$R/runtimes
tools/results-chart.py --hide-base -o results/runtimes-040.svg \
    -t "C runtimes on a 68040 under AmigaOS 3.2.3, speed relative to newlib" \
    "newlib=$C/newlib.txt" "libnix=$C/nix20.txt" "clib2=$C/clib2.txt"

# The emulators, against the cycle-counted 68040: up to three orders of
# magnitude apart, hence the log axis. The geomeans use the benchmarks every
# column ran correctly, as in results-tables.sh.
E=$R/emulators
M=$R/emu68
emu_skip=math-trans,nfs3-project,nfs3-clip
tools/results-chart.py --log --hide-base --geomean-skip=$emu_skip \
    -o results/emulators-040.svg \
    -t "m68k emulators on benchwork-040, speed relative to a 25 MHz 68040" \
    "25 MHz 68040=$E/68040-25mhz.txt" "Copperline=$E/copperline-jit.txt" \
    "vamos=$E/vamos.txt" "volamos=$E/volamos-jit.txt" \
    "Amiberry=$E/amiberry-jit.txt" "Emu68=$M/cm5-2400-ci.txt:$M/68040-ci.txt"

# Emu68 on PiStorms, each run against its own binary on the 68040, with the
# geomeans of results-tables.sh.
emu68_skip=json-parse,json-print,sort-long,strtod,printf,qsort,math-trans,nfs3-project,nfs3-clip
tools/results-chart.py --log --geomean-skip=$emu68_skip -o results/emu68-040.svg \
    -t "Emu68 on benchwork-040, speed relative to a 25 MHz 68040" \
    "Pi 4, 1800 MHz=$M/pi4-1800-v2.0.txt:$M/68040-v2.0.txt" \
    "Pi 4, 2100 MHz=$M/pi4-2100-v2.0.txt:$M/68040-v2.0.txt" \
    "CM5=$M/cm5-2400-v2.1.txt:$M/68040-v2.1.txt" \
    "CM5, rc28=$M/cm5-2400-ci.txt:$M/68040-ci.txt"
