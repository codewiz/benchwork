#!/usr/bin/env python3
# SPDX-License-Identifier: 0BSD
#
# Turn the sizes tools/common-sizes.py saved into a Markdown table: a row per
# component and a column per build, then the total of the components that
# every build has. The percentages are against the first column, and the
# smallest size of each row is in bold.

import sys
from pathlib import Path

# The rows: a component, and its name in the table.
COMPONENTS = {
    "libpng": "libpng",
    "zlib": "zlib",
    "cjson": "cJSON",
    "lha": "LHa",
    "freetype": "FreeType's ftgrays",
    "dhry": "Dhrystone",
    "wipeout": "Wipeout's kernel",
    "benchwork": "Benchwork's own code",
    "amissl": "AmiSSL",
    "nfs3": "NFS3 kernels",
}

if len(sys.argv) < 5 or sys.argv[1] != "--results-dir":
    sys.exit(f"Usage: {sys.argv[0]} --results-dir <dir> <label>=<name> <label>=<name> ...")

labels, totals, parts = [], [], []
for arg in sys.argv[3:]:
    label, _, name = arg.rpartition("=")
    first, *rest = (Path(sys.argv[2]) / "sizes" / f"common-{name}").read_text().splitlines()
    labels.append(label)
    totals.append(int(first.split()[1]))
    parts.append({c: int(s) for c, s in map(str.split, rest)})
if unknown := set().union(*parts) - set(COMPONENTS):
    sys.exit(f"unknown components: {', '.join(sorted(unknown))}")


def row(name, values):
    base, least = values[0], min(v for v in values if v is not None)
    cells = []
    for v in values:
        if v is None:
            cells.append("not built")
            continue
        change = round((v - base) / base * 100, 1)
        text = f"{v} ({change:+.1f}%)" if change else str(v)
        cells.append(f"**{text}**" if v == least else text)
    print(f"| {name} | " + " | ".join(cells) + " |")


print("| component | " + " | ".join(labels) + " |")
print("|---" + "|---:" * len(labels) + "|")
for component, name in COMPONENTS.items():
    row(name, [p.get(component) for p in parts])
row("**TOTAL**", totals)
