<!-- Created by benchmarks/make_report.py, do not edit. -->
# Benchmarks

TinyJSON 0.2.13 against nlohmann/json 3.12.0, RapidJSON 297637bc, simdjson 5.5.0, yyjson 0.13.0.

There is no overall winner on this page: look at the scenario that is closest to what you do.
TinyJSON is not the fastest library, and we show the results where it is last.

Measured on 2026-12-24, AMD Ryzen 5 5600G with Radeon Graphics, Windows 11, MSVC 19.44.35230.0, Release. Your numbers will be different, [run it yourself](benchmarks/README.md).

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
| Small, 229 bytes | 168 (9.3x) | 71 (22.1x) | 278 (5.6x) | **1,568** | 969 (1.6x) |
| Medium, 8 KB | 127 (14.7x) | 65.2 (28.6x) | 414 (4.5x) | 1,442 (1.3x) | **1,868** |
| Twitter, 632 KB | 182 (17.9x) | 101 (32.2x) | 440 (7.4x) | **3,266** | 1,513 (2.2x) |
| CITM catalog, 1.7 MB | 239 (14.4x) | 124 (27.8x) | 612 (5.6x) | **3,439** | 1,438 (2.4x) |
| Canada, 2.3 MB | 80.6 (12.4x) | 50.5 (19.8x) | 567 (1.8x) | **998** | 826 (1.2x) |
| Large, 25.9 MB | 86.2 (19.0x) | 64.1 (25.5x) | 382 (4.3x) | **1,636** | 840 (1.9x) |

### Read and use

Parse the text, visit every key and value once, then free the document.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-dark.svg">
  <img alt="Bar chart of the read and use speed of each library, the values are in the table below" src="benchmarks/charts/read_and_use-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 141 (6.9x) | 64.9 (15.0x) | 256 (3.8x) | **977 ~** | 757 (1.3x) |
| Medium, 8 KB | 108 (11.3x) | 59.2 (20.5x) | 364 (3.3x) | 848 (1.4x) | **1,214** |
| Twitter, 632 KB | 181 (12.3x) | 97.3 ~ (22.8x) | 419 (5.3x) | **2,218** | 1,311 ~ (1.7x) |
| CITM catalog, 1.7 MB | 221 ~ (10.3x) | 122 ~ (18.7x) | 606 ~ (3.7x) | **2,269** | 1,282 (1.8x) |
| Canada, 2.3 MB | 66.7 (10.8x) | 48.1 (15.0x) | 519 (1.4x) | 498 (1.5x) | **723** |
| Large, 25.9 MB | 74.3 ~ (15.3x) | 55.6 ~ (20.5x) | 358 (3.2x) | **1,138** | 740 (1.5x) |

### Write, minified

Write a document as text without any white space.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-dark.svg">
  <img alt="Bar chart of the write, minified speed of each library, the values are in the table below" src="benchmarks/charts/write_minified-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 593 (3.2x) | 267 (7.1x) | 493 (3.8x) | 799 (2.4x) | **1,893** |
| Medium, 8 KB | 440 (4.2x) | 272 (6.8x) | 520 (3.6x) | 872 (2.1x) | **1,859** |
| Twitter, 632 KB | 858 (4.6x) | 384 (10.3x) | 1,036 (3.8x) | 1,353 ~ (2.9x) | **3,959** |
| CITM catalog, 1.7 MB | 1,594 (3.4x) | 1,118 (4.9x) | 2,385 (2.3x) | 2,551 (2.1x) | **5,428** |
| Canada, 2.3 MB | 211 (3.6x) | 207 (3.7x) | 268 (2.8x) | 535 (1.4x) | **762** |
| Large, 25.9 MB | 182 (7.0x) | 146 (8.7x) | 447 (2.8x) | 557 (2.3x) | **1,266** |

### Write, indented

Write a document as text, indented by 2 spaces.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-dark.svg">
  <img alt="Bar chart of the write, indented speed of each library, the values are in the table below" src="benchmarks/charts/write_indented-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 486 (3.4x) | 226 (7.3x) | 372 (4.4x) | 614 (2.7x) | **1,653** |
| Medium, 8 KB | 327 (4.6x) | 228 (6.5x) | 403 (3.7x) | 713 (2.1x) | **1,489** |
| Twitter, 632 KB | 564 (5.8x) | 337 ~ (9.7x) | 809 (4.0x) | 1,183 (2.8x) | **3,269** |
| CITM catalog, 1.7 MB | 595 (5.4x) | 800 ~ (4.0x) | 1,310 (2.5x) | 1,266 (2.6x) | **3,231** |
| Canada, 2.3 MB | 122 ~ (4.7x) | 139 (4.1x) | 195 (2.9x) | 270 (2.1x) | **570** |
| Large, 25.9 MB | 162 (6.9x) | 132 ~ (8.5x) | 344 (3.3x) | 543 ~ (2.1x) | **1,121** |

### Build

