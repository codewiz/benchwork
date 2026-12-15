#!/usr/bin/env python3
# SPDX-License-Identifier: 0BSD
#
# Draw benchwork output files as an SVG: one cluster of horizontal bars per
# benchmark (and one for the geomean), one bar per file, with the speed
# relative to the first file, whose bars all sit at 1.0, or to the BASE of a
# column given as LABEL=FILE:BASE, as in results-table.py; --help lists the
# options.
#
# --sizes draws one bar per build for its code size instead. --lines draws
# one line per benchmark across any number of files, for a series of
# releases: the time in ms on a log scale, colored by workload family.
#
# The files are read with results-table.py's parser, so the same arguments
# serve both. Up to five files: the colors are a fixed, validated set, and a
# missing row (a benchmark that failed) is marked instead of drawn.

import argparse
import importlib.util
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("results_table",
                                              os.path.join(HERE, "results-table.py"))
results_table = importlib.util.module_from_spec(spec)
spec.loader.exec_module(results_table)

# Light and dark steps of the same four hues, in a fixed order.
COLORS = [("#2a78d6", "#3987e5"), ("#eb6834", "#d95926"),
          ("#1baf7a", "#199e70"), ("#eda100", "#c98500"),
          ("#e87ba4", "#d55181"), ("#8a63d2", "#9d7be0")]

# The color of each benchmark group on the --lines charts, an index into
# COLORS: fixed, so that a group looks the same on every chart.
GROUP_COLORS = {"compression": 0, "memory": 1, "graphics": 2, "crypto": 3,
                "libc": 4, "text": 5}

BAR = 12          # bar thickness
GAP = 2           # surface gap between bars of a cluster
PAD = 16          # air between clusters
LEFT = 180        # room for the benchmark names
RIGHT = 130       # room for the labels past the longest bar
WIDTH = 940
TOP = 36          # the legend
AXIS = 26         # the axis below the plot
LABEL_MIN = 0.05  # the smallest change that gets a label on the speed charts
LOG_TICKS = [1, 2, 5, 10, 20, 50, 100, 200, 500, 1000, 2000, 5000]


def esc(s):
    return s.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


def start(title, height, ncolors):
    """The SVG element, its light and dark styles, and the background."""
    out = [(f'<svg xmlns="http://www.w3.org/2000/svg" width="{WIDTH}" '
            f'height="{height}" viewBox="0 0 {WIDTH} {height}" role="img" '
            f'aria-label="{esc(title)}">')]
    css = [
        (".t{font-family:system-ui,-apple-system,'Segoe UI',Helvetica,Arial,sans-serif;"
         "font-size:12px;fill:#0b0b0b}"),
        ".t.muted{fill:#52514e}",
        ".t.big{font-size:16px}", ".t.name{font-weight:600}",
        ".t.axis{fill:#52514e;font-size:12px}",
        ".grid{stroke:#e6e5e1;stroke-width:1}", ".ref{stroke:#0b0b0b;stroke-width:2}",
        ".bg{fill:#fcfcfb}", ".ring{stroke:#fcfcfb;stroke-width:2}",
        ".dot{fill:#0b0b0b}",
    ]
    for i, (light, _) in enumerate(COLORS[:ncolors]):
        css.append(f".s{i}{{fill:{light}}}.k{i}{{stroke:{light}}}")
    dark = [
        ".t{fill:#ffffff}", ".t.muted{fill:#c3c2b7}", ".t.axis{fill:#c3c2b7}",
        ".grid{stroke:#333331}", ".ref{stroke:#ffffff}", ".bg{fill:#1a1a19}",
        ".ring{stroke:#1a1a19}", ".dot{fill:#ffffff}",
    ]
    for i, (_, d) in enumerate(COLORS[:ncolors]):
        dark.append(f".s{i}{{fill:{d}}}.k{i}{{stroke:{d}}}")
    out.append("<style>" + "".join(css) +
               "@media(prefers-color-scheme:dark){" + "".join(dark) + "}</style>")
    out.append(f'<rect class="bg" width="{WIDTH}" height="{height}"/>')
    return out


def scale(ratios, least=1.0, log=False):
    """The axis end, the next half above the longest bar (the next 1, 2 or 5
    times a power of ten on a log axis from 1.0), and the x mapping."""
    plot_w = WIDTH - LEFT - RIGHT
    if log:
        xmax = next(t for t in LOG_TICKS if t >= max(ratios))
        return xmax, lambda ratio: LEFT + math.log(ratio) / math.log(xmax) * plot_w
    xmax = max(least, (int(max(ratios) * 2) + 1) / 2)
    return xmax, lambda ratio: LEFT + ratio / xmax * plot_w


