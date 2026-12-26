#!/bin/bash
# SPDX-License-Identifier: 0BSD
#
# Rerun every measurement behind the results pages.
#
# Runs every build under volamos, then regenerates the tables and charts.
# The raw results go to --results-dir, usually results/raw, and the tables and
# charts are built from there. The prose of the pages quotes numbers too:
# review it before committing.
#
# volamos counts cycles, so several runs at once don't change the times.
#
# --libs-dir takes the libraries directory of an AmigaOS or AROS m68k
# installation, such as a Workbench partition's Libs/, and volamos runs the
# mathieee libraries there in place of its native ones, which cost zero
# emulated cycles. Without them the soft-float arithmetic of the 68000 and
# 68020 builds is free, and their float-heavy benchmarks measure about a
# quarter faster than they run. Only those libraries are used: the rest,
# such as locale.library, calls into parts of the OS that volamos lacks.
#
# --odfs and --p96cts take checkouts of ODFileSystem and p96cts, which
# tools/release-sizes.sh builds at a pinned tag for the releases page's size
# chart. Without both, that chart's table is left as it is.
#
# Environment:
#   TOOLCHAINS  where the AmigaDev release tarballs are unpacked, as
#               m68k-amigaos-gcc-16.2-rc<N>, with two builds of gcc 6.5:
#               AmigaDev's last one, /opt/amiga-6.5.0b in the Docker image
#               stefanreinauer/amiga-gcc:gcc-v6.5.0b-20261119, as
#               m68k-amigaos-gcc-6.5-final, and bebbo's as
#               m68k-amigaos-gcc-6.5-bebbo (default ~/amiga)
#   VBCC_TOOLCHAIN  the toolchain whose vbccm68k is measured, one with
#               vbcc's 2026-01-12 sources (default rc20,
#               $TOOLCHAINS/m68k-amigaos-gcc-16.2-rc20)
#   SC          a wrapper that runs SAS/C's sc under volamos
#               (default sc-volamos)
#   VOLAMOS_DIR  the directory of the volamos that runs everything
#               (default ~/amiga/volamos/0.28.0, an official release)
#   JOBS        how many builds and runs at once (default 8)

set -Eeuo pipefail
trap 'echo "$0: line $LINENO: $BASH_COMMAND failed" >&2' ERR

usage() {
    echo "Usage: $0 --results-dir <dir> [--libs-dir <dir>] [--odfs <checkout> --p96cts <checkout>]" >&2
    exit 1
}

libs_dir=
results=
odfs=
p96cts=
while [ $# -gt 0 ]; do
    case $1 in
    --libs-dir)
        [ $# -ge 2 ] || usage
        libs_dir=$(realpath "$2")
        shift 2
        ;;
    --odfs)
        [ $# -ge 2 ] || usage
        odfs=$(realpath "$2")
        shift 2
        ;;
    --p96cts)
        [ $# -ge 2 ] || usage
        p96cts=$(realpath "$2")
        shift 2
        ;;
    --results-dir)
        [ $# -ge 2 ] || usage
        results=$2
        shift 2
        ;;
    *) usage ;;
    esac
done

if [ -z "$results" ]; then
    usage
fi

results=$(realpath -m "$results")
cd "$(dirname "$0")/.."

work=tmp/regen
mkdir -p "$work"
exec > >(tee "$work/regen-results.log") 2>&1

# Amiga file names are case-insensitive, and volamos wants the libraries'
# own names. A library the installation keeps in ROM stays native.
libs=()
if [ -n "$libs_dir" ]; then
    rm -rf "$work/libs"
    mkdir -p "$work/libs"
    for lib in mathieee{sing,doub}{bas,trans}.library; do
        f=$(find "$libs_dir" -maxdepth 1 -iname "$lib" | head -1)
        if [ -n "$f" ]; then
            cp "$f" "$work/libs/$lib"
        else
            echo "warning: no $lib in $libs_dir, its calls stay free" >&2
        fi
    done
    libs=(--libs-dir "$PWD/$work/libs")
fi

