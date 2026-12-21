# Licensed to Florent Guelfucci under one or more agreements.
# Florent Guelfucci licenses this file to you under the MIT license.
# See the LICENSE file in the project root for more information.
"""Build and run the benchmarks, verify the libraries, save the results and create the report.

  python benchmarks/run_benchmarks.py          everything, then the report
  python benchmarks/run_benchmarks.py --quick  check that it all works, nothing is published

Only the python standard library is needed.
"""
import argparse
import datetime
import hashlib
import io
import json
import math
import os
import platform
import random
import re
import shutil
import subprocess
import sys
import tarfile
import urllib.request
import zlib
from pathlib import Path

import make_report

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
WORK = ROOT / "build" / "benchmarks"

VISUAL_STUDIO_CMAKE = Path(
  r"C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions"
  r"\Microsoft\CMake\CMake\bin\cmake.exe")

# The other libraries, the key is the name of the executable, (bench_xyz).
# The repository is used to find the version in the CMakeLists.txt
LIBRARIES = {
  "nlohmann": {"name": "nlohmann/json", "repository": "nlohmann/json"},
  "rapidjson": {"name": "RapidJSON", "repository": "Tencent/rapidjson"},
  "simdjson": {"name": "simdjson", "repository": "simdjson/simdjson"},
  "yyjson": {"name": "yyjson", "repository": "ibireme/yyjson"},
}

DATA_URL = ("https://raw.githubusercontent.com/miloyip/nativejson-benchmark/"
            "478d5727c2a4048e835a29c65adecc7d795360d5/data/")

# The files we download, they are always verified.
DOWNLOADS = {
  "twitter": "a08b769f32b95f426cbc3abafcec65c1a19d3eb544d4ddf320eae142c99efc5d",
  "citm_catalog": "a73e7a883f6ea8de113dff59702975e60119b4b58d451d518a929f31c92e2059",
  "canada": "f83b3b354030d5dd58740c68ac4fecef64cb730a0d12a90362a7f23077f50d78",
}

DATASETS = ["small", "medium", "twitter", "citm_catalog", "canada", "large"]
LARGE_NUMBER_OF_RECORDS = 80000

# Must be the same as in src/runner.h
LOOKUP_SIZES = [10, 1000]
BUILD_SIZES = [10, 1000]

ROUNDS = 10
MINIMUM_TIME = "0.1s"
RELATIVE_TOLERANCE = 1e-9


def find_cmake():
  found = shutil.which("cmake")
  if found:
    return found
  if VISUAL_STUDIO_CMAKE.exists():
    return str(VISUAL_STUDIO_CMAKE)
  sys.exit("Could not find CMake, please add it to your PATH.")


# ---------------------------------------------------------------- the data
def create_large():
  """The same random seed always gives the same file."""
  generator = random.Random(20240607)
  words = ("alpha bravo charlie delta echo foxtrot golf hotel india juliet kilo lima mike "
           "november oscar papa quebec romeo sierra tango caf\u00e9 na\u00efve \u6771\u4eac").split()
  records = []
  for index in range(LARGE_NUMBER_OF_RECORDS):
    records.append({
      "id": index,
      "name": " ".join(words[int(generator.random() * len(words))] for _ in range(3)),
      "email": f"user{index}@example.com",
      "active": generator.random() < 0.5,
      "balance": round(generator.random() * 100000, 2),
      "manager": None if generator.random() < 0.3 else int(generator.random() * LARGE_NUMBER_OF_RECORDS),
      "address": {
        "street": f"{int(generator.random() * 999)} {words[int(generator.random() * len(words))]} street",
        "latitude": round(generator.random() * 180 - 90, 6),
        "longitude": round(generator.random() * 360 - 180, 6),
      },
      "notes": " ".join(words[int(generator.random() * len(words))] for _ in range(12)) + '\n"quoted"',
    })
  return json.dumps(records, ensure_ascii=False).encode("utf-8")