def grid(out, xmax, x, top, plot_h, log=False):
    """Gridlines at every half (at 1, 2 and 5 times the powers of ten on a
    log axis), the reference line at 1.0 on top."""
    ticks = [t for t in LOG_TICKS if t <= xmax] if log else \
        [i / 2 for i in range(int(xmax * 2) + 1)]
    for t in ticks:
        cls = "ref" if t == 1.0 else "grid"
        out.append(f'<line class="{cls}" x1="{x(t):.1f}" y1="{top}" '
                   f'x2="{x(t):.1f}" y2="{top + plot_h}"/>')
        text = f"{t:g}x" if log else f"{t:.1f}x"
        out.append(f'<text class="t axis" x="{x(t):.1f}" y="{top + plot_h + 18}" '
                   f'text-anchor="middle">{text}</text>')


def bar(out, i, y, w):
    """A bar of color i, square at the baseline and rounded at the data end."""
    rx = min(4, w / 2)
    out.append(f'<path class="s{i}" d="M{LEFT},{y} h{w - rx:.1f} '
               f'a{rx},{rx} 0 0 1 {rx},{rx} v{BAR - 2 * rx} '
               f'a{rx},{rx} 0 0 1 -{rx},{rx} h-{w - rx:.1f} z"/>')


def label_x(x, ratio, text):
    """Where a label goes: just past its bar, or past the 1.0 line when the
    label would cross it. 12px digits are about 6.5px wide."""
    end = x(ratio) + 5
    if end + 6.5 * len(text) > x(1.0) - 4 and ratio < 1.0:
        end = x(1.0) + 5
    return end


def better(out, text):
    """The which-way-is-better note, top right."""
    out.append(f'<text class="t muted" x="{WIDTH - 12}" y="21" '
               f'text-anchor="end">{text}</text>')


def num(v):
    """Three significant digits, without an exponent."""
    return f"{v:.{max(0, 2 - math.floor(math.log10(v)))}f}"


def sizes(opts):
    """One bar per build, each labeled with its own name, so no legend."""
    columns = []
    for arg in opts.columns:
        label, _, size = arg.rpartition("=")
        columns.append((label, int(size)))
    base = columns[0][1]
    ratios = [size / base for _, size in columns]
    xmax, x = scale(ratios)
    pitch = BAR + PAD
    top = TOP
    plot_h = len(columns) * pitch
    height = top + plot_h + AXIS
    out = start(opts.title, height, len(columns))
    better(out, "&#9664; Size: less is better")
    grid(out, xmax, x, top, plot_h)
    for i, ((label, size), ratio) in enumerate(zip(columns, ratios)):
        y = top + i * pitch + PAD / 2
        out.append(f'<text class="t big" x="{LEFT - 12}" y="{y + BAR - 1}" '
                   f'text-anchor="end">{esc(label)}</text>')
        bar(out, i, y, x(ratio) - LEFT)
        text = f"{size}"
        if i > 0:
            text += f" ({(ratio - 1) * 100:+.2f}%)"
        out.append(f'<text class="t muted" x="{label_x(x, ratio, text):.1f}" '
                   f'y="{y + BAR - 2}">{text}</text>')
    out.append("</svg>")
    return out


def lines(opts, columns):
    """Every benchmark as one line across the files in order, in ms on a log
    scale so that equal changes have equal slopes, named at the right end.
    Time rather than speed: relative speeds would all start at 1.0 and
    bunch up."""
    group_of = results_table.groups()
    series = [(n, [c[1].get(n) for c in columns],
               GROUP_COLORS.get(group_of.get(n), 0)) for n in columns[0][1]]
    series.append(("geomean", [c[4] for c in columns], None))
    # The legend names the groups on this chart, in the order of their
    # colors.
    shown = {group_of.get(n) for n, *_ in series} & set(GROUP_COLORS)
    legend = [(g, GROUP_COLORS[g]) for g in sorted(shown, key=GROUP_COLORS.get)]
    # Seconds from 5 s up, so that the 68000's long times fit the margin.
    ticks = [(t, f"{t} ms" if t < 5000 else f"{t // 1000} s")
             for t in (50, 100, 200, 300, 500, 1000, 2000, 3000, 5000, 10000, 20000,
                       30000, 50000, 100000, 200000, 300000, 500000)]

    def tip(n, i, v, vs):
        rate = columns[i][3].get(n)
        what = f"{num(rate[0])} {rate[1]}, " if rate else ""
        return (f"{n} {columns[i][0]}: {num(v)} ms, {what}"
                f"{(vs[0] / v - 1) * 100:+.2f}% speed")

    return draw_lines(opts.title, [c[0] for c in columns], series, legend, ticks,
                      "&#9660; Time: less is better", tip)


