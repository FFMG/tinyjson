<!-- Created by benchmarks/make_report.py, do not edit. -->
# Benchmarks

TinyJSON 0.2.12 against nlohmann/json 3.12.0, RapidJSON 297637bc, simdjson 5.5.0, yyjson 0.13.0.

There is no overall winner on this page: look at the scenario that is closest to what you do.
TinyJSON is not the fastest library, and we show the results where it is last.

Measured on 2026-12-21, AMD Ryzen 5 5600G with Radeon Graphics, Windows 11, MSVC 19.44.35230.0, Release. Your numbers will be different, [run it yourself](benchmarks/README.md).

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
| Small, 220 bytes | 93.1 (16.7x) | 70.7 (22.0x) | 267 (5.8x) | **1,552** | 1,013 (1.5x) |
| Medium, 8 KB | 76.1 (25.0x) | 64.4 (29.5x) | 410 (4.6x) | 1,443 (1.3x) | **1,900** |
| Twitter, 632 KB | 112 (29.3x) | 103 (31.9x) | 444 (7.4x) | **3,288** | 1,572 (2.1x) |
| CITM catalog, 1.7 MB | 177 ~ (19.5x) | 127 (27.3x) | 634 (5.5x) | **3,463** | 1,440 (2.4x) |
| Canada, 2.3 MB | 57.3 (17.5x) | 50.1 (20.0x) | 563 (1.8x) | **1,002** | 827 (1.2x) |
| Large, 25.9 MB | 63.2 (26.6x) | 63.1 (26.6x) | 385 (4.4x) | **1,679** | 846 (2.0x) |

### Read and use

Parse the text, visit every key and value once, then free the document.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-dark.svg">
  <img alt="Bar chart of the read and use speed of each library, the values are in the table below" src="benchmarks/charts/read_and_use-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 220 bytes | 82 (11.7x) | 63.9 (15.0x) | 247 (3.9x) | **961** | 776 (1.2x) |
| Medium, 8 KB | 64.9 (18.7x) | 58.3 (20.8x) | 360 (3.4x) | 860 (1.4x) | **1,212** |
| Twitter, 632 KB | 108 (20.8x) | 97.2 (23.0x) | 434 (5.2x) | **2,238** | 1,355 (1.7x) |
| CITM catalog, 1.7 MB | 169 (13.5x) | 119 (19.3x) | 603 ~ (3.8x) | **2,284** | 1,275 (1.8x) |
| Canada, 2.3 MB | 6.46 (111.6x) | 48.3 (14.9x) | 523 (1.4x) | 500 (1.4x) | **721** |
| Large, 25.9 MB | 3.06 (372.1x) | 54.8 (20.8x) | 351 (3.2x) | **1,140** | 736 (1.5x) |

### Write, minified

Write a document as text without any white space.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-dark.svg">
  <img alt="Bar chart of the write, minified speed of each library, the values are in the table below" src="benchmarks/charts/write_minified-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 220 bytes | 617 (3.0x) | 256 (7.2x) | 481 (3.8x) | 773 (2.4x) | **1,840** |
| Medium, 8 KB | 488 (3.8x) | 276 (6.7x) | 521 (3.6x) | 878 (2.1x) | **1,857** |
| Twitter, 632 KB | 926 (4.4x) | 392 (10.4x) | 1,017 (4.0x) | 1,404 ~ (2.9x) | **4,075** |
| CITM catalog, 1.7 MB | 1,611 (3.3x) | 1,139 ~ (4.7x) | 2,377 (2.2x) | 2,607 (2.0x) | **5,341** |
| Canada, 2.3 MB | 202 ~ (3.8x) | 215 (3.5x) | 268 (2.8x) | 555 (1.4x) | **762** |
| Large, 25.9 MB | 174 (7.3x) | 144 (8.8x) | 448 (2.8x) | 558 (2.3x) | **1,271** |

### Write, indented

Write a document as text, indented by 2 spaces.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-dark.svg">
  <img alt="Bar chart of the write, indented speed of each library, the values are in the table below" src="benchmarks/charts/write_indented-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 220 bytes | 490 (3.3x) | 218 (7.5x) | 360 (4.5x) | 587 (2.8x) | **1,623** |
| Medium, 8 KB | 338 (4.4x) | 234 (6.4x) | 400 (3.7x) | 712 (2.1x) | **1,494** |
| Twitter, 632 KB | 583 (5.6x) | 340 (9.6x) | 803 (4.1x) | 1,228 ~ (2.7x) | **3,277** |
| CITM catalog, 1.7 MB | 615 (5.2x) | 812 (3.9x) | 1,313 (2.4x) | 1,267 (2.5x) | **3,181** |
| Canada, 2.3 MB | 115 ~ (4.9x) | 144 (3.9x) | 199 (2.9x) | 285 (2.0x) | **566** |
| Large, 25.9 MB | 161 (6.8x) | 130 (8.5x) | 343 (3.2x) | 522 ~ (2.1x) | **1,102** |

### Build

Create a list of records in code, then free it. Each record has 5 properties and a nested array.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-dark.svg">
  <img alt="Bar chart of the build speed of each library, the values are in the table below" src="benchmarks/charts/build-light.svg">