def prepare_data():
  directory = WORK / "data"
  directory.mkdir(parents=True, exist_ok=True)
  files = {}
  for name in DATASETS:
    if name in DOWNLOADS:
      path = directory / f"{name}.json"
      if not path.exists() or hashlib.sha256(path.read_bytes()).hexdigest() != DOWNLOADS[name]:
        print(f"Downloading {name}.json")
        with urllib.request.urlopen(DATA_URL + f"{name}.json", timeout=60) as response:
          content = response.read()
        if hashlib.sha256(content).hexdigest() != DOWNLOADS[name]:
          sys.exit(f"{name}.json is not the file we expected, it was not used.")
        path.write_bytes(content)
    elif name == "large":
      path = directory / "large.json"
      path.write_bytes(create_large())
    else:
      path = HERE / "data" / f"{name}.json"
    files[name] = path
  return files


# ---------------------------------------------------------------- the build
def read_version(source):
  match = re.search(r'TJ_VERSION_STRING\[\]\s*=\s*"([^"]+)"', source)
  return match.group(1) if match else None


def extract_versions(versions):
  """Get the code of each version, the working directory is never changed."""
  directories = {}
  for version, reference in versions.items():
    directory = WORK / "sources" / version
    marker = directory / "reference.txt"
    if not marker.exists() or marker.read_text() != reference:
      archive = subprocess.run(["git", "-C", str(ROOT), "archive", reference, "src"],
                               check=True, capture_output=True).stdout
      directory.mkdir(parents=True, exist_ok=True)
      with tarfile.open(fileobj=io.BytesIO(archive)) as tar:
        tar.extractall(directory, filter="data")
      marker.write_text(reference)
    found = read_version((directory / "src" / "TinyJSON.h").read_text(encoding="utf-8-sig"))
    if found != version:
      sys.exit(f"versions.json says {reference} is version {version}, but the code says {found}.")
    directories[version] = directory
  return directories


def build(cmake, directories):
  build_directory = WORK / "build"
  versions = ";".join(f"{version}={directory.as_posix()}" for version, directory in directories.items())
  subprocess.run([cmake, "-S", str(HERE), "-B", str(build_directory), f"-DTINYJSON_VERSIONS={versions}"], check=True)
  subprocess.run([cmake, "--build", str(build_directory), "--config", "Release", "--parallel"], check=True)
  return build_directory


def find_executable(build_directory, name):
  suffix = ".exe" if os.name == "nt" else ""
  return build_directory / "bin" / f"{name}{suffix}"


def library_versions():
  """Get the versions from the CMakeLists.txt, so they are only in one place."""
  content = (HERE / "CMakeLists.txt").read_text(encoding="utf-8")
  versions = {}
  for key, library in LIBRARIES.items():
    match = re.search(re.escape(library["repository"]) + r"\.git\s+GIT_TAG\s+(\S+)", content)
    tag = match.group(1)
    versions[key] = tag[:8] if len(tag) == 40 else tag.lstrip("v")
  return versions


# ---------------------------------------------------------------- the verification
def add_statistics(value, result):
  if isinstance(value, dict):
    result["objects"] += 1
    for key, item in value.items():
      result["keys"] += 1
      add_text(key, result)
      add_statistics(item, result)
  elif isinstance(value, list):
    result["arrays"] += 1
    for item in value:
      add_statistics(item, result)
  elif isinstance(value, str):
    result["strings"] += 1
    add_text(value, result)
  elif value is True:
    result["trues"] += 1
  elif value is False:
    result["falses"] += 1
  elif value is None:
    result["nulls"] += 1
  else:
    result["numbers"] += 1
    result["number-sum"] += float(value)


def add_text(text, result):
  data = text.encode("utf-8")
  result["text-bytes"] += len(data)
  result["text-checksum"] += zlib.crc32(data)


def get_statistics(value):
  names = ("objects arrays keys strings numbers trues falses nulls text-bytes text-checksum number-sum").split()
  result = dict.fromkeys(names, 0)
  add_statistics(value, result)
  return result