def size_lines(opts):
    """The table release-sizes.sh writes, a line per column across the
    releases, in bytes on a log scale: the sizes are far apart, and equal
    slopes are equal percentages. Benchwork's binary and objects share a
    color, each object has its group's, and the other programs one more."""
    with open(opts.size_lines) as f:
        rows = [line.split() for line in f if line.strip()]
    head, rows = rows[0], rows[1:]
    color = {"benchwork-040": 4, "benchwork-000": 4, "objects": 4,
             "curve25519.o": 3, "pngread.o": 0, "cJSON.o": 5, "deflate.o": 0}
    series = [(name, [None if r[k] == "-" else int(r[k]) for r in rows],
               color.get(name, 2)) for k, name in enumerate(head) if k]
    used = {c for _, _, c in series}
    legend = [(label, c) for label, c in
              (("Benchwork", 4), ("compression", 0), ("crypto", 3), ("text", 5),
               ("programs", 2)) if c in used]
    # The axis fits the sizes closely, so that the lines use all of it; the
    # decades of KB get a heavier line than the 2 and 5 steps between them.
    kb = (5, 10, 20, 50, 100, 200, 500, 1000)
    ticks = [(t * 1024, f"{t} KB" if t < 1000 else "1 MB") for t in kb]
    flat = [v for _, vs, _ in series for v in vs if v]

    def tip(n, i, v, vs):
        first = next(u for u in vs if u)
        return f"{n} {rows[i][0]}: {v} bytes, {(v / first - 1) * 100:+.2f}%"

    return draw_lines(opts.title, [r[0] for r in rows], series, legend, ticks,
                      "&#9660; Size: less is better", tip,
                      span=(min(flat) / 1.05, max(flat) * 1.05),
                      major={10 * 1024, 100 * 1024, 1000 * 1024})


def draw_lines(title, xlabels, series, legend, ticks, better_text, tip,
               span=None, major=()):
    """SERIES, each (name, values, color index or None for the reference
    line), as lines across XLABELS on a log axis with the TICKS (value,
    label) that fall in range, named at the right end. A value of None is a
    gap. TIP(name, i, value, values) is the tooltip of each point. SPAN, a
    (low, high) pair, fixes the axis instead of fitting it to the data, and
    the MAJOR ticks get a heavier line."""
    flat = [v for _, vs, _ in series for v in vs if v]
    if span:
        lo, hi = math.log10(span[0]), math.log10(span[1])
    else:
        lo, hi = math.log10(min(flat) * 0.9), math.log10(max(flat) * 1.1)
    left, right, top, bottom, height = 64, 160, 44, 30, 680
    w, h = WIDTH - left - right, height - top - bottom
    x = lambda i: left + i / (len(xlabels) - 1) * w
    y = lambda v: top + (hi - math.log10(v)) / (hi - lo) * h
    out = start(title, height, len(COLORS))
    better(out, better_text)
    lx = left
    for label, i in legend:
        out.append(f'<rect class="s{i}" x="{lx}" y="8" width="14" height="14" rx="2"/>')
        out.append(f'<text class="t big" x="{lx + 20}" y="21">{label}</text>')
        lx += 20 + 9 * len(label) + 24
    for i in range(len(xlabels)):
        out.append(f'<line class="grid" x1="{x(i):.1f}" y1="{top}" x2="{x(i):.1f}" '
                   f'y2="{top + h}" stroke-dasharray="3 4"/>')
    for t, label in ticks:
        if lo - 1e-9 <= math.log10(t) <= hi + 1e-9:
            out.append(f'<line class="grid" x1="{left}" y1="{y(t):.1f}" '
                       f'x2="{left + w}" y2="{y(t):.1f}"'
                       f'{" stroke-width=\"2\"" if t in major else ""}/>')
            out.append(f'<text class="t axis" x="{left - 6}" y="{y(t) + 4:.1f}" '
                       f'text-anchor="end">{label}</text>')
    for i, label in enumerate(xlabels):
        # A long last label, such as rc28-pre, grows into the margin.
        tx, anchor = (x(i) - 14, "start") if i == len(xlabels) - 1 else (x(i), "middle")
        out.append(f'<text class="t axis" x="{tx:.1f}" y="{height - 10}" '
                   f'text-anchor="{anchor}">{esc(label)}</text>')
    # The names at the right end, pushed apart where they would overlap.
    ends = sorted((y(vs[-1]), n) for n, vs, _ in series if vs[-1])
    placed = []
    for ey, n in ends:
        placed.append([max(ey, placed[-1][0] + 13) if placed else ey, n])
    over = placed[-1][0] - (top + h)
    for p in placed if over > 0 else ():
        p[0] -= over
    for k in range(len(placed) - 2, -1, -1):
        placed[k][0] = min(placed[k][0], placed[k + 1][0] - 13)
    names = {n: py for py, n in placed}
    for n, vs, f in series:
        geo = f is None
        d = "".join(f'{"L" if i and vs[i - 1] else "M"}{x(i):.1f},{y(v):.1f}'
                    for i, v in enumerate(vs) if v)
        out.append(f'<path class="{"ref" if geo else f"k{f}"}" d="{d}" fill="none" '
                   f'stroke-width="{3 if geo else 2}" stroke-linejoin="round">'
                   f'<title>{esc(n)}</title></path>')
        for i, v in enumerate(vs):
            if v:
                # A dot ringed with the surface color, and a wider hit target
                # for the tooltip.
                out.append(f'<circle class="{"dot" if geo else f"s{f}"} ring" '
                           f'cx="{x(i):.1f}" cy="{y(v):.1f}" r="4"/>')
                out.append(f'<circle cx="{x(i):.1f}" cy="{y(v):.1f}" r="7" '
                           f'fill="transparent"><title>{esc(tip(n, i, v, vs))}'
                           f'</title></circle>')
        if vs[-1]:
            # A leader from the line's end to its name, which may have moved.
            out.append(f'<path class="grid" d="M{left + w + 2},{y(vs[-1]):.1f} '
                       f'L{left + w + 10},{names[n]:.1f} h6" fill="none"/>')
            out.append(f'<text class="t{" name" if geo else ""}" x="{left + w + 20}" '
                       f'y="{names[n] + 4:.1f}">{esc(n)}</text>')
    out.append("</svg>")
    return out


