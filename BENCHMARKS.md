<!-- Created by benchmarks/make_report.py, do not edit. -->
# Benchmarks

TinyJSON 0.2.14 against nlohmann/json 3.12.0, RapidJSON 297637bc, simdjson 5.5.0, yyjson 0.13.0.

There is no overall winner on this page: look at the scenario that is closest to what you do.
TinyJSON is not the fastest library, and we show the results where it is last.

Measured on 2026-12-26, AMD Ryzen 5 5600G with Radeon Graphics, Windows 11, MSVC 19.44.35230.0, Release. Your numbers will be different, [run it yourself](benchmarks/README.md).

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
| Small, 229 bytes | 202 (7.8x) | 71.9 (22.1x) | 272 (5.8x) | **1,587** | 966 (1.6x) |
| Medium, 8 KB | 145 (13.0x) | 64.1 (29.2x) | 405 (4.6x) | 1,434 (1.3x) | **1,873** |
| Twitter, 632 KB | 164 ~ (19.9x) | 95.6 (34.1x) | 434 (7.5x) | **3,259** | 1,556 (2.1x) |
| CITM catalog, 1.7 MB | 234 ~ (14.7x) | 124 (27.8x) | 606 (5.7x) | **3,436** | 1,595 ~ (2.2x) |
| Canada, 2.3 MB | 114 (8.8x) | 50.2 (20.0x) | 541 (1.9x) | **1,002** | 820 (1.2x) |
| Large, 25.9 MB | 92.2 (17.9x) | 62.9 (26.3x) | 385 (4.3x) | **1,652** | 840 (2.0x) |

### Read and use

Parse the text, visit every key and value once, then free the document.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-dark.svg">
  <img alt="Bar chart of the read and use speed of each library, the values are in the table below" src="benchmarks/charts/read_and_use-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 166 (5.9x) | 64.4 (15.3x) | 253 (3.9x) | **987** | 754 ~ (1.3x) |
| Medium, 8 KB | 120 (10.1x) | 57.7 (21.0x) | 356 (3.4x) | 862 (1.4x) | **1,209** |
| Twitter, 632 KB | 151 (14.5x) | 92.8 (23.7x) | 406 (5.4x) | **2,203** | 1,351 (1.6x) |
| CITM catalog, 1.7 MB | 206 ~ (11.0x) | 115 (19.7x) | 567 (4.0x) | **2,266** | 1,384 ~ (1.6x) |
| Canada, 2.3 MB | 93.1 ~ (7.7x) | 46.8 (15.2x) | 500 (1.4x) | 500 (1.4x) | **713** |
| Large, 25.9 MB | 76.1 (15.0x) | 54.5 (21.0x) | 350 (3.3x) | **1,145** | 737 (1.6x) |

### Write, minified

Write a document as text without any white space.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-dark.svg">
  <img alt="Bar chart of the write, minified speed of each library, the values are in the table below" src="benchmarks/charts/write_minified-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 902 (2.1x) | 265 (7.1x) | 494 (3.8x) | 798 (2.4x) | **1,887** |
| Medium, 8 KB | 724 (2.6x) | 275 (6.7x) | 520 (3.6x) | 878 (2.1x) | **1,851** |
| Twitter, 632 KB | 1,348 (3.0x) | 407 ~ (10.1x) | 1,041 (3.9x) | 1,391 (2.9x) | **4,102 ~** |
| CITM catalog, 1.7 MB | 2,165 (2.5x) | 1,099 (4.8x) | 2,370 (2.2x) | 2,609 (2.0x) | **5,324** |
| Canada, 2.3 MB | 253 ~ (3.0x) | 194 (3.9x) | 267 (2.8x) | 561 ~ (1.4x) | **757** |
| Large, 25.9 MB | 262 (4.9x) | 143 (8.9x) | 447 (2.8x) | 558 ~ (2.3x) | **1,275** |

### Write, indented

Write a document as text, indented by 2 spaces.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-dark.svg">
  <img alt="Bar chart of the write, indented speed of each library, the values are in the table below" src="benchmarks/charts/write_indented-light.svg">
</picture>

| MB/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| Small, 229 bytes | 565 ~ (3.0x) | 226 (7.4x) | 373 (4.5x) | 615 (2.7x) | **1,672** |
| Medium, 8 KB | 537 (2.8x) | 230 (6.4x) | 398 (3.7x) | 713 (2.1x) | **1,479** |
| Twitter, 632 KB | 854 (3.8x) | 352 ~ (9.3x) | 805 (4.1x) | 1,175 (2.8x) | **3,282 ~** |
| CITM catalog, 1.7 MB | 1,073 ~ (2.9x) | 765 ~ (4.1x) | 1,335 ~ (2.4x) | 1,257 (2.5x) | **3,154** |
| Canada, 2.3 MB | 170 (3.3x) | 137 (4.1x) | 199 (2.8x) | 276 (2.0x) | **566** |
| Large, 25.9 MB | 245 (4.6x) | 128 (8.7x) | 346 (3.2x) | 542 ~ (2.1x) | **1,121** |

### Build

Create a list of records in code, then free it. Each record has 5 properties and a nested array.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-dark.svg">
  <img alt="Bar chart of the build speed of each library, the values are in the table below" src="benchmarks/charts/build-light.svg">
</picture>

| records/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 records | 1.54M (11.3x) | 1.1M (15.8x) | 9.54M (1.8x) | n/a | **17.4M** |
| 1,000 records | 1.43M (16.2x) | 1.12M (20.7x) | 9.92M (2.3x) | n/a | **23.2M** |

