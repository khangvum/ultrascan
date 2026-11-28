# UltraScan

A **_C++23 Windows console application_** for analyzing directory contents, with **_usage mode_** to group files by extension and report their counts and total sizes, and **_grep mode_** to search file contents with a regular expression.

[![C++ Release Build](https://github.com/khangvum/ultrascan/actions/workflows/release.yml/badge.svg)](https://github.com/khangvum/ultrascan/actions/workflows/release.yml)
[![Security Scan](https://github.com/khangvum/ultrascan/actions/workflows/security.yml/badge.svg)](https://github.com/khangvum/ultrascan/actions/workflows/security.yml)

## Features

- Groups files by **_extension_**, reporting the total file count and cumulative size for each extension.
- Filters extensions with a **_regular expression_** in usage mode.
- Searches file contents with **_regular expressions_** in grep mode, with an optional extension filter.
- Shows **_color-coded_** results and optional scan details.
- Uses a **_thread pool_** to scan directories and files concurrently.

## Modern File Management with `<filesystem>`

`ultrascan` uses the C++ **_filesystem_** library to traverse directories, identify regular files, and retrieve file metadata. The scanners use permission-skipping options and error codes to handle inaccessible entries and metadata reads.

## Performance Optimization with Thread Pooling

The custom `ThreadPool` selects an implementation based on the platform:

- **Win32ThreadPool:** Uses native Win32 worker threads on Windows.
- **Cpp20ThreadPool:** Uses C++20 `std::jthread` workers when Win32 is unavailable.

The application uses the selected thread pool to parallelize work in each mode:

- **Usage mode:** Scans directories concurrently and aggregates file counts and sizes locally before merging results.
- **Grep mode:** Searches eligible files concurrently.

## 💻 Usage

```text
Usage: ultrascan <mode> [arguments]
modes:
        usage   list file usage grouped by extension
        grep    search files for a regular expression
```

Run `ultrascan --help` for the mode list, `ultrascan usage --help` for usage options, or `ultrascan grep --help` for grep options.

### 📊 File Usage

```text
Usage: ultrascan usage [--help] [-hdrsvb(x regex)] [folder]
switches:
        h       help
        d       reverse the order of listing
        r       suppress recursion
        s       sort by file sizes
        v       verbose
        b       benchmark
        x       filter with a regular expression

folder
        starting folder or current folder if not specified
```

For example, `ultrascan usage -v C:\Projects` reports extension totals and lists sample file paths.

### 🔎 Grep

```text
Usage: ultrascan grep [--help] [-hv] <folder> <regex> [extensions]
switches:
        h       help
        v       show scanned directories, files, and matches

folder
        directory to search recursively
regex
        regular expression to match against file contents
extensions
        optional dot-separated list, for example .cpp.hpp
        defaults to .txt when omitted
```

For example, `ultrascan grep -v C:\Projects "TODO|FIXME" .cpp.hpp` searches C++ source and header files for either expression.