TOOLCHAINS=${TOOLCHAINS:-$HOME/amiga}
SC=${SC:-sc-volamos}
tc=$TOOLCHAINS/m68k-amigaos-gcc
rc18=$tc-16.2-rc18
rc20=$tc-16.2-rc20
rc29=$tc-16.2-rc29
vbcc_tc=${VBCC_TOOLCHAIN:-$rc20}
export PATH=${VOLAMOS_DIR:-$HOME/amiga/volamos/0.28.0}:$PATH
tools/volamos-version.sh

# Start a command in the background, once fewer than JOBS are running.
pids=()
start() {
    while [ "$(jobs -rp | wc -l)" -ge "${JOBS:-8}" ]; do
        sleep 0.2
    done
    "$@" &
    pids+=($!)
}

# Wait for the commands started, and fail if one of them did.
finish() {
    local pid
    for pid in "${pids[@]}"; do
        wait "$pid"
    done
    pids=()
}

run() { tools/bench-run.sh --results-dir "$results" "$@"; }

# A run in which known benchmarks fail, and with them the run
run_failing() { run "$@" || true; }

# --fpsp: emulates the FPU instructions that the 68040 and 68060 lack, which
# 68040.library and 68060.library do on a booted machine. volamos does it in
# no emulated time, so only the runs that stop without it have it, v040_fpsp:
# - gcc 6.5 and 16.2 up to rc17 emit fmovecr
# - soft float: mathieeedoubbas.library uses fintrz
#
# --cache --mem-wait: the caches, and what it takes to read a cache line and
# to write, which Copperline's accelprobe measured on an A4000:
# - 68030: motherboard RAM, less the 6 clocks of the measuring loop
# - 68040: motherboard RAM with an A3640
# - 68060: the RAM of a BFG9060, in clocks, as it runs at the CPU's clock.
#   Motherboard RAM takes the same time at any CPU clock.
v030=(--clock-mhz 25 --cpu 68030 --fpu --cache --mem-wait "480ns,240ns" "${libs[@]}")
v040=(--clock-mhz 25 --cpu 68040 --fpu --cache --mem-wait a3640 "${libs[@]}")
v040_fpsp=("${v040[@]}" --fpsp)
v060=(--clock-mhz 50 --cpu 68060 --fpu --cache --mem-wait "13.1,9.1" "${libs[@]}")

# The 68000 has no 32-bit multiply or divide, nor an FPU. It has no cache, and
# fast RAM has no wait states.
v000=(--clock-mhz 7.09 --cpu 68000 "${libs[@]}")

# A 16.2 release on the 68040 and on the 68000
run_release() {
    local rc=$1 args=("${v040[@]}")
    if [ "$rc" -le 17 ]; then
        args=("${v040_fpsp[@]}")
    fi
    start tools/bench-run.sh --results-dir "$results/releases" "$tc-16.2-rc$rc" \
        "gcc-16.2-rc$rc-O2-040" "-m68040 -m68881" -O2 "${args[@]}"
    start tools/bench-run.sh --results-dir "$results/releases" "$tc-16.2-rc$rc" \
        "gcc-16.2-rc$rc-000-O2-000" -m68000 -O2 "${v000[@]}"
}

# gcc 6.5, for the compilers page. Unlike 16.2, it uses a frame pointer by
# default. On the 68040, its printf prints some numbers wrong. On the 68000,
# the AmigaDev build miscompiles x25519.
start run_failing "$tc-6.5-final" gcc-6.5.0b-O2-040 "-m68040 -m68881" \
    "-O2 -fomit-frame-pointer" "${v040_fpsp[@]}"
start run_failing "$tc-6.5-bebbo" gcc-6.5.0b-bebbo-O2-040 "-m68040 -m68881" \
    "-O2 -fomit-frame-pointer" "${v040_fpsp[@]}"
start run_failing "$tc-6.5-final" gcc-6.5.0b-O2-000 -m68000 \
    "-O2 -fomit-frame-pointer" "${v000[@]}"
start run "$tc-6.5-bebbo" gcc-6.5.0b-bebbo-O2-000 -m68000 \
    "-O2 -fomit-frame-pointer" "${v000[@]}"

# Every 16.2 release, for the releases page
for rc in 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29; do
    run_release "$rc"
done

# rc29's release binaries on the 68040.
start run "$rc29" gcc-16.2-rc29-000-040 -m68000 -O2 "${v040_fpsp[@]}"
start run "$rc29" gcc-16.2-rc29-020-040 -m68020 -O2 "${v040_fpsp[@]}"
start run "$rc29" gcc-16.2-rc29-020fp-040 "-m68020-60 -m68881" -O2 "${v040[@]}"

