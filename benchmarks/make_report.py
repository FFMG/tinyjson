# Licensed to Florent Guelfucci under one or more agreements.
# Florent Guelfucci licenses this file to you under the MIT license.
# See the LICENSE file in the project root for more information.
"""Create BENCHMARKS.md and the charts from the saved results.

  python benchmarks/make_report.py                 the latest results
  python benchmarks/make_report.py results.json    those results

Only the python standard library is needed.
"""
import json
import sys
from html import escape
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent

NOISE = 0.05

THEMES = {
  "light": {"surface": "#ffffff", "text": "#191919", "muted": "#666666", "grid": "#e7e7e7", "axis": "#c2c2c2",
            "accent": "#257de0", "other": "#a9a9a9"},
  "dark": {"surface": "#191919", "text": "#efefef", "muted": "#9c9c9c", "grid": "#303030", "axis": "#474747",
           "accent": "#338ced", "other": "#6f6f6f"},
}

DATASETS = {
  "small": ("Small", "a configuration file"),
  "medium": ("Medium", "an API reply"),
  "twitter": ("Twitter", "text and Unicode"),
  "citm_catalog": ("CITM catalog", "many objects and keys"),
  "canada": ("Canada", "nearly all decimal numbers"),
  "large": ("Large", "a long list of records"),
}

SCENARIOS = {
  "read": {
    "title": "Read", "unit": "MB/s",
    "text": "Parse the text into a document, then free it."},
  "read_and_use": {
    "title": "Read and use", "unit": "MB/s",
    "text": "Parse the text, visit every key and value once, then free the document."},
  "write_minified": {
    "title": "Write, minified", "unit": "MB/s",
    "text": "Write a document as text without any white space."},
  "write_indented": {
    "title": "Write, indented", "unit": "MB/s",
    "text": "Write a document as text, indented by 2 spaces."},
  "build": {
    "title": "Build", "unit": "records/s", "sizes": {"10": "10 records", "1000": "1,000 records"},
    "text": "Create a list of records in code, then free it. Each record has 5 properties and a nested array."},
  "lookup": {
    "title": "Lookup", "unit": "lookups/s", "sizes": {"10": "10 keys", "1000": "1,000 keys"},
    "text": "Find a value by its key in an object that is already parsed."},
}


# ---------------------------------------------------------------- the numbers
def panels_of(scenario, results):
  """Return (benchmark name, title, amount of work) for each panel of a scenario."""
  if "sizes" in SCENARIOS[scenario]:
    return [(f"{scenario}/{size}", title, int(size)) for size, title in SCENARIOS[scenario]["sizes"].items()]
  sizes = results["data-sizes"]
  return [(f"{scenario}/{name}", f"{title}, {format_size(sizes[name])}", sizes[name])
          for name, (title, _) in DATASETS.items() if name in sizes]


def speed_of(result, amount, unit):
  """The speed per second, or None if there is no valid measure."""
  if result is None or "failed" in result:
    return None
  per_second = amount / (result["fastest-nanoseconds"] / 1e9)
  return per_second / 1e6 if unit == "MB/s" else per_second


def format_size(size):
  if size >= 1e6:
    return f"{size / 1e6:.1f} MB"
  if size >= 1e3:
    return f"{size / 1e3:.0f} KB"
  return f"{size} bytes"


def format_speed(value):
  for limit, suffix in ((1e9, "G"), (1e6, "M"), (1e4, "K")):
    if value >= limit:
      return f"{value / (1e3 if suffix == 'K' else limit):.3g}{suffix}"
  if value >= 100:
    return f"{value:,.0f}"
  return f"{value:.3g}"


def missing_text(result):
  return "n/a" if result is None else "failed"


# ---------------------------------------------------------------- the charts
def text(x, y, content, colour, size=12, anchor="start", weight="400"):
  return (f'<text x="{x:.1f}" y="{y:.1f}" fill="{colour}" font-size="{size}" text-anchor="{anchor}" '
          f'font-weight="{weight}">{escape(content)}</text>')


def svg_start(width, height, title, subtitle, theme):
  return [
    f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}" '
    f'role="img" aria-label="{escape(title, quote=True)}" font-family="system-ui, -apple-system, \'Segoe UI\', sans-serif">',
    f'<rect width="{width}" height="{height}" rx="8" fill="{theme["surface"]}"/>',
    text(24, 34, title, theme["text"], 18, weight="600"),
    text(24, 56, subtitle, theme["muted"], 13),
  ]


