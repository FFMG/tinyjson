<!-- Created by benchmarks/make_report.py, do not edit. -->
# Benchmarks

TinyJSON 0.2.13 against nlohmann/json 3.12.0, RapidJSON 297637bc, simdjson 5.5.0, yyjson 0.13.0.

There is no overall winner on this page: look at the scenario that is closest to what you do.
TinyJSON is not the fastest library, and we show the results where it is last.

Measured on 2026-12-22, AMD Ryzen 5 5600G with Radeon Graphics, Windows 11, MSVC 19.44.35230.0, Release. Your numbers will be different, [run it yourself](benchmarks/README.md).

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
| Small, 229 bytes | 97.5 ~ (16.2x) | 70.5 (22.4x) | 269 (5.9x) | **1,579 ~** | 963 (1.6x) |
| Medium, 8 KB | 71.7 ~ (26.4x) | 63.9 (29.6x) | 410 (4.6x) | 1,365 ~ (1.4x) | **1,892** |
| Twitter, 632 KB | 125 ~ (25.7x) | 100 ~ (32.1x) | 439 (7.3x) | **3,216** | 1,569 ~ (2.0x) |
| CITM catalog, 1.7 MB | 167 ~ (20.4x) | 125 (27.3x) | 606 (5.6x) | **3,404** | 1,396 ~ (2.4x) |
| Canada, 2.3 MB | 57.1 (17.3x) | 49.5 ~ (20.0x) | 540 ~ (1.8x) | **991** | 814 (1.2x) |
| Large, 25.9 MB | 58.1 ~ (28.0x) | 62.5 (26.0x) | 371 (4.4x) | **1,626** | 833 (2.0x) |

### Read and use

Parse the text, visit every key and value once, then free the document.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-dark.svg">
  <img alt="Bar chart of the read and use speed of each library, the values are in the table below" src="benchmarks/charts/read_and_use-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 87.1 (11.2x) | 64 (15.3x) | 250 (3.9x) | **978** | 753 (1.3x) |
| Medium, 8 KB | 68.5 ~ (17.7x) | 57.4 (21.1x) | 357 ~ (3.4x) | 850 (1.4x) | **1,208** |
| Twitter, 632 KB | 117 (18.7x) | 96.8 ~ (22.6x) | 410 (5.3x) | **2,191** | 1,337 (1.6x) |
| CITM catalog, 1.7 MB | 164 ~ (13.7x) | 118 (19.0x) | 567 (4.0x) | **2,242** | 1,242 (1.8x) |
| Canada, 2.3 MB | 49 (14.4x) | 47.4 ~ (14.9x) | 474 (1.5x) | 497 (1.4x) | **707** |
| Large, 25.9 MB | 52.2 (21.2x) | 54.3 (20.3x) | 341 ~ (3.2x) | **1,105** | 736 (1.5x) |

### Write, minified

Write a document as text without any white space.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-dark.svg">
  <img alt="Bar chart of the write, minified speed of each library, the values are in the table below" src="benchmarks/charts/write_minified-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 610 ~ (3.1x) | 266 (7.1x) | 488 (3.9x) | 797 (2.4x) | **1,900** |
| Medium, 8 KB | 464 ~ (3.9x) | 271 (6.8x) | 522 ~ (3.5x) | 861 (2.1x) | **1,832** |
| Twitter, 632 KB | 853 (4.4x) | 375 (10.0x) | 1,008 ~ (3.7x) | 1,358 ~ (2.8x) | **3,751 ~** |
| CITM catalog, 1.7 MB | 1,599 ~ (2.8x) | 1,129 ~ (4.0x) | 2,410 ~ (1.9x) | 2,500 ~ (1.8x) | **4,470 ~** |
| Canada, 2.3 MB | 212 ~ (3.6x) | 216 ~ (3.5x) | 268 (2.8x) | 530 (1.4x) | **756** |
| Large, 25.9 MB | 169 (7.5x) | 143 ~ (8.8x) | 440 (2.9x) | 549 ~ (2.3x) | **1,257** |

### Write, indented

Write a document as text, indented by 2 spaces.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-dark.svg">
  <img alt="Bar chart of the write, indented speed of each library, the values are in the table below" src="benchmarks/charts/write_indented-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 505 (3.3x) | 223 (7.5x) | 367 (4.6x) | 610 (2.7x) | **1,668** |
| Medium, 8 KB | 324 (4.6x) | 227 (6.5x) | 395 ~ (3.7x) | 709 (2.1x) | **1,481** |
| Twitter, 632 KB | 536 (5.4x) | 345 ~ (8.4x) | 801 (3.6x) | 1,134 ~ (2.5x) | **2,890** |
| CITM catalog, 1.7 MB | 595 ~ (5.2x) | 796 (3.9x) | 1,278 ~ (2.4x) | 1,242 (2.5x) | **3,118** |
| Canada, 2.3 MB | 115 ~ (4.9x) | 135 (4.2x) | 198 (2.8x) | 266 (2.1x) | **564** |
| Large, 25.9 MB | 153 (7.2x) | 133 ~ (8.3x) | 347 (3.2x) | 554 ~ (2.0x) | **1,097** |

### Build

Create a list of records in code, then free it. Each record has 5 properties and a nested array.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-dark.svg">
  <img alt="Bar chart of the build speed of each library, the values are in the table below" src="benchmarks/charts/build-light.svg">
</picture>

