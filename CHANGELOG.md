# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.2.14] - 2026-12-26

### Changed
- Incremented version to 0.2.14.
- Embedded array storage directly inside `TJValueArray` with a 4-element inline small-array buffer (removing the separate `TJList` heap allocation when `TJ_INCLUDE_STDVECTOR == 0`), eliminating 1–2 heap allocations per array (zero backing-array allocations for arrays of up to 4 elements), and pre-reserving capacity on copy/clone/`add_numbers`/`add_floats`.
- Embedded member/dictionary storage directly inside `TJValueObject` with an 8-element inline small-object buffer (removing the separate `TJDictionary` heap allocation when `TJ_INCLUDE_STDVECTOR == 0`), eliminating 1–2 heap allocations per object (zero backing-array/hash allocations for objects of up to 8 keys), and pre-reserving member + hash capacity on copy/clone.
- Added dedicated default-option overloads for `TJ::parse(source)`, `TJ::parse5(source)`, `TJ::parse_file(file_path)`, and `TJ::is_valid(source)` that leave each parsed node's `std::shared_ptr<const parse_options>` empty (falling back to static default options), eliminating the per-parse `shared_ptr` allocation and all per-node atomic reference-count increments/decrements on default parses and destruction.
- Eliminated per-node heap allocations and cached `_string` pointers on `TJValueNumberFloat` and `TJValueNumberExponent` (shrinking both by 8 bytes) by formatting floats, exponents, and integers directly into the dump buffer with a 2-digit lookup table (`00`–`99`).
- Optimised `dump()` / `internal_dump()` hot loops with a pre-tiled 64-character indentation cache, deferred single null-termination at the end of `dump()`, batched capacity checks (`append_member_prefix` and combined separator/newline writes), and a 256-byte string-escaping lookup table with a single-reserve fast path for unescaped strings.

### Added
- Benchmarks against nlohmann/json, RapidJSON, simdjson and yyjson, and between the versions of TinyJSON, see [BENCHMARKS.md](BENCHMARKS.md). They are a separate project in `benchmarks/` and are not needed to build TinyJSON.

## [0.2.13] - 2026-12-23

### Changed
- Incremented version to 0.2.13.
- Made array and object iteration $O(N)$ instead of $O(N^2)$ by advancing directly over elements while skipping comments.
- Made `at()`, `operator[int]`, and `TJValueArray::remove_at()` $O(1)$ lookup (using a lazily built item-position table when JSON5 comments are present), and updated cached item counts/positions incrementally on insert and remove.
- Co-allocated `TJMember` keys and `TJValueString` text inline with their owning object when created via `set_*()`, `add_string()`, copy, clone, or unescaped parsing (one allocation instead of two, with no object size increase), with a fast-path scanner for unescaped strings and keys.
- Eliminated temporary heap allocations when parsing numbers and hexadecimal literals, and added a fast path for up to 19-digit numbers.

### Added
- `TJValueObject::set(key, TJValue&&)` and `TJValueArray::add(TJValue&&)` overloads to move values into objects and arrays without copying (passing a pointer or lvalue still copies).
- Tests for comment-skipping iterators, `at()` / `remove_at()` with comments, item-count updates, large arrays/objects, moving values, and inline key/string allocations (including wide characters).

## [0.2.12] - 2026-12-16

### Changed
- Replaced `TJDictionary`'s sorted-array `memmove` indices ($O(N^2)$ insertion) with an $O(1)$ open-addressing FNV-1a hash table while preserving insertion order, with a small-object linear fast path ($\le 8$ keys), a lazily built case-insensitive hash index, `std::strcmp` for `char` keys, and an inline ASCII `fast_tolower` helper.
- Shared `parse_options` across DOM nodes via `std::shared_ptr<const parse_options>` (one shared copy per parse, `nullptr` for programmatically created values using default options) and removed the unused `_parse_options` member from `TJMember`, reducing per-node memory footprint by ~3x–4x and eliminating per-node `std::function` copies.
- Optimised `dump()` / `internal_dump()`: replaced per-container heap-allocated indentation with zero-allocation depth-based indentation, formatted integers via a stack buffer, reduced float/exponent formatting to a single allocation, chunked string escaping with `memcpy`, pre-computed separator/quote lengths and initial buffer capacity, removed redundant tail `memset` in `resize_string`, and eliminated $O(N^2)$ `std::find`/lookahead scans during object and array dumping.
- Eliminated all 22 `dynamic_cast` RTTI calls in `TJValue::get_*()` and `TJValueNumber::get_*()` by adding a compact 1-byte `ValueType` tag to `TJValue` and dispatching directly via `static_cast`.
- Replaced `fast_power_of_10` and `get_number_of_digits` loops with $O(1)$ lookup table / threshold checks (and `fast_power_of_16` with a bit-shift), accelerated `string_length` and `copy_string` with `std::strlen`/`std::memchr`/`std::memcpy` when `TJ_USE_CHAR == 1`, and increased `TJList`'s lazy initial capacity from `1` to `8`.

