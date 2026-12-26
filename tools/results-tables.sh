#!/bin/bash
# SPDX-License-Identifier: 0BSD
#
# Regenerate every table in the results pages.
#
# Rebuilds each table in results/*.md from the raw results in --results-dir,
# usually results/raw, and replaces it in place. The prose around the tables
# quotes numbers too, and is not touched.

set -Eeuo pipefail
trap 'echo "$0: line $LINENO: $BASH_COMMAND failed" >&2' ERR

if [ $# -ne 2 ] || [ "$1" != --results-dir ]; then
    echo "Usage: $0 --results-dir <dir>" >&2
    exit 1
fi

R=$(realpath -m "$2")
cd "$(dirname "$0")/.."

G=$R/gcc-16.2
T=tmp/regen/tables
mkdir -p "$T"

sizes() { tools/results-sizes.py --results-dir "$R" "$@"; }

# The compilers. The 64-bit and C++ benchmarks are left out of the geomean,
# which SAS/C and vbcc cannot build them for, and so are strtod and printf,
# which the C libraries of SAS/C and gcc 6.5 get wrong. results-table.py
# fails when a check value differs, which vbcc's miscompiles make expected
# here: the fixup reads which ones from its stderr.
#
# Takes the name of the table, the benchmarks to leave out of the geomean and
# the run of each compiler.
compilers_skip=strtod,printf,nfs3-project,nfs3-clip,sha512,aesgcm,chacha20poly1305,x25519
compilers_table() {
    local name=$1 skip=$2
    shift 2
    { tools/results-table.py --best --geomean-skip="$skip" \
        "6.5.0b AmigaDev=$1" "6.5.0b bebbo=$2" "16.2-rc29=$3" \
        "vbcc 2026-01-12=$4" "SAS/C 6.58=$5" 2>"$T/$name.err" ||
        true; } |
        sed -E -e 's/^\| (nfs3-[a-z]+) /| \1[^cxx] /' \
            -e 's/^\| (sha512|aesgcm|chacha20poly1305|x25519) /| \1[^longlong] /' \
            -e 's/^\| (strtod|printf) /| \1[^libc] /' \
            -e 's/^\| math-trans /| math-trans[^trans] /' \
        >"$T/$name.raw"
    tools/results-compilers-fixup.py "$T/$name.raw" "$T/$name.err" "$skip" "$@" >"$T/$name.md"
}
compilers_table compilers "$compilers_skip" \
    "$R/gcc-6.5.0b-O2-040.txt" "$R/gcc-6.5.0b-bebbo-O2-040.txt" \
    "$G-rc29-O2-040.txt" "$R/vbcc-20260112-O3-040.txt" "$R/sasc-6.58-040-040.txt"
sizes common-{gcc-6.5.0b-O2-040,gcc-6.5.0b-bebbo-O2-040,gcc-16.2-rc29-O2-040,vbcc-20260112-O3-040,sasc-6.58-040-040} |
    sed 's/CODE SIZE\*\*/&[^size]/' >>"$T/compilers.md"
# SAS/C's soft-float log() is wrong, so math-trans fails too.
compilers_table compilers-000 "$compilers_skip,math-trans" \
    "$R/gcc-6.5.0b-O2-000.txt" "$R/gcc-6.5.0b-bebbo-O2-000.txt" \
    "$R/releases/gcc-16.2-rc29-000-O2-000.txt" "$R/vbcc-20260112-O3-000.txt" \
    "$R/sasc-6.58-000-000.txt"
tools/common-sizes-table.py --results-dir "$R" \
    "6.5.0b AmigaDev=gcc-6.5.0b-Os-040" "6.5.0b bebbo=gcc-6.5.0b-bebbo-Os-040" \
    "16.2-rc29=gcc-16.2-rc29-Os-040" "vbcc 2026-01-12=vbcc-20260112-Os-040" \
    "SAS/C 6.58=sasc-6.58-Os-040" >"$T/compilers-size.md"
tools/results-splice.py results/compilers-raw.md "$T/compilers.md" "$T/compilers-000.md" \
    "$T/compilers-size.md"

# The releases, run apart with the JSON benchmarks: the application
# workloads, then the memory and libc groups, each with a geomean of its own.
# The releases are the ones each chart shows, minus rc12 and rc15, which only
# move the chart's lines.
L=$R/releases/gcc-16.2
tools/results-table.py --best --skip-groups=memory,libc \
    "rc5=$L-rc5-O2-040.txt" "rc11=$L-rc11-O2-040.txt" "rc12=$L-rc12-O2-040.txt" \
    "rc14=$L-rc14-O2-040.txt" \
    "rc17=$L-rc17-O2-040.txt" "rc18=$L-rc18-O2-040.txt" \
    "rc20=$L-rc20-O2-040.txt" "rc22=$L-rc22-O2-040.txt" \
    "rc23=$L-rc23-O2-040.txt" "rc24=$L-rc24-O2-040.txt" \
    "rc25=$L-rc25-O2-040.txt" "rc26=$L-rc26-O2-040.txt" \
    "rc27=$L-rc27-O2-040.txt" "rc28=$L-rc28-O2-040.txt" \
    "rc29=$L-rc29-O2-040.txt" >"$T/releases.md"
tools/results-sizes.py --results-dir "$R/releases" \
    gcc-16.2-{rc5,rc11,rc12,rc14,rc17,rc18,rc20,rc22,rc23,rc24,rc25,rc26,rc27,rc28,rc29}-O2-040 \
    >>"$T/releases.md"
tools/results-table.py --best --groups=memory,libc \
    "rc5=$L-rc5-O2-040.txt" "rc11=$L-rc11-O2-040.txt" "rc12=$L-rc12-O2-040.txt" \
    "rc14=$L-rc14-O2-040.txt" "rc17=$L-rc17-O2-040.txt" \
    "rc18=$L-rc18-O2-040.txt" "rc20=$L-rc20-O2-040.txt" \
    "rc22=$L-rc22-O2-040.txt" "rc24=$L-rc24-O2-040.txt" \
    "rc25=$L-rc25-O2-040.txt" "rc26=$L-rc26-O2-040.txt" \
    "rc27=$L-rc27-O2-040.txt" "rc28=$L-rc28-O2-040.txt" \
    "rc29=$L-rc29-O2-040.txt" >"$T/releases-memory.md"
# The same on the 68000, with the releases its charts show.
r000() { for r in "$@"; do echo "$r=$L-$r-000-O2-000.txt"; done; }
# shellcheck disable=SC2046 # one word per release
tools/results-table.py --best --skip-groups=memory,libc \
    $(r000 rc5 rc11 rc12 rc14 rc17 rc18 rc20 rc21 rc22 rc24 rc25 rc26 rc27 rc28 rc29) \
    >"$T/releases-000.md"
tools/results-sizes.py --results-dir "$R/releases" \
    gcc-16.2-{rc5,rc11,rc12,rc14,rc17,rc18,rc20,rc21,rc22,rc24,rc25,rc26,rc27,rc28,rc29}-000-O2-000 \
    >>"$T/releases-000.md"
# shellcheck disable=SC2046
tools/results-table.py --best --groups=memory,libc \
    $(r000 rc5 rc11 rc14 rc18 rc20 rc21 rc22 rc24 rc26 rc27 rc28 rc29) \
    >"$T/releases-memory-000.md"
# Their code sizes: the releases in which a size changes, and rc6, the first
# that builds p96cts.
tools/results-sizes-table.py "$R/releases/release-sizes.txt" \
    rc5 rc6 rc11 rc12 rc14 rc17 rc22 rc23 rc24 rc25 rc26 rc27 rc28 rc29 >"$T/releases-size.md"
# The same objects built for the 68000; rc20 stands for rc19, as above.
tools/results-sizes-table.py "$R/releases/release-sizes-000.txt" \
    rc5 rc11 rc12 rc14 rc17 rc18 rc20 rc22 rc23 rc24 rc25 rc26 rc27 rc28 rc29 \
    >"$T/releases-size-000.md"
tools/results-splice.py results/gcc-releases-raw.md "$T/releases.md" \
    "$T/releases-memory.md" "$T/releases-000.md" "$T/releases-memory-000.md" \
    "$T/releases-size.md" "$T/releases-size-000.md"

# Optimization levels, on the 68030 with its cache.
tools/results-table.py --best \
    "-O2=$G-rc29-030-O2-030-cache.txt" "-Os=$G-rc29-030-Os-030-cache.txt" \
    "-O3=$G-rc29-030-O3-030-cache.txt" \
    "-O2 -flto=$G-rc29-030-O2-lto-030-cache.txt" |
    sed 's/^| dhrystone /| dhrystone[^dhry-lto] /' >"$T/opt.md"
sizes gcc-16.2-rc29-030-{O2,Os,O3,O2-lto}-030-cache >>"$T/opt.md"
tools/results-splice.py results/opt-levels.md "$T/opt.md"

# The release binaries on a 68040, then -m68020-60 against -m68060 on a
# 68060.
tools/results-table.py \
    "68000=$G-rc29-000-040.txt" "68020=$G-rc29-020-040.txt" \
    "68020-60-FP=$G-rc29-020fp-040.txt" "68040-FP=$G-rc29-O2-040.txt" |
    sed -E 's/^\| (wipeout-tris|nfs3-[a-z]+) /| \1[^softfloat] /' \
    >"$T/cpus.md"
sizes gcc-16.2-rc29-{000,020,020fp,O2}-040 >>"$T/cpus.md"
tools/results-table.py --best \
    "-m68020-60 -m68881=$G-rc29-020fp-060-cache.txt" \
    "-m68060 -m68881=$G-rc29-060fp-060-cache.txt" >"$T/060.md"
sizes gcc-16.2-rc29-{020fp,060fp}-060-cache >>"$T/060.md"
tools/results-splice.py results/cpus.md "$T/cpus.md" "$T/060.md"

# Register arguments.
tools/results-table.py --best \
    "stack args=$G-rc29-base-040.txt" \
    "-mregparm=2=$G-rc29-regparm2-040.txt" \
    "-mregparm=4=$G-rc29-regparm4-040.txt" \
    "-msasregparm=$G-rc29-sasregparm-040.txt" >"$T/regparm.md"
sizes gcc-16.2-rc29-{base,regparm2,regparm4,sasregparm}-040 >>"$T/regparm.md"
tools/results-splice.py results/regparm.md "$T/regparm.md"

# The C runtimes. Their runs are not part of regen-results.sh: they boot
# AmigaOS 3.2.3 on Amiberry (see results/runtimes.md).
C=$R/runtimes
tools/results-table.py --best "newlib=$C/newlib.txt" "libnix=$C/nix20.txt" \
    "clib2=$C/clib2.txt" >"$T/runtimes.md"
sizes runtimes-{newlib,nix20,clib2} >>"$T/runtimes.md"
# The JSON benchmarks across releases, a table each. The clib2 of rc21 and
# rc22 hangs before printing anything, so there is no file for it.
for b in json-parse json-print; do
    tools/results-releases-table.py --releases "$(echo rc{21..29} | tr ' ' ,)" --bench "$b" \
        "newlib=$(printf "$C/json-rc%s-newlib.txt," {21..29} | sed 's/,$//')" \
        "libnix=$(printf "$C/json-rc%s-nix20.txt," {21..29} | sed 's/,$//')" \
        "clib2=hangs,hangs,$(printf "$C/json-rc%s-clib2.txt," {23..29} | sed 's/,$//')" \
        >"$T/runtimes-$b.md"
done
tools/results-splice.py results/runtimes.md "$T/runtimes.md" \
    "$T/runtimes-json-parse.md" "$T/runtimes-json-print.md"

# The emulators, against the same binary on the cycle-counted 68040. Their
# runs are not part of regen-results.sh: two of them boot AmigaOS, and
# Emu68's ran on a PiStorm. Emu68 ran the CI build of a later commit with
# the same code, measured against that build on the 68040. The geomeans use
# the benchmarks every column ran correctly (see results/emulators.md):
# Emu68's nfs3 check values differ (see the footnote), and vamos gets
# nfs3-clip and math-trans wrong.
E=$R/emulators
M=$R/emu68
emu_skip=math-trans,nfs3-project,nfs3-clip
{ tools/results-table.py --speedup --geomean-skip=$emu_skip \
    "25 MHz 68040=$E/68040-25mhz.txt" \
    "Copperline=$E/copperline-jit.txt" "vamos=$E/vamos.txt" \
    "volamos=$E/volamos-jit.txt" "Amiberry=$E/amiberry-jit.txt" \
    "Emu68[^emu68]=$M/cm5-2400-ci.txt:$M/68040-ci.txt" 2>"$T/emulators.err" || true; } |
    sed -E 's/^\| (nfs3-[a-z]+) /| \1[^emu68fpu] /' >"$T/emulators.md"
if grep -vE '^(Emu68\[\^emu68\]: )?nfs3-[a-z]*: check values differ' "$T/emulators.err"; then
    exit 1
fi
tools/results-splice.py results/emulators.md "$T/emulators.md"

# Emu68 on the hardware of the people who sent in their runs, each against
# its own binary on the cycle-counted 68040. The geomeans use the benchmarks
# every binary has, without the two nfs3 ones whose check values Emu68 gets
# different.
emu68_skip=json-parse,json-print,sort-long,strtod,printf,qsort,math-trans,nfs3-project,nfs3-clip
{ tools/results-table.py --speedup --geomean-skip=$emu68_skip \
    "Pi 4, 1800 MHz=$M/pi4-1800-v2.0.txt:$M/68040-v2.0.txt" \
    "Pi 4, 2100 MHz=$M/pi4-2100-v2.0.txt:$M/68040-v2.0.txt" \
    "CM5=$M/cm5-2400-v2.1.txt:$M/68040-v2.1.txt" \
    "CM5, rc28=$M/cm5-2400-ci.txt:$M/68040-ci.txt" \
    2>"$T/emu68.err" || true; } |
    sed -E 's/^\| (nfs3-[a-z]+) /| \1[^fpu] /' >"$T/emu68.md"
if grep -vE ': nfs3-[a-z]*: check values differ' "$T/emu68.err"; then
    exit 1
fi
tools/results-splice.py results/emu68.md "$T/emu68.md"
