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
| Small, 229 bytes | 94.1 (16.8x) | 72.1 (21.9x) | 271 (5.8x) | **1,578** | 965 (1.6x) |
| Medium, 8 KB | 64.2 (29.6x) | 64.9 (29.3x) | 409 (4.7x) | 1,446 (1.3x) | **1,903** |
| Twitter, 632 KB | 128 (25.5x) | 104 (31.5x) | 445 (7.3x) | **3,266** | 2,285 ~ (1.4x) |
| CITM catalog, 1.7 MB | 180 (19.2x) | 128 (27.1x) | 634 ~ (5.5x) | **3,467** | 1,610 ~ (2.2x) |
| Canada, 2.3 MB | 57.8 (17.4x) | 49.9 (20.1x) | 557 (1.8x) | **1,004** | 828 (1.2x) |
| Large, 25.9 MB | 63 (26.6x) | 62.9 (26.7x) | 384 (4.4x) | **1,678** | 849 (2.0x) |

### Read and use

Parse the text, visit every key and value once, then free the document.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-dark.svg">
  <img alt="Bar chart of the read and use speed of each library, the values are in the table below" src="benchmarks/charts/read_and_use-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 85.4 (11.6x) | 65.5 (15.1x) | 255 (3.9x) | **989** | 752 (1.3x) |
| Medium, 8 KB | 67.4 (18.0x) | 59 (20.6x) | 363 (3.3x) | 864 (1.4x) | **1,214** |
| Twitter, 632 KB | 120 (18.6x) | 97.7 (22.8x) | 443 ~ (5.0x) | **2,232** | 1,815 ~ (1.2x) |
| CITM catalog, 1.7 MB | 172 (13.3x) | 119 (19.1x) | 601 (3.8x) | **2,276** | 1,268 (1.8x) |
| Canada, 2.3 MB | 52 (14.1x) | 47.4 (15.5x) | 515 (1.4x) | 501 (1.5x) | **734** |
| Large, 25.9 MB | 54.8 (21.1x) | 55.2 (21.0x) | 356 (3.2x) | **1,157** | 768 (1.5x) |

### Write, minified

Write a document as text without any white space.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-dark.svg">
  <img alt="Bar chart of the write, minified speed of each library, the values are in the table below" src="benchmarks/charts/write_minified-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 622 (3.1x) | 267 (7.1x) | 498 (3.8x) | 804 (2.4x) | **1,907** |
| Medium, 8 KB | 474 ~ (3.9x) | 274 (6.8x) | 528 (3.5x) | 881 (2.1x) | **1,862** |
| Twitter, 632 KB | 940 (4.2x) | 394 ~ (10.1x) | 1,039 (3.8x) | 1,386 (2.9x) | **3,988** |
| CITM catalog, 1.7 MB | 1,551 (3.5x) | 1,137 (4.8x) | 2,392 (2.3x) | 2,634 (2.1x) | **5,429** |
| Canada, 2.3 MB | 214 (3.6x) | 210 (3.7x) | 269 (2.9x) | 545 (1.4x) | **768** |
| Large, 25.9 MB | 175 (7.4x) | 143 (9.0x) | 450 (2.9x) | 561 (2.3x) | **1,286** |

### Write, indented

Write a document as text, indented by 2 spaces.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-dark.svg">
  <img alt="Bar chart of the write, indented speed of each library, the values are in the table below" src="benchmarks/charts/write_indented-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 502 (3.3x) | 227 (7.4x) | 375 (4.5x) | 618 (2.7x) | **1,672** |
| Medium, 8 KB | 339 (4.4x) | 233 (6.5x) | 401 (3.8x) | 716 (2.1x) | **1,506** |
| Twitter, 632 KB | 629 (5.2x) | 353 (9.3x) | 814 (4.0x) | 1,198 (2.8x) | **3,294** |
| CITM catalog, 1.7 MB | 625 (5.1x) | 793 (4.1x) | 1,351 (2.4x) | 1,272 (2.5x) | **3,216** |
| Canada, 2.3 MB | 122 (4.7x) | 143 (4.0x) | 198 (2.9x) | 274 (2.1x) | **571** |
| Large, 25.9 MB | 159 (7.1x) | 129 (8.8x) | 350 (3.2x) | 491 (2.3x) | **1,129** |

### Build

Create a list of records in code, then free it. Each record has 5 properties and a nested array.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-dark.svg">
  <img alt="Bar chart of the build speed of each library, the values are in the table below" src="benchmarks/charts/build-light.svg">
</picture>