def find_difference(expected, actual, path="$"):
  """Return the first difference between the two values, or None if they are the same."""
  if isinstance(expected, bool) or isinstance(actual, bool) or expected is None or isinstance(expected, str):
    return None if expected is actual or (type(expected) is type(actual) and expected == actual) \
      else f"{path}: expected {expected!r} but got {actual!r}"
  if isinstance(expected, (int, float)):
    if isinstance(actual, (int, float)) and math.isclose(expected, actual, rel_tol=RELATIVE_TOLERANCE):
      return None
    return f"{path}: expected {expected!r} but got {actual!r}"
  if type(expected) is not type(actual) or len(expected) != len(actual):
    return f"{path}: not the same type or size"
  if isinstance(expected, dict):
    if expected.keys() != actual.keys():
      return f"{path}: not the same keys"
    pairs = ((expected[key], actual[key], f"{path}.{key}") for key in expected)
  else:
    pairs = ((left, right, f"{path}[{index}]") for index, (left, right) in enumerate(zip(expected, actual)))
  for left, right, child in pairs:
    difference = find_difference(left, right, child)
    if difference:
      return difference
  return None


def check_file(path, expected):
  try:
    actual = json.loads(path.read_bytes().decode("utf-8"))
  except (OSError, ValueError) as error:
    return f"not valid JSON: {error}"
  return find_difference(expected, actual)


def expected_build(number_of_records):
  return [{"id": index, "name": "A record with a name", "score": 1.5, "active": index % 2 == 0,
           "tags": ["red", "green", "blue"]} for index in range(number_of_records)]


def verify(executable, files, references):
  """Return the benchmarks that failed and why, those will never be published as a time."""
  directory = WORK / "verify" / executable.stem
  shutil.rmtree(directory, ignore_errors=True)
  directory.mkdir(parents=True)
  process = subprocess.run([str(executable), f"--verify={directory}"] +
                           [f"{name}={path}" for name, path in files.items()], capture_output=True, text=True)
  failures = {}
  if process.returncode != 0:
    print(f"  the verification stopped with {process.returncode}: {process.stderr.strip()}")

  for name in files:
    difference = check_file(directory / f"{name}.statistics.json", references[name]["statistics"])
    if difference:
      failures[f"read/{name}"] = difference
      failures[f"read_and_use/{name}"] = difference
    for scenario in ("write_minified", "write_indented"):
      difference = check_file(directory / f"{name}.{scenario}.json", references[name]["value"])
      if difference:
        failures[f"{scenario}/{name}"] = difference
  for size in LOOKUP_SIZES:
    difference = check_file(directory / f"lookup.{size}.json", size * (size - 1) // 2)
    if difference:
      failures[f"lookup/{size}"] = difference
  if not executable.stem.startswith("bench_simdjson"):
    for size in BUILD_SIZES:
      difference = check_file(directory / f"build.{size}.json", expected_build(size))
      if difference:
        failures[f"build/{size}"] = difference
  for benchmark, reason in failures.items():
    print(f"  FAILED {benchmark}: {reason}")
  shutil.rmtree(directory, ignore_errors=True)
  return failures


# ---------------------------------------------------------------- the measures
def run_once(executable, files, minimum_time):
  output = WORK / "output.json"
  # a higher priority so that we are less likely to be interrupted by other applications.
  flags = subprocess.HIGH_PRIORITY_CLASS if os.name == "nt" else 0
  subprocess.run([str(executable), f"--benchmark_min_time={minimum_time}", f"--benchmark_out={output}",
                  "--benchmark_out_format=json"] + [f"{name}={path}" for name, path in files.items()],
                 check=True, stdout=subprocess.DEVNULL, creationflags=flags)
  # We only keep the times, google benchmark also saves the name of the computer and the path.
  units = {"ns": 1, "us": 1e3, "ms": 1e6, "s": 1e9}
  content = json.loads(output.read_text(encoding="utf-8"))
  output.unlink()
  return {item["name"].replace("/real_time", ""): item["real_time"] * units[item["time_unit"]]
          for item in content["benchmarks"]}


def measure(executables, files, rounds, minimum_time):
  """Every round runs all the libraries, in a different order.
  If the computer slows down for a while then it does so for everybody."""
  times = {key: {} for key in executables}
  for current in range(rounds):
    keys = list(executables)
    random.Random(current).shuffle(keys)
    for key in keys:
      print(f"Round {current + 1}/{rounds}: {key}", flush=True)
      for name, value in run_once(executables[key], files, minimum_time).items():
        times[key].setdefault(name, []).append(value)
  return times


def summarise(times, failures):
  """Keep the fastest round: other applications can only make a round slower, never faster.
  The variation is between the 3 fastest rounds, if they do not agree then we cannot trust the fastest."""
  result = {}
  for name in sorted(set(times) | set(failures)):
    if name in failures:
      result[name] = {"failed": failures[name]}
      continue
    values = times[name]
    fastest = sorted(values)[:3]
    result[name] = {"fastest-nanoseconds": fastest[0], "variation": round(fastest[-1] / fastest[0] - 1, 4),
                    "nanoseconds": values}
  return result


# ---------------------------------------------------------------- the environment
def cpu_name():
  if os.name == "nt":
    import winreg
    with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, r"HARDWARE\DESCRIPTION\System\CentralProcessor\0") as key:
      return winreg.QueryValueEx(key, "ProcessorNameString")[0].strip()
  cpu_information = Path("/proc/cpuinfo")
  if cpu_information.exists():
    match = re.search(r"model name\s*:\s*(.+)", cpu_information.read_text())
    if match:
      return match.group(1)
  return platform.processor() or platform.machine()