# Optimization levels, on a 68030 with its instruction cache.
for opt in O2 Os O3; do
    start run "$rc29" "gcc-16.2-rc29-030-$opt-030-cache" "-m68030 -m68881" \
        "-$opt" "${v030[@]}"
done
start run "$rc29" gcc-16.2-rc29-030-O2-lto-030-cache "-m68030 -m68881" \
    "-O2 -flto" "${v030[@]}"

# The 68060.
start run "$rc29" gcc-16.2-rc29-020fp-060-cache "-m68020-60 -m68881" -O2 \
    "${v060[@]}"
start run "$rc29" gcc-16.2-rc29-060fp-060-cache "-m68060 -m68881" -O2 \
    "${v060[@]}"

# Register arguments, two repetitions.
for v in base: regparm2:-mregparm=2 regparm4:-mregparm=4 \
    sasregparm:-msasregparm; do
    start run --repeat 2 "$rc29" "gcc-16.2-rc29-${v%%:*}-040" \
        "-m68040 -m68881" "-O2 ${v#*:}" "${v040[@]}"
done
finish

# rc29's 68040 run is on the other pages too.
cp "$results/releases/gcc-16.2-rc29-O2-040.txt" "$results/"
cp "$results/releases/sizes/gcc-16.2-rc29-O2-040" "$results/sizes/"

# The releases' code sizes, from the builds above and two other programs.
if [ -n "$odfs" ] && [ -n "$p96cts" ]; then
    start tools/release-sizes.sh --results-dir "$results/releases" --odfs "$odfs" \
        --p96cts "$p96cts"
fi

# vbcc: the compiler from VBCC_TOOLCHAIN, with rc18's vc, config, headers
# and libraries. rc18's config names the paths the tarball was built at, so
# a copy points them at the installs.
#
# - -c11: rc18's NDK timer.h gives struct timeval anonymous unions, which
#   this vbcc takes only in C11 mode. Drop it once a release has the NDK
#   patch that leaves them out for vbcc.
sed -e "s|/home/runner/m68k-amigaos-gcc-16.2|$rc18|g" \
    -e "s|=vbccm68k -quiet|=$vbcc_tc/bin/vbccm68k -c11 -quiet|" \
    -e "s|=vbccm68k %s|=$vbcc_tc/bin/vbccm68k -c11 %s|" \
    -e "s|=vasmm68k_mot|=$rc18/bin/vasmm68k_mot|" \
    -e "s|=vlink|=$rc18/bin/vlink|" \
    "$rc18/bin/aos68k" >"$work/aos68k"

rm -rf "$work"/build-vbcc-0[04]0 "$work"/benchwork-vbcc-0[04]0
make -s -j"$(nproc)" CC="$rc18/bin/vc +$PWD/$work/aos68k" \
    BUILD="$work/build-vbcc" TARGET="$work/benchwork-vbcc" release-040 release-000 \
    >"$work/build-vbcc.log" 2>&1

# volamos 0.13 lets vbcc's startup code clip the last word of the command
# line (sidick/volamos#205), so the benchmarks are named, and a clipped name
# still matches. vbcc's run always has failed benchmarks, so benchwork's exit
# status is no news here; the check below looks at what failed.
run_vbcc() {
    local cpu=$1 vbcc=$work/benchwork-vbcc-$1 out=$results/vbcc-20260112-O3-$1.txt names
    shift
    names=$(volamos "$@" --stack 65536 -- "$vbcc" LIST - | cut -d' ' -f1)
    # shellcheck disable=SC2086 # one word per benchmark
    volamos "$@" --stack 65536 -- "$vbcc" REPEAT 1 $names >"$out" 2>&1 || true
    tools/volamos-version.sh >>"$out"
    echo "vbcc-$cpu: $(grep GEOMEAN "$out")"
}
start run_vbcc 040 "${v040[@]}"
start run_vbcc 000 "${v000[@]}"

# SAS/C, compiled under volamos: slow, and two jobs at most.
rm -rf "$work"/build-sasc-0[04]0 "$work"/benchwork-sasc-0[04]0
make -s -j2 CC="$SC" BUILD="$work/build-sasc" TARGET="$work/benchwork-sasc" \
    release-040 release-000 >"$work/build-sasc.log" 2>&1