Create a list of records in code, then free it. Each record has 5 properties and a nested array.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-dark.svg">
  <img alt="Bar chart of the build speed of each library, the values are in the table below" src="benchmarks/charts/build-light.svg">
</picture>

| records/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 records | 1.23M (14.3x) | 1.05M (16.7x) | 9.09M (1.9x) | n/a | **17.7M** |
| 1,000 records | 1.17M (19.7x) | 1.13M (20.3x) | 9.89M (2.3x) | n/a | **23M** |

### Lookup

Find a value by its key in an object that is already parsed.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-dark.svg">
  <img alt="Bar chart of the lookup speed of each library, the values are in the table below" src="benchmarks/charts/lookup-light.svg">
</picture>

| lookups/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 keys | **77.3M** | 41.5M (1.9x) | 40.4M (1.9x) | 45M (1.7x) | 49M (1.6x) |
| 1,000 keys | **44.7M ~** | 11.9M (3.8x) | 551K (81.1x) | 588K (76.0x) | 623K (71.8x) |

## TinyJSON over time

All the versions were built and measured again at the same time, on the same computer.

### Read, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read-history-dark.svg">
  <img alt="Line chart of the read speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 70.7 | 71.4 | 72.1 | 71.5 | 96.3 | 168 |
| Medium, 8 KB | 44.1 | 43.4 | 41.9 | 43.1 | 75.8 | 127 |
| Twitter, 632 KB | 99.4 ~ | 99.7 ~ | 101 ~ | 103 ~ | 110 | 182 |
| CITM catalog, 1.7 MB | 109 ~ | 105 | 106 | 104 ~ | 164 ~ | 239 |
| Canada, 2.3 MB | 45.1 | 45.1 | 50.2 | 51.3 | 53.4 | 80.6 |
| Large, 25.9 MB | 40.8 | 40.6 | 41.3 | 42.1 | 64.2 ~ | 86.2 |

### Read and use, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-history-dark.svg">
  <img alt="Line chart of the read and use speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read_and_use-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 62.4 | 62.5 | 62.1 | 61.3 | 84.1 | 141 |
| Medium, 8 KB | 46.4 | 47.5 ~ | 47.1 | 47.5 ~ | 64.2 | 108 |
| Twitter, 632 KB | 88 ~ | 86.4 ~ | 90.4 | 89.7 | 99.9 | 181 |
| CITM catalog, 1.7 MB | 107 ~ | 98.6 ~ | 100 ~ | 104 ~ | 162 ~ | 221 ~ |
| Canada, 2.3 MB | 6.65 | 5.98 | 6.73 | 6.08 | 6.29 ~ | 66.7 |
| Large, 25.9 MB | 2.78 ~ | 2.49 ~ | 3.08 ~ | 2.58 ~ | 2.74 | 74.3 ~ |

### Write, minified, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-history-dark.svg">
  <img alt="Line chart of the write, minified speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_minified-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 350 | 340 | 344 | 346 | 619 | 593 |
| Medium, 8 KB | 385 | 385 | 386 | 398 ~ | 481 ~ | 440 |
| Twitter, 632 KB | 560 ~ | 570 ~ | 602 | 586 | 880 | 858 |
| CITM catalog, 1.7 MB | 642 ~ | 738 ~ | 717 ~ | 769 ~ | 1,640 ~ | 1,594 |
| Canada, 2.3 MB | 144 | 152 | 161 | 162 | 196 ~ | 211 |
| Large, 25.9 MB | 91.9 | 91.6 | 98.6 | 100 | 173 | 182 |

### Write, indented, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-history-dark.svg">
  <img alt="Line chart of the write, indented speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_indented-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 286 | 280 | 286 | 284 | 501 | 486 |
| Medium, 8 KB | 281 | 273 ~ | 285 | 286 | 335 | 327 |
| Twitter, 632 KB | 477 | 468 ~ | 512 | 489 | 562 | 564 |
| CITM catalog, 1.7 MB | 376 ~ | 350 | 384 ~ | 398 ~ | 617 | 595 |
| Canada, 2.3 MB | 75.4 | 76 | 83.3 | 82.5 | 107 ~ | 122 ~ |
| Large, 25.9 MB | 85.7 | 87.2 | 93 | 92.1 | 158 | 162 |

### Build, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-history-dark.svg">
  <img alt="Line chart of the build speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/build-history-light.svg">
</picture>

| records/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| 10 records | 288K | 285K | 286K | 284K | 439K | 1.23M |
| 1,000 records | 274K | 272K | 276K | 278K | 418K | 1.17M |

### Lookup, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-history-dark.svg">
  <img alt="Line chart of the lookup speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/lookup-history-light.svg">
</picture>

| lookups/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| 10 keys | 13.2M | 13.2M | 13.2M | 13.2M | 80.9M | 77.3M |
| 1,000 keys | 7.32M | 7.2M | 7.39M | 7.37M | 48.3M ~ | 44.7M ~ |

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
