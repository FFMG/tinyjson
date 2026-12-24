# TinyJSON benchmarks

Compares TinyJSON with other JSON libraries, and with its own older versions. The results are in [BENCHMARKS.md](../BENCHMARKS.md).

This is a separate project: you do not need it, or the other libraries, to use TinyJSON.

## Run it

You need Python 3.12 or later, CMake 3.28 or later, git and a C++17 compiler. There are no Python packages to install.

```bash
# Check that everything works, the times are not accurate and nothing is published.
python benchmarks/run_benchmarks.py --quick

# The real thing, it updates BENCHMARKS.md, the charts and the saved results.
python benchmarks/run_benchmarks.py

# Only create the page and charts again, from the saved results.
python benchmarks/make_report.py
```

The first run downloads the other libraries and three test files. Everything is created in `build/benchmarks`.

Close other applications before the real run. We keep the fastest of 10 rounds. Results where the 3 fastest rounds are more than 5% apart have a `~` next to them: if there are many, run it again.

## When there is a new release

1. Commit the release.
2. Add the version and its commit at the end of `versions.json`. The last version is the one compared with the other libraries.
3. Run `python benchmarks/run_benchmarks.py`.
4. Check the results, then commit `BENCHMARKS.md`, `charts` and `results`.

All the versions are built and measured again each time. Old times are never reused, otherwise a new computer or compiler would look like progress.

To try something before a release, add its commit to `versions.json` on your own computer. The name must be the same as `TJ_VERSION_STRING` in that commit.

## Add a library

1. Add it to `CMakeLists.txt`, with a fixed version.
2. Create `src/adapter_xyz.cpp`, the functions it needs are listed in `src/runner.h`.
3. Add it to `LIBRARIES` in `run_benchmarks.py`.

Use the library the way its own documentation recommends, and add anything the reader should know to "How it is measured" in `make_report.py`.

## Add a file

Add it to the `data` directory and to `DATASETS`, in both `run_benchmarks.py` and `make_report.py`.

## How we know the results are correct

Before anything is measured, `run_benchmarks.py` compares what each library read, wrote and created with the Python `json` module. If it is wrong then the page says "failed" and why, it never shows a time.