### Lookup

Find a value by its key in an object that is already parsed.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-dark.svg">
  <img alt="Bar chart of the lookup speed of each library, the values are in the table below" src="benchmarks/charts/lookup-light.svg">
</picture>

| lookups/s | TinyJSON | nlohmann/json | RapidJSON | simdjson | yyjson |
|---|---:|---:|---:|---:|---:|
| 10 keys | **86.6M** | 41.5M (2.1x) | 40.5M (2.1x) | 45.1M (1.9x) | 48.7M (1.8x) |
| 1,000 keys | **47.6M** | 11.8M (4.0x) | 551K (86.4x) | 619K (77.0x) | 618K (77.0x) |

## TinyJSON over time

All the versions were built and measured again at the same time, on the same computer.

### Read, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read-history-dark.svg">
  <img alt="Line chart of the read speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 69.8 | 71.7 | 69.9 | 71.2 | 96.6 | 168 | 202 |
| Medium, 8 KB | 41.8 ~ | 42.8 | 42.4 ~ | 42.1 | 76.5 | 127 | 145 |
| Twitter, 632 KB | 98.2 ~ | 101 ~ | 95.2 ~ | 96.6 ~ | 123 ~ | 180 ~ | 164 ~ |
| CITM catalog, 1.7 MB | 101 | 103 | 98.3 | 103 | 177 ~ | 246 ~ | 234 ~ |
| Canada, 2.3 MB | 45.2 | 44.8 | 50.6 | 51.3 | 55 | 78.2 | 114 |
| Large, 25.9 MB | 40.3 | 40.5 | 41.3 | 41.8 | 63.8 | 88.3 | 92.2 |

### Read and use, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/read_and_use-history-dark.svg">
  <img alt="Line chart of the read and use speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/read_and_use-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 61.9 | 61.4 | 62.4 ~ | 62.5 | 84.8 | 142 | 166 |
| Medium, 8 KB | 46.9 ~ | 46.7 | 47.6 | 47.4 | 63.7 | 107 | 120 |
| Twitter, 632 KB | 84.4 ~ | 88.2 ~ | 90.3 | 88.1 | 113 ~ | 195 ~ | 151 |
| CITM catalog, 1.7 MB | 88.8 | 93.6 | 94.5 | 100 | 162 ~ | 223 ~ | 206 ~ |
| Canada, 2.3 MB | 6.64 | 6.05 | 6.75 | 6.13 | 6.24 | 65.6 | 93.1 ~ |
| Large, 25.9 MB | 2.92 | 2.52 ~ | 2.99 ~ | 2.46 | 3 | 74.5 | 76.1 |

### Write, minified, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_minified-history-dark.svg">
  <img alt="Line chart of the write, minified speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_minified-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 344 | 351 | 342 | 344 | 649 ~ | 613 ~ | 902 |
| Medium, 8 KB | 395 | 402 ~ | 385 | 388 | 489 ~ | 438 | 724 |
| Twitter, 632 KB | 587 | 562 | 616 ~ | 590 ~ | 913 | 844 | 1,348 |
| CITM catalog, 1.7 MB | 517 ~ | 599 ~ | 614 ~ | 592 ~ | 1,585 | 1,547 | 2,165 |
| Canada, 2.3 MB | 148 | 151 | 163 | 162 | 177 | 202 | 253 ~ |
| Large, 25.9 MB | 91.7 | 90.8 | 98.8 | 100 | 177 | 180 | 262 |

### Write, indented, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/write_indented-history-dark.svg">
  <img alt="Line chart of the write, indented speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/write_indented-history-light.svg">
</picture>

| MB/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Small, 229 bytes | 283 | 281 | 269 | 278 | 508 | 497 ~ | 565 ~ |
| Medium, 8 KB | 283 | 286 | 288 | 286 | 340 ~ | 330 ~ | 537 |
| Twitter, 632 KB | 500 | 467 ~ | 521 | 465 ~ | 584 | 561 | 854 |
| CITM catalog, 1.7 MB | 275 ~ | 312 | 319 ~ | 282 ~ | 595 ~ | 583 | 1,073 ~ |
| Canada, 2.3 MB | 74.9 | 75.8 | 82.9 | 82.2 | 102 | 114 | 170 |
| Large, 25.9 MB | 87.3 | 86.1 | 93.9 | 93.2 | 161 | 162 | 245 |

### Build, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/build-history-dark.svg">
  <img alt="Line chart of the build speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/build-history-light.svg">
</picture>

| records/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 10 records | 288K | 285K | 287K | 288K | 431K | 1.26M | 1.54M |
| 1,000 records | 276K | 277K ~ | 277K | 280K ~ | 418K | 1.19M | 1.43M |

### Lookup, by version

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="benchmarks/charts/lookup-history-dark.svg">
  <img alt="Line chart of the lookup speed of each TinyJSON version, the values are in the table below" src="benchmarks/charts/lookup-history-light.svg">
</picture>

| lookups/s | 0.2.8 | 0.2.9 | 0.2.10 | 0.2.11 | 0.2.12 | 0.2.13 | 0.2.14 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 10 keys | 13.3M | 13.4M | 13.3M | 13.2M | 82.1M | 76.3M | 86.6M |
| 1,000 keys | 7.45M | 7.2M | 7.35M | 7.39M | 43.4M | 45.9M ~ | 47.6M |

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
