#!/usr/bin/env python3
# SPDX-License-Identifier: 0BSD
#
# Fill in the cells of the compilers table that have no time.
#
# The table has the columns benchmark | gcc 6.5 | bebbo's gcc 6.5 |
# gcc 16.2 | vbcc | SAS/C, and the runs are given in that order.
# results-table.py's stderr says which check values differ. The empty cells
# become:
#   run's own check failed           "wrong output"
#   vbcc, check value differs        "wrong output"
#   vbcc, benchmark missing          "failed" ("not built" for the C++
#                                    NFS3 kernels)
#   SAS/C, benchmark missing         "not built"
#   gcc, benchmark missing           "failed"
#   vbcc's geomean                   left empty if a benchmark it covers
#                                    failed or gave the wrong output

import re
import sys
from pathlib import Path

# The columns of the table.
GCC = (1, 2, 3)
VBCC = 4
SASC = 5

if len(sys.argv) != 3 + SASC:
    sys.exit(f"Usage: {sys.argv[0]} <table.md> <results-table.py stderr> <run of each column>...")

table, mismatches = Path(sys.argv[1]), Path(sys.argv[2])
wrong = {
    line.split(":")[0]
    for line in mismatches.read_text().splitlines()
    if "check values differ" in line
}
# The benchmarks whose output a run's own check rejected, by column.
WRONG_OUTPUT = re.compile(r"^([a-z][a-z0-9-]*) +run \d+ produced wrong output", re.MULTILINE)
wrong_output = [set(WRONG_OUTPUT.findall(Path(p).read_text())) for p in sys.argv[3:]]

# The benchmarks results-tables.sh leaves out of the geomean.
GEOMEAN_SKIP = {
    "strtod",
    "printf",
    "nfs3-project",
    "nfs3-clip",
    "sha512",
    "aesgcm",
    "chacha20poly1305",
    "x25519",
}

vbcc_broken = False
for line in table.read_text().splitlines():
    cells = [c.strip() for c in line.strip("|").split("|")]
    if len(cells) != 1 + SASC or cells[0] in ("benchmark", "---"):
        print(line)
        continue
    name = re.sub(r"\[\^[^]]*\]", "", cells[0])
    if name == "**GEOMEAN**":
        if vbcc_broken:
            cells[VBCC] = ""
    else:
        for col in range(1, 1 + SASC):
            if not cells[col] and name in wrong_output[col - 1]:
                cells[col] = "wrong output"
        if name in wrong:
            cells[VBCC] = "wrong output"
        elif not cells[VBCC]:
            cells[VBCC] = "not built" if name.startswith("nfs3-") else "failed"
        if cells[VBCC] in ("wrong output", "failed") and name not in GEOMEAN_SKIP:
            vbcc_broken = True
        if not cells[SASC]:
            cells[SASC] = "not built"
        for col in GCC:
            if not cells[col]:
                cells[col] = "failed"
    print(("| " + " | ".join(cells) + " |").replace("|  |", "| |"))