def compiler_name(build_directory):
  for path in (build_directory / "CMakeFiles").glob("*/CMakeCXXCompiler.cmake"):
    content = path.read_text(encoding="utf-8")
    name = re.search(r'CMAKE_CXX_COMPILER_ID "([^"]*)"', content).group(1)
    version = re.search(r'CMAKE_CXX_COMPILER_VERSION "([^"]*)"', content).group(1)
    return f"{name} {version}, Release"
  return "unknown"


def main():
  parser = argparse.ArgumentParser(description="Benchmark TinyJSON against other JSON libraries.")
  parser.add_argument("--quick", action="store_true",
                      help="check that everything works, the times are not accurate and are not published")
  arguments = parser.parse_args()

  versions = json.loads((HERE / "versions.json").read_text(encoding="utf-8"))
  latest = list(versions)[-1]
  if arguments.quick:
    versions = {latest: versions[latest]}

  files = prepare_data()
  build_directory = build(find_cmake(), extract_versions(versions))
  executables = {f"tinyjson-{version}": find_executable(build_directory, f"bench_tinyjson_{version}")
                 for version in versions}
  executables.update({key: find_executable(build_directory, f"bench_{key}") for key in LIBRARIES})

  references = {}
  for name, path in files.items():
    value = json.loads(path.read_bytes().decode("utf-8"))
    references[name] = {"value": value, "statistics": get_statistics(value)}
  failures = {}
  for key, executable in executables.items():
    print(f"Verifying {key}", flush=True)
    failures[key] = verify(executable, files, references)
  data_sizes = {name: path.stat().st_size for name, path in files.items()}
  del references

  rounds = 1 if arguments.quick else ROUNDS
  times = measure(executables, files, rounds, "0.01s" if arguments.quick else MINIMUM_TIME)

  numbers = library_versions()
  names = {f"tinyjson-{version}": {"name": "TinyJSON", "version": version} for version in versions}
  names.update({key: {"name": library["name"], "version": numbers[key]} for key, library in LIBRARIES.items()})
  results = {
    "tinyjson-version": latest,
    "date": datetime.date.today().isoformat(),
    "environment": {
      "cpu": cpu_name(),
      "operating-system": f"{platform.system()} {platform.release()}",
      "compiler": compiler_name(build_directory),
    },
    "rounds": rounds,
    "data-sizes": data_sizes,
    "libraries": {key: {**names[key], "results": summarise(times[key], failures[key])} for key in executables},
  }

  output = WORK / "quick.json" if arguments.quick else HERE / "results" / f"{latest}.json"
  output.parent.mkdir(parents=True, exist_ok=True)
  output.write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8", newline="\n")
  print(f"Saved {output}")
  if arguments.quick:
    make_report.create_report(output, WORK / "quick")
  else:
    make_report.create_report(output, ROOT)
  return 0


if __name__ == "__main__":
  sys.exit(main())
