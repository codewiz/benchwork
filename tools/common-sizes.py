#!/usr/bin/env python3
# SPDX-License-Identifier: 0BSD
#
# Save the code size of several compilers' builds of Benchwork, for the
# compilers page.
#
# The sizes of the binaries can't be compared: vbcc and SAS/C don't build
# all the benchmarks, and each compiler links its own C library. So the size
# of a build is the sum of its object files that every build has. It counts
# the code and the initialized data, as the compilers don't agree on the
# section for constants.
#
# Each NAME=BUILD is a build directory, and its size goes to
# sizes/common-NAME in the results directory, where results-sizes.py reads
# it. The size of each component follows, for common-sizes-table.py: the
# directories of third_party/, and Benchwork's own code. amissl and nfs3,
# which some compilers don't build, are there but not in the total. --size
# is the m68k-amigaos-size to use.

import argparse
import subprocess
from collections import Counter
from pathlib import Path


def sizes(tool, build):
    """The text and data size of each object file, by its path in BUILD."""
    objects = sorted(build.rglob("*.o"))
    if not objects:
        raise SystemExit(f"{build}: no object files")
    out = subprocess.run([tool, *objects], check=True, capture_output=True, text=True).stdout
    rows = [line.split() for line in out.splitlines()[1:]]
    return {o.relative_to(build): int(r[0]) + int(r[1]) for o, r in zip(objects, rows, strict=True)}


def component(path):
    return path.parts[1] if path.parts[0] == "third_party" else "benchwork"


ap = argparse.ArgumentParser()
ap.add_argument("--results-dir", type=Path, required=True)
ap.add_argument("--size", required=True)
ap.add_argument("builds", nargs="+", metavar="NAME=BUILD")
opts = ap.parse_args()

builds = {}
for arg in opts.builds:
    name, _, build = arg.rpartition("=")
    builds[name] = sizes(opts.size, Path(build))
common = set.intersection(*map(set, builds.values()))
print(f"common objects: {len(common)}")
for name, objects in builds.items():
    total = sum(objects[o] for o in common)
    parts = Counter()
    for o, size in objects.items():
        if o in common or component(o) in ("amissl", "nfs3"):
            parts[component(o)] += size
    (opts.results_dir / "sizes" / f"common-{name}").write_text(
        f"common-{name} {total}\n" + "".join(f"{c} {s}\n" for c, s in sorted(parts.items())))
    print(f"{name}: {total}")