def main(args):
    ap = argparse.ArgumentParser()
    ap.add_argument("-o", "--output", default="results.svg")
    # Not drawn: the title and the caption belong to the document that shows
    # the chart. The title is the SVG's accessible name.
    ap.add_argument("-t", "--title", default="Speed relative to the first compiler")
    ap.add_argument("--sizes", action="store_true",
                    help="the arguments are LABEL=BYTES: chart the code sizes")
    ap.add_argument("--geomean-skip", default="", metavar="NAME,...",
                    help="benchmarks left out of the geomean, which some "
                    "compilers cannot build")
    ap.add_argument("--groups", default="", metavar="GROUP,...",
                    help="only the benchmarks of these groups")
    ap.add_argument("--skip-groups", default="", metavar="GROUP,...",
                    help="leave the benchmarks of these groups out")
    ap.add_argument("--hide-base", action="store_true",
                    help="do not draw the first file's bars, which are all 1.0")
    ap.add_argument("--log", action="store_true",
                    help="a log axis from 1.0, labeled with the speedup, for "
                    "speeds far apart")
    ap.add_argument("--lines", action="store_true",
                    help="one line per benchmark across the files in order, "
                    "for a series of releases")
    ap.add_argument("--size-lines", metavar="FILE",
                    help="a line per column of release-sizes.sh's table, "
                    "instead of LABEL=FILE arguments")
    ap.add_argument("columns", nargs="*", metavar="LABEL=FILE")
    opts = ap.parse_args(args)
    if opts.size_lines:
        write(opts.output, size_lines(opts))
        return
    if not opts.columns:
        ap.error("LABEL=FILE arguments are needed")
    if len(opts.columns) - opts.hide_base > len(COLORS) and not opts.lines:
        sys.exit(f"at most {len(COLORS)} files drawn")
    if opts.sizes:
        write(opts.output, sizes(opts))
        return

    skip = set(filter(None, opts.geomean_skip.split(",")))
    keep = results_table.selector(set(filter(None, opts.groups.split(","))),
                                  set(filter(None, opts.skip_groups.split(","))))
    columns = []
    # The benchmarks each column's run reported as failed or as producing
    # the wrong output, which leaves no time, by label.
    failed, wrong = {}, {}
    for arg in opts.columns:
        columns.append(results_table.column(arg, skip, keep))
        label = columns[-1][0]
        path = arg.rpartition("=")[2].partition(":")[0]
        with open(path) as f:
            output = [line.rstrip() for line in f]
        failed[label] = {line.split()[0] for line in output if line.endswith(" failed")}
        wrong[label] = {line.split()[0] for line in output
                        if line.endswith(" produced wrong output")}
    if opts.lines:
        write(opts.output, lines(opts, columns))
        return

    names = []
    for _, times, *_ in columns:
        for name in times:
            if name not in names:
                names.append(name)
    # A cell is the speed relative to the first column, or to the column's
    # own BASE, "failed" when the benchmark did not run, or "wrong" when its
    # output differs from the reference's, which makes its time meaningless.
    # A column with any such cell gets no geomean. A benchmark left out of
    # the geomean costs no column its geomean, and one that a column lacks
    # was not built for it unless the run said it failed.
    def cell(c, n):
        base_times, base_checks = c[5][:2] if c[5] else columns[0][1:3]
        if n in wrong[c[0]]:
            return "wrong"
        if n not in c[1]:
            return "not built" if n in skip and n not in failed[c[0]] else "failed"
        if n not in base_times:
            return "no reference time"
        if c[2].get(n) != base_checks.get(n):
            return "wrong"
        return base_times[n] / c[1][n]

    def geomean(c):
        return c[5][3] / c[5][2] if c[5] else columns[0][4] / c[4]

    rows = [(n, [cell(c, n) for c in columns]) for n in names]
    complete = [all(isinstance(r[1][i], float) or r[0] in skip for r in rows)
                for i in range(len(columns))]
    rows.append(("geomean", [geomean(c) if complete[i] else "n/a"
                             for i, c in enumerate(columns)]))

    ratios = [r for _, rs in rows for r in rs if isinstance(r, float)]
    xmax, x = scale(ratios, log=opts.log)
    # With --hide-base the first file is only the reference: its bars would
    # all sit at 1.0, which the reference line already shows.
    first = 1 if opts.hide_base else 0
    shown = len(columns) - first
    cluster_h = shown * BAR + (shown - 1) * GAP
    pitch = cluster_h + PAD
    plot_h = len(rows) * pitch
    height = TOP + plot_h + AXIS
    out = start(opts.title, height, shown)
    better(out, "Speed: more is better &#9654;")

    # Legend.
    lx = LEFT
    for i, (label, *_) in enumerate(columns[first:]):
        out.append(f'<rect class="s{i}" x="{lx}" y="8" width="14" height="14" rx="2"/>')
        out.append(f'<text class="t big" x="{lx + 20}" y="21">{esc(label)}</text>')
        # A rough width of the label at 16px: dashes, spaces and thin
        # letters take about half the room of the others.
        lx += 20 + sum(5 if c in " -.,:;!|()ijlft1" else 9 for c in label) + 28

    grid(out, xmax, x, TOP, plot_h, opts.log)

    for r, (name, rs) in enumerate(rows):
        y0 = TOP + r * pitch
        cls = "t big name" if name == "geomean" else "t big"
        out.append(f'<text class="{cls}" x="{LEFT - 12}" y="{y0 + cluster_h / 2 + 5:.1f}" '
                   f'text-anchor="end">{esc(name)}</text>')
        for i, ratio in enumerate(rs):
            if i < first:
                continue
            y = y0 + (i - first) * (BAR + GAP)
            if not isinstance(ratio, float):
                text = {"wrong": "wrong output"}.get(ratio, ratio)
                out.append(f'<text class="t muted" x="{LEFT + 6}" y="{y + BAR - 2}">'
                           f'{text}</text>')
                continue
            bar(out, i - first, y, x(ratio) - LEFT)
            # The rate, and the change in speed: on a log axis, the speedup.
            if opts.log:
                text = f"{num(ratio)}x"
                out.append(f'<text class="t muted" x="{x(ratio) + 5:.1f}" '
                           f'y="{y + BAR - 2}">{text}</text>')
            elif i > 0 and abs(ratio - 1) >= LABEL_MIN:
                rate = columns[i][3].get(name)
                text = f"{(ratio - 1) * 100:+.2f}%"
                if rate:
                    text = f"{num(rate[0])} {rate[1]} ({text})"
                out.append(f'<text class="t muted" x="{label_x(x, ratio, text):.1f}" '
                           f'y="{y + BAR - 2}">{text}</text>')
    out.append("</svg>")
    write(opts.output, out)


def write(path, out):
    with open(path, "w") as f:
        f.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main(sys.argv[1:])
