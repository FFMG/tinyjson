<!-- Created by benchmarks/make_report.py, do not edit. -->
# Benchmarks

TinyJSON 0.2.14 against nlohmann/json 3.12.0, RapidJSON 297637bc, simdjson 5.5.0, yyjson 0.13.0.

There is no overall winner on this page: look at the scenario that is closest to what you do.
TinyJSON is not the fastest library, and we show the results where it is last.

Measured on 2026-12-25, AMD Ryzen 5 5600G with Radeon Graphics, Windows 11, MSVC 19.44.35230.0, Release. Your numbers will be different, [run it yourself](benchmarks/README.md).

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
| Small, 229 bytes | 195 (8.1x) | 72.3 (21.7x) | 276 (5.7x) | **1,572** | 966 (1.6x) |
| Medium, 8 KB | 144 (13.0x) | 64.7 (28.9x) | 406 (4.6x) | 1,430 (1.3x) | **1,871** |
| Twitter, 632 KB | 172 ~ (19.0x) | 101 ~ (32.2x) | 441 (7.4x) | **3,261** | 1,532 (2.1x) |
| CITM catalog, 1.7 MB | 241 ~ (14.4x) | 123 (28.2x) | 611 (5.7x) | **3,469** | 1,411 (2.5x) |
| Canada, 2.3 MB | 103 ~ (9.8x) | 50 (20.1x) | 548 (1.8x) | **1,004** | 811 (1.2x) |
| Large, 25.9 MB | 88.5 (18.9x) | 63 (26.6x) | 383 (4.4x) | **1,675** | 835 (2.0x) |

### Read and use

Parse the text, visit every key and value once, then free the document.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-dark.svg">
  <img alt="Bar chart of the read and use speed of each library, the values are in the table below" src="benchmarks/charts/read_and_use-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 161 (6.1x) | 65.7 (14.9x) | 256 (3.8x) | **979** | 756 (1.3x) |
| Medium, 8 KB | 121 (10.1x) | 59.1 (20.6x) | 361 (3.4x) | 855 (1.4x) | **1,215** |
| Twitter, 632 KB | 195 ~ (11.4x) | 96.5 (23.1x) | 421 (5.3x) | **2,226** | 1,341 (1.7x) |
| CITM catalog, 1.7 MB | 230 ~ (9.8x) | 117 (19.5x) | 582 (3.9x) | **2,269** | 1,257 (1.8x) |
| Canada, 2.3 MB | 80.8 (8.9x) | 46.9 (15.3x) | 513 ~ (1.4x) | 502 (1.4x) | **719** |
| Large, 25.9 MB | 73 (15.7x) | 55.1 (20.8x) | 355 (3.2x) | **1,149** | 742 (1.5x) |

### Write, minified

Write a document as text without any white space.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-dark.svg">
  <img alt="Bar chart of the write, minified speed of each library, the values are in the table below" src="benchmarks/charts/write_minified-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 651 (2.9x) | 267 (7.1x) | 495 (3.8x) | 802 (2.4x) | **1,888** |
| Medium, 8 KB | 486 ~ (3.8x) | 275 (6.7x) | 523 (3.5x) | 870 (2.1x) | **1,853** |
| Twitter, 632 KB | 959 (4.2x) | 386 (10.4x) | 1,028 (3.9x) | 1,339 (3.0x) | **4,009** |
| CITM catalog, 1.7 MB | 1,610 (3.3x) | 1,092 (4.9x) | 2,368 (2.3x) | 2,653 ~ (2.0x) | **5,337** |
| Canada, 2.3 MB | 207 ~ (3.7x) | 203 ~ (3.8x) | 269 (2.8x) | 539 (1.4x) | **762** |
| Large, 25.9 MB | 183 (6.9x) | 144 (8.8x) | 448 (2.8x) | 562 ~ (2.3x) | **1,272** |

### Write, indented

Write a document as text, indented by 2 spaces.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-dark.svg">
  <img alt="Bar chart of the write, indented speed of each library, the values are in the table below" src="benchmarks/charts/write_indented-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 523 (3.2x) | 228 (7.3x) | 375 (4.5x) | 612 (2.7x) | **1,676** |
| Medium, 8 KB | 333 (4.5x) | 233 (6.4x) | 394 (3.8x) | 713 (2.1x) | **1,487** |
| Twitter, 632 KB | 605 (5.3x) | 342 (9.4x) | 806 (4.0x) | 1,191 (2.7x) | **3,209** |
| CITM catalog, 1.7 MB | 562 (5.6x) | 756 ~ (4.2x) | 1,320 (2.4x) | 1,259 (2.5x) | **3,163** |
| Canada, 2.3 MB | 120 ~ (4.7x) | 135 (4.2x) | 195 (2.9x) | 280 ~ (2.0x) | **564** |
| Large, 25.9 MB | 162 (6.8x) | 129 (8.6x) | 344 (3.2x) | 480 (2.3x) | **1,107** |

### Build

Create a list of records in code, then free it. Each record has 5 properties and a nested array.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-dark.svg">
  <img alt="Bar chart of the build speed of each library, the values are in the table below" src="benchmarks/charts/build-light.svg">