| records/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 records | 429K ~ (40.1x) | 1.07M (16.0x) | 9.39M ~ (1.8x) | n/a | **17.2M ~** |
| 1,000 records | 407K (56.3x) | 1.14M ~ (20.2x) | 9.32M ~ (2.5x) | n/a | **22.9M** |

### Lookup

Find a value by its key in an object that is already parsed.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-dark.svg">
  <img alt="Bar chart of the lookup speed of each library, the values are in the table below" src="benchmarks/charts/lookup-light.svg">
</picture>

| lookups/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 keys | **82.2M ~** | 40.9M (2.0x) | 38.6M ~ (2.1x) | 45M (1.8x) | 48.3M (1.7x) |
| 1,000 keys | **44.2M ~** | 11.7M (3.8x) | 529K (83.5x) | 622K (71.0x) | 570K (77.5x) |

## TinyJSON over time

All the versions were built and measured again at the same time, on the same computer.

### Read, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read-history-dark.svg">
  <img alt="Line chart of the read speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 70.4 | 70.9 | 70.9 | 70.5 | 95.2 | 97.5 ~ |
| Medium, 8 KB | 41.2 | 42.5 ~ | 42.4 ~ | 42.3 ~ | 75.5 ~ | 71.7 ~ |
| Twitter, 632 KB | 98.6 ~ | 93.8 ~ | 92.7 | 102 ~ | 118 ~ | 125 ~ |
| CITM catalog, 1.7 MB | 104 ~ | 104 | 98.1 | 103 ~ | 172 ~ | 167 ~ |
| Canada, 2.3 MB | 44.7 ~ | 43.5 ~ | 50.4 ~ | 52 | 56.8 | 57.1 |
| Large, 25.9 MB | 39.3 | 39.6 ~ | 39.7 ~ | 40.6 | 63.6 ~ | 58.1 ~ |

### Read and use, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-history-dark.svg">
  <img alt="Line chart of the read and use speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read_and_use-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 61.3 | 61.7 | 61.4 | 61.5 | 83.1 | 87.1 |
| Medium, 8 KB | 45.9 ~ | 46.3 ~ | 46.3 | 47.4 ~ | 64.9 ~ | 68.5 ~ |
| Twitter, 632 KB | 86.7 ~ | 85.1 ~ | 80.4 ~ | 85.8 ~ | 103 ~ | 117 |
| CITM catalog, 1.7 MB | 100 ~ | 102 ~ | 97.7 ~ | 100 | 170 ~ | 164 ~ |
| Canada, 2.3 MB | 6.62 | 6 ~ | 6.78 | 6.15 | 6.08 ~ | 49 |
| Large, 25.9 MB | 2.71 ~ | 2.24 ~ | 2.56 ~ | 2.29 | 2.81 ~ | 52.2 |

### Write, minified, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-history-dark.svg">
  <img alt="Line chart of the write, minified speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_minified-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 333 | 334 | 334 | 344 | 607 | 610 ~ |
| Medium, 8 KB | 377 | 370 ~ | 380 | 384 ~ | 477 ~ | 464 ~ |
| Twitter, 632 KB | 561 ~ | 565 ~ | 588 ~ | 563 ~ | 903 ~ | 853 |
| CITM catalog, 1.7 MB | 625 ~ | 601 ~ | 665 ~ | 708 ~ | 1,574 | 1,599 ~ |
| Canada, 2.3 MB | 141 ~ | 148 ~ | 160 ~ | 163 | 186 ~ | 212 ~ |
| Large, 25.9 MB | 88.2 | 91 | 94.7 ~ | 98.4 | 178 ~ | 169 |

### Write, indented, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-history-dark.svg">
  <img alt="Line chart of the write, indented speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_indented-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 270 | 278 ~ | 274 | 279 | 504 ~ | 505 |
| Medium, 8 KB | 277 | 267 ~ | 276 | 273 ~ | 318 | 324 |
| Twitter, 632 KB | 461 ~ | 468 ~ | 490 | 460 ~ | 570 ~ | 536 |
| CITM catalog, 1.7 MB | 356 ~ | 301 ~ | 354 ~ | 371 ~ | 617 ~ | 595 ~ |
| Canada, 2.3 MB | 72.9 ~ | 74.4 ~ | 84.8 ~ | 83.2 ~ | 107 ~ | 115 ~ |
| Large, 25.9 MB | 87.1 ~ | 85.7 | 91.7 ~ | 92.3 | 161 ~ | 153 |

### Build, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-history-dark.svg">
  <img alt="Line chart of the build speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/build-history-light.svg">
</picture>

| records/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| 10 records | 282K | 285K ~ | 275K ~ | 290K ~ | 421K | 429K ~ |
| 1,000 records | 268K ~ | 277K ~ | 260K | 272K | 407K | 407K |

### Lookup, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-history-dark.svg">
  <img alt="Line chart of the lookup speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/lookup-history-light.svg">
</picture>

| lookups/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| 10 keys | 13.1M ~ | 13.3M | 13.1M | 13.2M ~ | 83M ~ | 82.2M ~ |
| 1,000 keys | 7.14M ~ | 7.27M | 7.23M | 7.3M | 43.6M | 44.2M ~ |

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
- **TinyJSON** copies nested values when building.

The files: Small is a configuration file, Medium is an API reply, Twitter is text and Unicode, CITM catalog is many objects and keys, Canada is nearly all decimal numbers, Large is a long list of records.

### Results that are not correct

Every library gave the correct result everywhere.