def bar(x, y, width, height, colour):
  """Rounded where the data ends, square on the baseline."""
  radius = min(4, width / 2)
  return (f'<path d="M{x:.1f} {y:.1f}h{width - radius:.1f}a{radius:.1f} {radius:.1f} 0 0 1 {radius:.1f} {radius:.1f}'
          f'v{height - 2 * radius:.1f}a{radius:.1f} {radius:.1f} 0 0 1 -{radius:.1f} {radius:.1f}H{x:.1f}z" fill="{colour}"/>')


def comparison_chart(scenario, results, libraries, theme):
  """One panel per file, one bar per library. TinyJSON is highlighted, the order never changes."""
  details = SCENARIOS[scenario]
  panels = panels_of(scenario, results)
  columns, width, panel_width = 2, 880, 404
  row_height = 24
  panel_height = 38 + row_height * len(libraries) + 18
  rows = (len(panels) + columns - 1) // columns
  height = 76 + rows * panel_height + 28
  parts = svg_start(width, height, f"{details['title']}: {details['unit']}, longer is faster", details["text"], theme)
  label_width, value_width = 104, 62
  for index, (benchmark, title, amount) in enumerate(panels):
    left = 24 + (index % columns) * (panel_width + 24)
    top = 76 + (index // columns) * panel_height
    parts.append(text(left, top + 20, title, theme["text"], 13, weight="600"))
    entries = [(library, library["results"].get(benchmark)) for library in libraries]
    speeds = [speed_of(result, amount, details["unit"]) for _, result in entries]
    fastest = max((speed for speed in speeds if speed is not None), default=1)
    base = left + label_width
    room = panel_width - label_width - value_width
    for row, ((library, result), speed) in enumerate(zip(entries, speeds)):
      y = top + 34 + row * row_height
      is_tinyjson = library["name"] == "TinyJSON"
      parts.append(text(base - 8, y + 12, library["name"], theme["text" if is_tinyjson else "muted"], 12, "end",
                        "600" if is_tinyjson else "400"))
      if speed is None:
        parts.append(text(base + 8, y + 12, missing_text(result), theme["muted"]))
        continue
      length = max(speed / fastest * room, 1.5)
      parts.append(bar(base, y, length, 16, theme["accent" if is_tinyjson else "other"]))
      parts.append(text(base + length + 6, y + 12, format_speed(speed), theme["text"], 12,
                        weight="600" if is_tinyjson else "400"))
    bottom = top + 32 + row_height * len(entries)
    parts.append(f'<line x1="{base}" y1="{top + 30}" x2="{base}" y2="{bottom}" stroke="{theme["axis"]}"/>')
  parts.append(text(24, height - 14, "All the bars start at zero. Each panel has its own scale.", theme["muted"], 11))
  parts.append("</svg>")
  return "\n".join(parts) + "\n"


def history_chart(scenario, results, versions, theme):
  """One panel per file, the speed of each version of TinyJSON."""
  details = SCENARIOS[scenario]
  panels = panels_of(scenario, results)
  columns, width, panel_width, plot_height = 3, 880, 261, 104
  panel_height = plot_height + 72
  rows = (len(panels) + columns - 1) // columns
  height = 76 + rows * panel_height + 28
  parts = svg_start(width, height, f"TinyJSON versions, {details['title'].lower()}: {details['unit']}, higher is faster",
                    details["text"], theme)
  for index, (benchmark, title, amount) in enumerate(panels):
    left = 24 + (index % columns) * (panel_width + 24)
    top = 76 + (index // columns) * panel_height
    parts.append(text(left, top + 18, title, theme["text"], 13, weight="600"))
    entries = [version["results"].get(benchmark) for version in versions]
    speeds = [speed_of(result, amount, details["unit"]) for result in entries]
    highest = max((speed for speed in speeds if speed is not None), default=1)
    plot_top, plot_bottom = top + 52, top + 44 + plot_height - 16
    parts.append(f'<line x1="{left}" y1="{plot_bottom}" x2="{left + panel_width}" y2="{plot_bottom}" stroke="{theme["axis"]}"/>')
    step = (panel_width - 48) / max(len(versions) - 1, 1)
    points = []
    for position, (version, speed) in enumerate(zip(versions, speeds)):
      x = left + 24 + position * step
      parts.append(text(x, plot_bottom + 16, version["version"], theme["muted"], 11, "middle"))
      if speed is None:
        parts.append(text(x, plot_bottom - 6, missing_text(entries[position]), theme["muted"], 11, "middle"))
        points.append(None)
      else:
        points.append((x, plot_bottom - speed / highest * (plot_bottom - plot_top), speed))
    for first, second in zip(points, points[1:]):
      if first and second:
        parts.append(f'<line x1="{first[0]:.1f}" y1="{first[1]:.1f}" x2="{second[0]:.1f}" y2="{second[1]:.1f}" '
                     f'stroke="{theme["accent"]}" stroke-width="2" stroke-linecap="round"/>')
    valid = [point for point in points if point]
    for point in valid:
      parts.append(f'<circle cx="{point[0]:.1f}" cy="{point[1]:.1f}" r="4" fill="{theme["accent"]}" '
                   f'stroke="{theme["surface"]}" stroke-width="2"/>')
    for point in dict.fromkeys(valid[:1] + valid[-1:]):
      parts.append(text(point[0], point[1] - 9, format_speed(point[2]), theme["text"], 12, "middle", "600"))
  parts.append(text(24, height - 14, "All the axes start at zero. Each panel has its own scale.", theme["muted"], 11))
  parts.append("</svg>")
  return "\n".join(parts) + "\n"


# ---------------------------------------------------------------- the page
def picture(name, description):
  return (f'<picture>\n  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/{name}-dark.svg">\n'
          f'  <img alt="{escape(description, quote=True)}" src="benchmarks/charts/{name}-light.svg">\n</picture>\n')


def cell(result, amount, unit, fastest=None):
  speed = speed_of(result, amount, unit)
  if speed is None:
    return missing_text(result)
  content = format_speed(speed)
  if result["variation"] > NOISE:
    content += " ~"
  if fastest is not None:
    content = f"**{content}**" if speed == fastest else f"{content} ({fastest / speed:.1f}x)"
  return content


def comparison_table(scenario, results, libraries):
  unit = SCENARIOS[scenario]["unit"]
  lines = [f"| {unit} | " + " | ".join(library["name"] for library in libraries) + " |",
           "|---|" + "---:|" * len(libraries)]
  for benchmark, title, amount in panels_of(scenario, results):
    entries = [library["results"].get(benchmark) for library in libraries]
    fastest = max((speed for speed in (speed_of(entry, amount, unit) for entry in entries) if speed is not None), default=None)
    lines.append(f"| {title} | " + " | ".join(cell(entry, amount, unit, fastest) for entry in entries) + " |")
  return "\n".join(lines) + "\n"


def history_table(scenario, results, versions):
  unit = SCENARIOS[scenario]["unit"]
  lines = [f"| {unit} | " + " | ".join(version["version"] for version in versions) + " |",
           "|---|" + "---:|" * len(versions)]
  for benchmark, title, amount in panels_of(scenario, results):
    lines.append(f"| {title} | " + " | ".join(cell(version["results"].get(benchmark), amount, unit) for version in versions) + " |")
  return "\n".join(lines) + "\n"


def failures_text(libraries):
  lines = []
  for library in libraries:
    for benchmark, result in library["results"].items():
      if "failed" in result:
        lines.append(f"- {library['name']} {library['version']}, `{benchmark}`: `{result['failed']}`")
  if not lines:
    return "Every library gave the correct result everywhere.\n"
  return "These gave a wrong result, so their time is not shown:\n\n" + "\n".join(lines) + "\n"


def create_page(results, libraries, versions):
  environment = results["environment"]
  others = ", ".join(f"{library['name']} {library['version']}" for library in libraries[1:])
  page = [
    "<!-- Created by benchmarks/make_report.py, do not edit. -->",
    "# Benchmarks\n",
    f"TinyJSON {results['tinyjson-version']} against {others}.\n",
    "There is no overall winner on this page: look at the scenario that is closest to what you do.",
    "TinyJSON is not the fastest library, and we show the results where it is last.\n",
    f"Measured on {results['date']}, {environment['cpu']}, {environment['operating-system']}, {environment['compiler']}. "
    "Your numbers will be different, [run it yourself](benchmarks/README.md).\n",
    "- [Compared with other libraries](#compared-with-other-libraries)",
    "- [TinyJSON over time](#tinyjson-over-time)",
    "- [How it is measured](#how-it-is-measured)\n",
    "## Compared with other libraries\n",
    "In the tables the fastest is in bold, and (2.0x) means that it takes twice as long as the fastest. "
    f"A ~ means that the 3 fastest rounds were more than {NOISE:.0%} apart, so do not read too much into a small difference.\n",
  ]
  for scenario, details in SCENARIOS.items():
    page += [f"### {details['title']}\n", details["text"] + "\n",
             picture(scenario, f"Bar chart of the {details['title'].lower()} speed of each library, the values are in the table below"),
             comparison_table(scenario, results, libraries)]
  page += ["## TinyJSON over time\n",
           "All the versions were built and measured again at the same time, on the same computer.\n"]
  for scenario, details in SCENARIOS.items():
    page += [f"### {details['title']}, by version\n",
             picture(f"{scenario}-history", f"Line chart of the {details['title'].lower()} speed of each TinyJSON version, "
                     "the values are in the table below"),
             history_table(scenario, results, versions)]
  page += [
    "## How it is measured\n",
    "- **Correct first.** What each library reads, writes and creates is compared with the Python `json` module before "
    "it is measured, (numbers must agree to 9 digits).",
    f"- **Same conditions.** Same compiler and options, one thread, and the fastest of {results['rounds']} rounds, "
    "as other applications can only make a round slower. Each round runs all the libraries in a different order.",
    "- **Default options.** RapidJSON for example has faster (SSE) and more accurate options that are not used.",
    "- **MB/s** is always for the size of the original file, even when writing, so writing more white space does not look faster.",
    "- **n/a** means that the library cannot do it: simdjson documents are read only.\n",
    "The libraries do not all do the same work:\n",
    "- **simdjson** uses its DOM API and keeps its memory between two files, as its documentation recommends. "
    "The others allocate and free everything each time. It also has a faster On-Demand API, which does not create a document.",
    "- **nlohmann/json** sorts the keys, and checks that the text is valid UTF-8 when writing.",
    "- **TinyJSON** also keeps an index of the keys, which makes reading slower and lookups in big objects faster. "
    "RapidJSON, simdjson and yyjson look at the keys one by one.",
    "- **TinyJSON** copies nested values when building, and `for` loops and `at()` search from the start of the array "
    "for each item, so visiting a long array is slow.\n",
    "The files: " + ", ".join(f"{title} is {description}" for title, description in DATASETS.values()) + ".\n",
    "### Results that are not correct\n",
    failures_text(versions + libraries[1:]),
  ]
  return "\n".join(page)


def create_report(results_path, output_directory):
  results = json.loads(Path(results_path).read_text(encoding="utf-8"))
  all_libraries = list(results["libraries"].values())
  versions = [library for library in all_libraries if library["name"] == "TinyJSON"]
  libraries = [versions[-1]] + [library for library in all_libraries if library["name"] != "TinyJSON"]
  charts = Path(output_directory) / "benchmarks" / "charts"
  charts.mkdir(parents=True, exist_ok=True)
  for scenario in SCENARIOS:
    for name, theme in THEMES.items():
      (charts / f"{scenario}-{name}.svg").write_text(
        comparison_chart(scenario, results, libraries, theme), encoding="utf-8", newline="\n")
      (charts / f"{scenario}-history-{name}.svg").write_text(
        history_chart(scenario, results, versions, theme), encoding="utf-8", newline="\n")
  page = Path(output_directory) / "BENCHMARKS.md"
  page.write_text(create_page(results, libraries, versions), encoding="utf-8", newline="\n")
  print(f"Created {page}")


def version_key(path):
  return [int(number) for number in path.stem.split(".")]


def main():
  if len(sys.argv) > 1:
    results_path = Path(sys.argv[1])
  else:
    saved = sorted((HERE / "results").glob("*.json"), key=version_key)
    if not saved:
      sys.exit("There are no results, please run run_benchmarks.py first.")
    results_path = saved[-1]
  create_report(results_path, ROOT)
  return 0


if __name__ == "__main__":
  sys.exit(main())