# Its C library reads and prints some numbers wrong, so the strtod and printf
# benchmarks fail, and with them the run.
run_sasc() {
    local cpu=$1 out=$results/sasc-6.58-$1-$1.txt
    shift
    volamos "$@" --stack 65536 -- "$work/benchwork-sasc-$cpu" REPEAT 1 >"$out" 2>&1 || true
    tools/volamos-version.sh >>"$out"
    echo "sasc-$cpu: $(grep GEOMEAN "$out")"
}
start run_sasc 040 "${v040[@]}"
# wipeout-tris takes 337 s, and volamos 0.25 loses 2^31 cycles, 303 s at this
# clock, when that many pass without a library call. With --profile, it
# counts them one instruction at a time.
start run_sasc 000 "${v000[@]}" --profile "$work/sasc-000.callgrind"

# The same compilers optimizing for size, for the code size table of the
# compilers page: built, not run. These vbcc and SAS/C options give the
# smallest code of the ones tried. -O3 crashes vbcc on wipeout's kernel.c,
# which the Makefile therefore builds with options of its own.
build_os() {
    local name=$1
    shift
    rm -rf "$work/build-$name"* "$work/benchwork-$name"*
    make -s BUILD="$work/build-$name" TARGET="$work/benchwork-$name" "$@" \
        >"$work/build-$name.log" 2>&1
}
for v in 6.5-final 6.5-bebbo; do
    build_os "gcc-$v-Os" -j"$(nproc)" CC="$tc-$v/bin/m68k-amigaos-gcc" \
        CPUFLAGS="-m68040 -m68881" OPT="-Os -fomit-frame-pointer"
done
build_os gcc-16.2-rc29-Os -j"$(nproc)" CC="$rc29/bin/m68k-amigaos-gcc" \
    CPUFLAGS="-m68040 -m68881" OPT=-Os
build_os vbcc-Os -j"$(nproc)" CC="$rc18/bin/vc +$PWD/$work/aos68k" OPT="-O1 -size" \
    WIPEOUT_KERNEL_OPT="-O1 -size" release-040
build_os sasc-Os -j2 CC="$SC" OPT="OPTIMIZE OPTIMIZERSIZE OPTIMIZERINLINELOCAL \
OPTIMIZERCOMPLEXITY=8 OPTIMIZERDEPTH=8 OPTIMIZERRECURDEPTH=8" release-040
finish
tools/common-sizes.py --results-dir "$results" --size "$rc29/bin/m68k-amigaos-size" \
    "gcc-6.5.0b-Os-040=$work/build-gcc-6.5-final-Os" \
    "gcc-6.5.0b-bebbo-Os-040=$work/build-gcc-6.5-bebbo-Os" \
    "gcc-16.2-rc29-Os-040=$work/build-gcc-16.2-rc29-Os" \
    "vbcc-20260112-Os-040=$work/build-vbcc-Os-040" \
    "sasc-6.58-Os-040=$work/build-sasc-Os-040"

# The code sizes of the builds that ran.
tools/common-sizes.py --results-dir "$results" --size "$rc29/bin/m68k-amigaos-size" \
    "gcc-6.5.0b-O2-040=$work/build-gcc-6.5.0b-O2-040" \
    "gcc-6.5.0b-bebbo-O2-040=$work/build-gcc-6.5.0b-bebbo-O2-040" \
    "gcc-16.2-rc29-O2-040=$work/build-gcc-16.2-rc29-O2-040" \
    "vbcc-20260112-O3-040=$work/build-vbcc-040" \
    "sasc-6.58-040-040=$work/build-sasc-040"

# Any failure but the known ones of vbcc and of gcc 6.5 on the 68000 would
# make the tables lie.
if grep -lE 'fail|changed|unknown benchmark' "$results"/*.txt "$results"/releases/*-rc*.txt |
    grep -vE 'vbcc|gcc-6\.5\.0b-O2-000'
then
    echo "unexpected failures above"
    exit 1
fi

tools/results-tables.sh --results-dir "$results"
tools/results-charts.sh --results-dir "$results"

rm -rf "$work"/build-* "$work"/benchwork-*
git status --short results/
