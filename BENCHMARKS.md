<!-- Created by benchmarks/make_report.py, do not edit. -->
# Benchmarks

TinyJSON 0.2.13 against nlohmann/json 3.12.0, RapidJSON 297637bc, simdjson 5.5.0, yyjson 0.13.0.

There is no overall winner on this page: look at the scenario that is closest to what you do.
TinyJSON is not the fastest library, and we show the results where it is last.

Measured on 2026-12-23, AMD Ryzen 5 5600G with Radeon Graphics, Windows 11, MSVC 19.44.35230.0, Release. Your numbers will be different, [run it yourself](benchmarks/README.md).

- [Compared with other libraries](#compared-with-other-libraries)
- [TinyJSON over time](#tinyjson-over-time)
- [How it is measured](#how-it-is-measured)

## Compared with other libraries

In the tables the fastest is in bold, and (2.0x) means that it takes twice as long as the fastest. A ~ means that the 3 fastest rounds were more than 5% apart, so do not read too much into a small difference.

### Read

Parse the text into a document, then free it.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read-dark.svg">
  <img alt="Bar chart of the read speed of each library, the values are in the table below" src="benchmarks/charts/read-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 97.1 (16.3x) | 71.5 (22.1x) | 270 (5.9x) | **1,584** | 971 (1.6x) |
| Medium, 8 KB | 65.4 (28.8x) | 64.9 (29.0x) | 413 (4.6x) | 1,438 (1.3x) | **1,882** |
| Twitter, 632 KB | 132 (24.6x) | 103 (31.6x) | 454 (7.2x) | **3,252** | 2,507 (1.3x) |
| CITM catalog, 1.7 MB | 183 (18.8x) | 126 (27.3x) | 641 ~ (5.4x) | **3,453** | 1,611 ~ (2.1x) |
| Canada, 2.3 MB | 57.9 (17.3x) | 50.5 (19.8x) | 571 ~ (1.7x) | **999** | 822 (1.2x) |
| Large, 25.9 MB | 63.3 (26.2x) | 63.5 (26.1x) | 382 (4.3x) | **1,655** | 843 (2.0x) |

### Read and use

Parse the text, visit every key and value once, then free the document.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-dark.svg">
  <img alt="Bar chart of the read and use speed of each library, the values are in the table below" src="benchmarks/charts/read_and_use-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 87.1 (11.4x) | 65 (15.2x) | 256 (3.9x) | **990** | 753 (1.3x) |
| Medium, 8 KB | 68.7 (17.7x) | 58.8 (20.6x) | 359 (3.4x) | 862 (1.4x) | **1,214** |
| Twitter, 632 KB | 125 (17.7x) | 97.6 (22.8x) | 435 (5.1x) | **2,220** | 1,860 ~ (1.2x) |
| CITM catalog, 1.7 MB | 178 (12.8x) | 119 (19.1x) | 614 ~ (3.7x) | **2,278** | 1,267 (1.8x) |
| Canada, 2.3 MB | 51.7 (14.0x) | 49.1 (14.7x) | 533 ~ (1.4x) | 498 (1.5x) | **724** |
| Large, 25.9 MB | 55.1 (20.5x) | 54.8 (20.6x) | 354 (3.2x) | **1,131** | 740 (1.5x) |

### Write, minified

Write a document as text without any white space.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-dark.svg">
  <img alt="Bar chart of the write, minified speed of each library, the values are in the table below" src="benchmarks/charts/write_minified-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 623 ~ (3.0x) | 264 (7.2x) | 495 (3.8x) | 800 (2.4x) | **1,898** |
| Medium, 8 KB | 458 (4.1x) | 276 (6.8x) | 524 (3.6x) | 872 (2.1x) | **1,865** |
| Twitter, 632 KB | 869 (4.7x) | 392 (10.5x) | 1,043 (3.9x) | 1,370 (3.0x) | **4,102** |
| CITM catalog, 1.7 MB | 1,596 (3.3x) | 1,153 (4.6x) | 2,393 (2.2x) | 2,641 (2.0x) | **5,259** |
| Canada, 2.3 MB | 212 (3.6x) | 209 (3.7x) | 268 (2.9x) | 535 (1.4x) | **766** |
| Large, 25.9 MB | 176 (7.1x) | 142 (8.9x) | 446 (2.8x) | 559 (2.3x) | **1,258** |

### Write, indented

Write a document as text, indented by 2 spaces.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-dark.svg">
  <img alt="Bar chart of the write, indented speed of each library, the values are in the table below" src="benchmarks/charts/write_indented-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 502 ~ (3.3x) | 225 (7.5x) | 375 (4.5x) | 613 (2.7x) | **1,680** |
| Medium, 8 KB | 329 (4.6x) | 233 (6.4x) | 402 (3.7x) | 716 (2.1x) | **1,505** |
| Twitter, 632 KB | 574 (5.7x) | 338 (9.7x) | 814 (4.0x) | 1,184 (2.8x) | **3,287** |
| CITM catalog, 1.7 MB | 621 (5.2x) | 800 (4.0x) | 1,346 (2.4x) | 1,257 (2.5x) | **3,201** |
| Canada, 2.3 MB | 117 (4.8x) | 140 (4.1x) | 198 (2.9x) | 269 (2.1x) | **566** |
| Large, 25.9 MB | 157 (7.0x) | 127 (8.7x) | 348 (3.2x) | 539 ~ (2.1x) | **1,106** |

### Build

Create a list of records in code, then free it. Each record has 5 properties and a nested array.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-dark.svg">
  <img alt="Bar chart of the build speed of each library, the values are in the table below" src="benchmarks/charts/build-light.svg">
</picture>

| records/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 records | 1.23M (14.2x) | 1.09M (16.0x) | 9.54M (1.8x) | n/a | **17.5M** |
| 1,000 records | 1.18M (19.6x) | 1.15M (20.0x) | 10.2M (2.3x) | n/a | **23.1M ~** |

### Lookup

Find a value by its key in an object that is already parsed.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-dark.svg">
  <img alt="Bar chart of the lookup speed of each library, the values are in the table below" src="benchmarks/charts/lookup-light.svg">
</picture>

| lookups/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 keys | **83.6M** | 41.6M (2.0x) | 40.3M (2.1x) | 45.3M (1.8x) | 48.3M (1.7x) |
| 1,000 keys | **45.1M** | 11.7M (3.8x) | 551K (81.9x) | 623K (72.4x) | 618K (73.0x) |

## TinyJSON over time

All the versions were built and measured again at the same time, on the same computer.

### Read, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read-history-dark.svg">
  <img alt="Line chart of the read speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 71.7 | 71.6 | 71.7 | 72.3 | 95.7 | 97.1 |
| Medium, 8 KB | 42.5 | 47.4 ~ | 43.2 ~ | 44.8 ~ | 75.8 | 65.4 |
| Twitter, 632 KB | 101 | 98.9 | 101 ~ | 108 | 124 ~ | 132 |
| CITM catalog, 1.7 MB | 113 ~ | 112 | 111 ~ | 115 ~ | 179 ~ | 183 |
| Canada, 2.3 MB | 45.1 | 45 | 51.1 | 52.4 | 57 | 57.9 |
| Large, 25.9 MB | 40.5 | 40.9 | 41.5 | 41.4 | 63 | 63.3 |

### Read and use, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-history-dark.svg">
  <img alt="Line chart of the read and use speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read_and_use-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 62.2 | 62.4 | 62.4 | 62.2 | 84.3 | 87.1 |
| Medium, 8 KB | 47.6 | 46.7 | 47.5 | 47.5 | 64.4 | 68.7 |
| Twitter, 632 KB | 88.1 | 91.2 | 90.8 | 92.2 | 112 ~ | 125 |
| CITM catalog, 1.7 MB | 102 | 105 ~ | 93 ~ | 102 ~ | 166 ~ | 178 |
| Canada, 2.3 MB | 6.7 | 6.02 | 6.93 | 6.15 | 6.28 | 51.7 |
| Large, 25.9 MB | 3.01 | 2.66 ~ | 3.05 ~ | 2.65 | 2.99 | 55.1 |

### Write, minified, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-history-dark.svg">
  <img alt="Line chart of the write, minified speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_minified-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 355 | 347 | 345 | 358 | 650 ~ | 623 ~ |
| Medium, 8 KB | 388 | 386 | 386 | 405 ~ | 493 ~ | 458 |
| Twitter, 632 KB | 567 | 563 | 594 | 606 | 900 | 869 |
| CITM catalog, 1.7 MB | 663 ~ | 723 ~ | 703 ~ | 848 ~ | 1,577 | 1,596 |
| Canada, 2.3 MB | 151 | 154 | 165 | 165 | 195 ~ | 212 |
| Large, 25.9 MB | 92 | 92.7 | 99.7 | 100 | 178 | 176 |

### Write, indented, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-history-dark.svg">
  <img alt="Line chart of the write, indented speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_indented-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 285 | 284 | 283 | 285 | 504 | 502 ~ |
| Medium, 8 KB | 284 | 287 | 292 | 286 | 339 | 329 |
| Twitter, 632 KB | 491 | 486 | 504 ~ | 493 | 587 | 574 |
| CITM catalog, 1.7 MB | 355 ~ | 392 ~ | 331 ~ | 392 ~ | 596 ~ | 621 |
| Canada, 2.3 MB | 76.1 | 76.1 | 83.6 | 82.6 | 109 | 117 |
| Large, 25.9 MB | 87.7 | 88 | 93.4 | 94.1 | 161 | 157 |

### Build, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-history-dark.svg">
  <img alt="Line chart of the build speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/build-history-light.svg">
</picture>

| records/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| 10 records | 286K | 290K | 286K | 292K | 437K | 1.23M |
| 1,000 records | 264K | 279K | 276K | 281K | 420K | 1.18M |

### Lookup, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-history-dark.svg">
  <img alt="Line chart of the lookup speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/lookup-history-light.svg">
</picture>

| lookups/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| 10 keys | 13.3M | 13.4M | 13.3M | 13.3M | 82.2M | 83.6M |
| 1,000 keys | 7.41M | 7.31M | 7.38M | 7.46M | 44.9M | 45.1M |

## How it is measured

- **Correct first.** What each library reads, writes and creates is compared with the Python `json` module before it is measured, (numbers must agree to 9 digits).
- **Same conditions.** Same compiler and options, one thread, and the fastest of 10 rounds, as other applications can only make a round slower. Each round runs all the libraries in a different order.
- **Default options.** RapidJSON for example has faster (SSE) and more accurate options that are not used.
- **MB/s** is always for the size of the original file, even when writing, so writing more white space does not look faster.
- **n/a** means that the library cannot do it: simdjson documents are read only.

The libraries do not all do the same work:

- **simdjson** uses its DOM API and keeps its memory between two files, as its documentation recommends. The others allocate and free everything each time. It also has a faster On-Demand API, which does not create a document.
- **nlohmann/json** sorts the keys, and checks that the text is valid UTF-8 when writing.
- **TinyJSON** also keeps an index of the keys, which makes reading slower and lookups in big objects faster. RapidJSON, simdjson and yyjson look at the keys one by one.
- **TinyJSON** moves nested values into their parent when building, since 0.2.13. Older versions can only copy them.

The files: Small is a configuration file, Medium is an API reply, Twitter is text and Unicode, CITM catalog is many objects and keys, Canada is nearly all decimal numbers, Large is a long list of records.

### Results that are not correct

Every library gave the correct result everywhere.