| records/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 records | 940K (18.7x) | 1.09M (16.1x) | 9.45M (1.9x) | n/a | **17.6M** |
| 1,000 records | 900K (25.8x) | 1.15M (20.1x) | 9.9M (2.3x) | n/a | **23.2M** |

### Lookup

Find a value by its key in an object that is already parsed.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-dark.svg">
  <img alt="Bar chart of the lookup speed of each library, the values are in the table below" src="benchmarks/charts/lookup-light.svg">
</picture>

| lookups/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 keys | **84.1M** | 41.6M (2.0x) | 40.5M (2.1x) | 45.4M (1.9x) | 48.8M (1.7x) |
| 1,000 keys | **48.6M ~** | 11.8M (4.1x) | 553K (88.0x) | 591K (82.4x) | 621K (78.4x) |

## TinyJSON over time

All the versions were built and measured again at the same time, on the same computer.

### Read, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read-history-dark.svg">
  <img alt="Line chart of the read speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 71.5 | 72 | 72 | 71.9 | 96.4 | 94.1 |
| Medium, 8 KB | 44.7 | 43 | 43.2 | 45.1 ~ | 76.2 | 64.2 |
| Twitter, 632 KB | 102 | 101 | 104 | 101 ~ | 129 ~ | 128 |
| CITM catalog, 1.7 MB | 109 | 115 ~ | 119 ~ | 114 | 184 ~ | 180 |
| Canada, 2.3 MB | 45.6 | 44.9 | 51.4 | 52.8 | 56.9 | 57.8 |
| Large, 25.9 MB | 40.7 | 40.9 | 42 | 42.3 | 64.8 | 63 |

### Read and use, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-history-dark.svg">
  <img alt="Line chart of the read and use speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read_and_use-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 62.6 | 62.8 | 62.4 | 62.2 | 84.8 | 85.4 |
| Medium, 8 KB | 47.3 | 47.6 | 47.3 | 47.6 | 65.4 | 67.4 |
| Twitter, 632 KB | 90.8 | 91.4 ~ | 90.3 | 91.5 ~ | 104 | 120 |
| CITM catalog, 1.7 MB | 104 | 109 ~ | 107 ~ | 106 | 174 ~ | 172 |
| Canada, 2.3 MB | 6.73 | 6.09 | 6.97 | 6.13 | 6.36 | 52 |
| Large, 25.9 MB | 2.84 | 2.59 | 2.92 | 2.62 ~ | 2.92 | 54.8 |

### Write, minified, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-history-dark.svg">
  <img alt="Line chart of the write, minified speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_minified-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 360 | 352 | 351 | 346 | 645 | 622 |
| Medium, 8 KB | 401 | 386 | 406 | 388 | 491 | 474 ~ |
| Twitter, 632 KB | 552 ~ | 570 ~ | 595 | 596 | 938 | 940 |
| CITM catalog, 1.7 MB | 611 ~ | 733 ~ | 689 ~ | 745 ~ | 1,645 | 1,551 |
| Canada, 2.3 MB | 152 | 153 | 167 | 165 | 184 | 214 |
| Large, 25.9 MB | 91.9 | 93.9 | 101 | 100 | 176 | 175 |

### Write, indented, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-history-dark.svg">
  <img alt="Line chart of the write, indented speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_indented-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 286 | 285 | 289 | 278 | 506 | 502 |
| Medium, 8 KB | 286 | 288 | 290 | 270 | 336 | 339 |
| Twitter, 632 KB | 483 | 484 ~ | 508 | 498 | 593 | 629 |
| CITM catalog, 1.7 MB | 442 ~ | 353 ~ | 380 ~ | 380 | 622 | 625 |
| Canada, 2.3 MB | 76.5 | 79.8 | 84.2 | 84 | 110 ~ | 122 |
| Large, 25.9 MB | 88.6 | 88.3 | 94.8 | 94.5 | 163 | 159 |

### Build, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-history-dark.svg">
  <img alt="Line chart of the build speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/build-history-light.svg">
</picture>

| records/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| 10 records | 289K | 290K | 290K | 291K | 435K | 940K |
| 1,000 records | 277K | 276K | 277K | 280K | 423K | 900K |

### Lookup, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-history-dark.svg">
  <img alt="Line chart of the lookup speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/lookup-history-light.svg">
</picture>

| lookups/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 |
|---|---:|---:|---:|---:|---:|---:|
| 10 keys | 13.4M | 13.4M | 13.3M | 13.3M | 81.7M | 84.1M |
| 1,000 keys | 7.4M | 7.36M | 7.45M | 7.45M | 47M | 48.6M ~ |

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