</picture>

| records/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 records | 440K (39.6x) | 1.09M (16.0x) | 9.51M (1.8x) | n/a | **17.4M** |
| 1,000 records | 426K (56.5x) | 1.15M (20.9x) | 9.8M ~ (2.5x) | n/a | **24.1M** |

### Lookup

Find a value by its key in an object that is already parsed.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-dark.svg">
  <img alt="Bar chart of the lookup speed of each library, the values are in the table below" src="benchmarks/charts/lookup-light.svg">
</picture>

| lookups/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 keys | **83M** | 41.8M (2.0x) | 40.3M (2.1x) | 45.2M (1.8x) | 48.8M (1.7x) |
| 1,000 keys | **45.6M** | 11.9M (3.8x) | 553K (82.4x) | 589K (77.4x) | 621K (73.5x) |

## TinyJSON over time

All the versions were built and measured again at the same time, on the same computer.

### Read, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read-history-dark.svg">
  <img alt="Line chart of the read speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 |
|---|---:|---:|---:|---:|---:|
| Small, 220 bytes | 69.7 | 68.7 | 68.9 | 68.8 | 93.1 |
| Medium, 8 KB | 44.4 | 44.4 | 43.2 | 50.4 ~ | 76.1 |
| Twitter, 632 KB | 103 ~ | 94.9 | 104 | 106 ~ | 112 |
| CITM catalog, 1.7 MB | 112 ~ | 116 ~ | 108 ~ | 113 | 177 ~ |
| Canada, 2.3 MB | 45.8 | 46.1 | 52.2 | 51.7 | 57.3 |
| Large, 25.9 MB | 40.8 | 40.4 | 41.6 | 41.9 | 63.2 |

### Read and use, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-history-dark.svg">
  <img alt="Line chart of the read and use speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read_and_use-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 |
|---|---:|---:|---:|---:|---:|
| Small, 220 bytes | 60.5 | 60.1 | 60 | 60.1 | 82 |
| Medium, 8 KB | 47.8 | 47 | 47.5 | 46.9 | 64.9 |
| Twitter, 632 KB | 92.2 ~ | 88.2 | 94.4 | 91.5 | 108 |
| CITM catalog, 1.7 MB | 105 | 110 ~ | 99.1 ~ | 110 ~ | 169 |
| Canada, 2.3 MB | 6.76 | 6.08 | 6.9 | 6.18 | 6.46 |
| Large, 25.9 MB | 3.01 ~ | 2.58 ~ | 2.9 ~ | 2.61 ~ | 3.06 |

### Write, minified, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-history-dark.svg">
  <img alt="Line chart of the write, minified speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_minified-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 |
|---|---:|---:|---:|---:|---:|
| Small, 220 bytes | 336 | 339 | 330 | 335 | 617 |
| Medium, 8 KB | 387 | 404 ~ | 389 | 400 | 488 |
| Twitter, 632 KB | 565 | 565 | 580 ~ | 600 | 926 |
| CITM catalog, 1.7 MB | 689 ~ | 641 | 695 ~ | 752 ~ | 1,611 |
| Canada, 2.3 MB | 151 | 162 ~ | 166 | 163 | 202 ~ |
| Large, 25.9 MB | 92.4 | 92.2 | 98.5 | 99.5 | 174 |

### Write, indented, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-history-dark.svg">
  <img alt="Line chart of the write, indented speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_indented-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 |
|---|---:|---:|---:|---:|---:|
| Small, 220 bytes | 275 | 274 | 269 | 274 | 490 |
| Medium, 8 KB | 286 | 288 | 283 | 278 | 338 |
| Twitter, 632 KB | 486 | 489 ~ | 464 ~ | 484 | 583 |
| CITM catalog, 1.7 MB | 354 ~ | 371 | 385 ~ | 430 ~ | 615 |
| Canada, 2.3 MB | 72.5 | 78.5 | 84.3 | 83.2 | 115 ~ |
| Large, 25.9 MB | 87 | 88.1 | 93 | 93.3 | 161 |

### Build, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-history-dark.svg">
  <img alt="Line chart of the build speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/build-history-light.svg">
</picture>

| records/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 |
|---|---:|---:|---:|---:|---:|
| 10 records | 291K | 288K | 286K | 291K | 440K |
| 1,000 records | 278K ~ | 278K | 277K | 281K | 426K |

### Lookup, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-history-dark.svg">
  <img alt="Line chart of the lookup speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/lookup-history-light.svg">
</picture>

| lookups/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 |
|---|---:|---:|---:|---:|---:|
| 10 keys | 13.3M | 13.4M | 13.2M | 13.3M | 83M |
| 1,000 keys | 7.4M | 7.37M | 7.36M | 7.46M | 45.6M |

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
- **TinyJSON** copies nested values when building, and `for` loops and `at()` search from the start of the array for each item, so visiting a long array is slow.

The files: Small is a configuration file, Medium is an API reply, Twitter is text and Unicode, CITM catalog is many objects and keys, Canada is nearly all decimal numbers, Large is a long list of records.

### Results that are not correct

Every library gave the correct result everywhere.