### Fixed
- `TJ_USE_CHAR` 8, 16 and 32 (`char8_t`, `char16_t`, `char32_t`) builds did not compile: `set_string` and `add_string` now take `const TJCHAR*`, parse error messages are widened before being given to the `callback_function`, and `parse_file` / `write_file` convert the path to UTF-8 instead of casting it to `const char*`. `parse_file` now reads the file as raw `TJCHAR` code units, (the same way `write_file` writes them), and the directory check is no longer `char` only.
- Replaced `strcpy` / `fopen` with `memcpy` / `fopen_s` (MSVC) to remove the CRT deprecation warnings.

### Added
- Wide character tests (`tests/testtinyjsonwidechar.cpp`, `TinyJSONWideTests`) and a `Wide Character Tests` GitHub workflow building `TJ_USE_CHAR` 8, 16 and 32 with g++ and 16 with MSVC.

## [0.2.11] - 2026-12-16

### Changed
- Incremented version to 0.2.11.
- Refactored float splitting into a shared `TJHelper::split_float()` helper used by both `try_create_number_from_float()` and `TJValueNumberFloat`.

### Fixed
- Fixed floating-point fraction truncation when creating or dumping floats (e.g. `6.231` being written as `6.23`) by rounding the scaled fraction, carrying into the whole number when rounding reaches `1.0`, and stripping trailing zeros.

## [0.2.10] - 2026-11-24

### Fixed
- Removed [[nodiscard]] warning.

## [0.2.10] - 2026-11-04

