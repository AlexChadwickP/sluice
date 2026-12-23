# Sluice

[![CI](https://github.com/AlexChadwickP/sluice/actions/workflows/ci.yml/badge.svg)](https://github.com/AlexChadwickP/sluice/actions/workflows/ci.yml)

A small query engine for CSV files, written from scratch in C++20. It is inspired by KQL, the query language behind Azure Log Analytics.

The goal is to run queries like this on local files:

```
transactions.csv
| where Category == "Groceries"
| take 50
| project Date, Name, Amount
```

**Status:** early. The operators below work from C++. The query language itself doesn't exist yet.

## What works today

| Operator | What it does |
| --- | --- |
| `take` | Keeps the first N rows |
| `project` | Keeps the columns you ask for, in the order you ask for them |
| `where_equals` | Keeps the rows where a column equals some text |

Each operator takes a document and returns a new one, so they chain together:

```cpp
const auto doc = sluice::parse(text);
const auto groceries = sluice::where_equals(doc, "Category", "Groceries");
const auto result = sluice::project(sluice::take(groceries, 50), {"Date", "Name", "Amount"});
```

The CSV parser handles quoted fields, escaped quotes (`""`), line breaks inside quotes, empty fields and Windows line endings.

## Build and test

You need CMake 3.24 or later and a C++20 compiler. GoogleTest is downloaded automatically.

```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

CI builds and tests every push on Linux (GCC) and macOS (Clang), with the address and undefined behaviour sanitizers switched on.

## Known limitations

- Every value is text, so `"050"` and `"50"` are not equal.
- The whole file is read into memory, even for `take`.
- Blank lines are skipped.
- Rows with the wrong number of cells, and quotes that never close, are not reported as errors.