</picture>

| records/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 records | 1.54M (11.4x) | 1.1M (16.0x) | 9.41M (1.9x) | n/a | **17.5M** |
| 1,000 records | 1.38M (16.9x) | 1.15M (20.3x) | 9.88M (2.4x) | n/a | **23.3M ~** |

### Lookup

Find a value by its key in an object that is already parsed.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-dark.svg">
  <img alt="Bar chart of the lookup speed of each library, the values are in the table below" src="benchmarks/charts/lookup-light.svg">
</picture>

| lookups/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 keys | **84.6M** | 41.5M (2.0x) | 40.4M (2.1x) | 45.4M (1.9x) | 48.5M (1.7x) |
| 1,000 keys | **44.9M** | 11.9M (3.8x) | 551K (81.4x) | 621K (72.3x) | 616K (72.9x) |

## TinyJSON over time

All the versions were built and measured again at the same time, on the same computer.

### Read, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read-history-dark.svg">
  <img alt="Line chart of the read speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 71.3 | 72 | 71.5 | 71.4 | 95.6 | 169 | 195 |
| Medium, 8 KB | 42.6 | 43 | 44.3 | 48 ~ | 75.5 | 126 | 144 |
| Twitter, 632 KB | 103 ~ | 99.2 ~ | 100 ~ | 102 ~ | 121 ~ | 193 ~ | 172 ~ |
| CITM catalog, 1.7 MB | 102 | 104 ~ | 101 ~ | 109 ~ | 186 ~ | 244 ~ | 241 ~ |
| Canada, 2.3 MB | 44.7 | 44.7 | 50.3 | 51.5 | 56.4 | 78.9 | 103 ~ |
| Large, 25.9 MB | 39.7 | 41.1 | 41.8 | 41.2 | 63.2 | 87.9 ~ | 88.5 |

### Read and use, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-history-dark.svg">
  <img alt="Line chart of the read and use speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read_and_use-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 62.4 | 62.4 | 61.8 | 61.9 | 83.8 | 142 | 161 |
| Medium, 8 KB | 46.6 | 47.3 | 47.7 | 46.7 | 63.2 | 107 | 121 |
| Twitter, 632 KB | 89.8 | 85.1 | 88.3 | 87.6 ~ | 108 ~ | 190 | 195 ~ |
| CITM catalog, 1.7 MB | 94.9 ~ | 94 ~ | 87.8 | 99.6 ~ | 168 ~ | 221 | 230 ~ |
| Canada, 2.3 MB | 6.72 | 6.01 | 6.89 | 6.15 | 6.38 | 66.3 ~ | 80.8 |
| Large, 25.9 MB | 2.68 | 2.59 | 2.77 ~ | 2.62 ~ | 2.98 | 74.2 | 73 |

### Write, minified, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-history-dark.svg">
  <img alt="Line chart of the write, minified speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_minified-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 359 | 351 | 341 | 345 | 645 ~ | 615 | 651 |
| Medium, 8 KB | 403 | 383 | 388 | 386 | 489 ~ | 468 | 486 ~ |
| Twitter, 632 KB | 558 | 573 | 585 | 610 | 901 | 846 | 959 |
| CITM catalog, 1.7 MB | 550 ~ | 691 ~ | 637 ~ | 618 ~ | 1,597 ~ | 1,535 | 1,610 |
| Canada, 2.3 MB | 151 ~ | 151 | 163 | 164 | 173 | 191 ~ | 207 ~ |
| Large, 25.9 MB | 91.7 | 92.1 | 100 | 99.9 | 174 | 180 | 183 |

### Write, indented, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-history-dark.svg">
  <img alt="Line chart of the write, indented speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_indented-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 286 | 278 | 284 | 275 | 509 | 493 | 523 |
| Medium, 8 KB | 286 | 287 | 285 | 285 | 340 | 326 ~ | 333 |
| Twitter, 632 KB | 480 | 459 ~ | 498 ~ | 503 | 587 | 561 | 605 |
| CITM catalog, 1.7 MB | 295 | 340 ~ | 302 ~ | 310 ~ | 588 ~ | 552 | 562 |
| Canada, 2.3 MB | 71.9 ~ | 75.8 | 84.8 | 82.4 | 105 ~ | 111 ~ | 120 ~ |
| Large, 25.9 MB | 86.8 | 87.7 | 93.8 | 93.7 | 161 | 163 | 162 |

### Build, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-history-dark.svg">
  <img alt="Line chart of the build speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/build-history-light.svg">
</picture>

| records/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 10 records | 289K | 289K | 289K | 287K | 436K | 1.25M | 1.54M |
| 1,000 records | 279K | 276K | 269K | 277K | 420K | 1.19M | 1.38M |

### Lookup, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-history-dark.svg">
  <img alt="Line chart of the lookup speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/lookup-history-light.svg">
</picture>

| lookups/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 10 keys | 13.3M | 13.4M | 13.3M | 13.3M | 83.5M | 76.7M | 84.6M |
| 1,000 keys | 7.42M | 7.36M | 7.35M | 7.44M | 47M | 43.3M | 44.9M |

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