### Added
- Warning messages via callback when precision is lost due to truncated whole number or fraction digits (see https://github.com/FFMG/tinyjson/issues/1).

### Changed
- Incremented version to 0.2.10.
- **Breaking Change**: `get_number()` now clamps whole numbers that exceed `long long` range to `LLONG_MAX` or `LLONG_MIN` instead of wrapping around (e.g. `18446744073709551615` used to return `-1`). Use `get_float()` or `dump()` to retrieve the full value (see https://github.com/FFMG/tinyjson/issues/55).
- Better error message when we are trying to cast a value in an array to a float or long, the message helps to locate where the issue might be.

### Fixed
- Fixed a stack buffer overflow when dumping numbers with more than 254 fraction digits by dynamically sizing the buffer (see https://github.com/FFMG/tinyjson/issues/53).
- Fixed silent integer overflows and parsing errors for large numbers and exponents (see https://github.com/FFMG/tinyjson/issues/1, https://github.com/FFMG/tinyjson/issues/54):
  - Whole numbers exceeding `ULLONG_MAX` are converted to exponent notation instead of wrapping around.
  - Fractions are capped at 19 significant digits without wrapping around.
  - Exponents exceeding 32 bits or outside `[-100000, 100000]` are rejected with an out-of-range parse error.
  - Fixed exponent normalisation and shifting for fractions with leading zeros or large offsets (e.g. `0.12e20`, `0.12e30`, `0.1234e-1`).
  - Fixed `fast_power_of_10()` overflow for exponents >= 64.
- Fixed `get_float()` for whole numbers between 2^63 and 2^64-1 returning a negative value, and for fractions with more than 19 digits (see https://github.com/FFMG/tinyjson/issues/54, https://github.com/FFMG/tinyjson/issues/55).
- Fixed undefined behaviour in `get_number()` when negating `LLONG_MIN` (`-9223372036854775808`) and when casting out-of-range floats or exponents to `long long` (see https://github.com/FFMG/tinyjson/issues/55).

## [0.2.9] - 2026-10-29

### Added
- Line and column numbers for all the parse messages, (see https://github.com/FFMG/tinyjson/issues/51). The numbers are 1-based, `'\n'`, `'\r\n'` and a lone `'\r'` each count as a single new line, and `-1, -1` is given when there is no position (e.g. null source, file could not be opened, key not found).
- `TJParseException::line()` and `TJParseException::column()` give the position of the parse error.
- The duplicate key `trace` message now gives the position of the duplicate key.

### Changed
- Incremented version to 0.2.9.
- **Breaking Change**: The `parse_options::callback_function` signature is now `std::function<void(message_type, const TJCHAR*, int line, int column)>`, existing callbacks need the two extra `int` parameters.
- The "We found a value but we expected a comma." error now points to the start of the unexpected value.

## [0.2.8] - 2026-10-15

### Added
- `is_numeric(bool strict = false)` method on `TJValue` and derived classes, including validation that an exponent has at least one digit of its own (e.g. `"1e"` and `"1e+"` are not numeric).

### Changed
- Incremented version to 0.2.8.
- **Breaking Change**: Conformed empty and whitespace-only document parsing to RFC 4627, RFC 7159, RFC 8259, and JSON5 specifications. Parsing empty strings, whitespace-only content, or empty files now returns `nullptr` (or throws `TJParseException` when `throw_exception = true`) instead of fabricating an empty `TJValueString`.
- `TJ::is_valid("")` now correctly returns `false`.

### Fixed
- Fixed inconsistent behaviour where JSON5 returned `nullptr` on empty input while RFC 7159/8259 returned a `TJValueString`.
- Fixed missing `override` specifiers and unused-parameter warnings.
- Cleaned up the CMake files.

## [0.2.7] - 2026-06-27

### Added
- Specific system error message reporting for `TJ::parse_file` on failure (e.g. file not found, access denied, is a directory) including the file path.

## [0.2.6] - 2026-06-20

### Fixed
- Fixed performance bottleneck in serialization and file writing by implementing exponential buffer growth (doubling capacity) during dumps, resolving massive $O(N^2)$ memory reallocation and copying overhead.
- Fixed `get_or` to return the user's given default value rather than the internal `get` function's default value when a key is not found, and changed the key-not-found log level to `trace` instead of generating a `warning` callback.

## [0.2.5] - 2026-06-11

### Added
- Added warning callback trigger when attempting to retrieve non-existent keys in `TJValueObject` using `try_get_string`, `get_*(..)`, or `get<>(..)` methods.

### Changed
- Incremented version to 0.2.5.

## [0.2.4] - 2026-05-20

### Added
- Dictionary-style member access via `operator[]` for `TJValue`.
- Templated `as<T>()` helper method for simplified type casting (e.g., `json["key"].as<int>()`).

### Changed
- Incremented version to 0.2.4.

## [0.2.3] - 2026-05-19

### Added
- Atomic file saving: Implemented a safe save mechanism using temporary `-journal` files to prevent data loss or corruption during writes.
- Explicit `flush()` and `close()` checks for improved reliability during file operations.

### Changed
- Incremented version to 0.2.3.

## [0.2.2] - 2026-05-15

### Added
- Full support for JSON5 (v1.0.0).
- Support for single and multi-line comments in JSON5.
- Support for hexadecimal numbers, leading/trailing decimal points, and explicit plus signs.
- Support for `NaN`, `Infinity`, and `-Infinity`.
- Support for single-quoted strings and multi-line strings.
- Support for trailing commas in objects and arrays.

### Changed
- Incremented version to 0.2.2 to reflect major addition of JSON5 support.
- Split `TJJSON5Numbers` tests for better granularity.

### Fixed
- Fixed `TJValueArray::remove_at` to correctly handle arrays containing comments.

## [0.2.1]

### Added
- Added `remove_at` method to `TJValueArray`.

## [0.2.0]

### Changed
- **Breaking Change**: `get_*` methods no longer take `throw` parameters. Use `parse_options::strict` instead.

## [0.1.4]

### Added
- Added copy and move constructors and assignment operators to `TJValue` and derived classes.

## [0.1.3]

### Added
- Added iterator support for `TJValue`.

## [0.1.2]

### Added
- Added `get` and `set` methods for values and objects.

## [0.1.1]

### Added
- Added various `add(...)` and `set(...)` methods.

## [0.0.1]

### Added
- Initial release with basic RFC 8259 support.
