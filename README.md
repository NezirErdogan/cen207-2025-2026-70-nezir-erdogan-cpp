# Legal Case Tracker (C++)

A console app for managing legal cases, built on data structures written from scratch. Users register and log in, record cases, get a hearing date assigned automatically, and search or sort what they have stored.

Team project for CEN207 Data Structures at Recep Tayyip Erdoğan University. The same app also exists [in Java](https://github.com/NezirErdogan/cen207-2025-2026-70-nezir-erdogan-java).

## What it does

- Adds, browses and deletes cases, and restores the last deleted one.
- Gives each new case the first free hearing date in its calendar.
- Lists cases by hearing date or by ID.
- Creates case documents and searches them by title or by case ID.
- Keeps cases and documents in binary files between runs.

## Data structures and algorithms

| Used for | Structure or algorithm |
| --- | --- |
| Placing case IDs | Hash table with a choice of quadratic probing, progressive overflow, linear probing or double hashing |
| Finding a case by ID | Hash table |
| Listing cases by ID | B+ tree |
| Listing cases by hearing date | Heap sort |
| Browsing cases back and forth | Doubly linked list |
| Browsing plaintiffs | XOR linked list |
| Undoing a deletion | Stack |
| Booking hearing dates | Sparse matrix |
| Searching document titles | Knuth–Morris–Pratt |
| Finding related case types | Graph with breadth-first and depth-first search |
| Encoding passwords | Huffman tree with a min-heap |

## Build and run

You need CMake 3.12+, a C++11 compiler and Git. GoogleTest comes as a submodule.

**Linux** (also needs Ninja)

```bash
git clone --recurse-submodules https://github.com/NezirErdogan/cen207-2025-2026-70-nezir-erdogan-cpp.git
cd cen207-2025-2026-70-nezir-erdogan-cpp
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-include cstdint"
cmake --build build
./build/build/Release/legalcaseapp
```

The `-include cstdint` flag is needed on recent GCC versions, because one source file uses `uintptr_t` without including its header.

**Windows:** `7-build-app-windows.bat` runs the full build with Visual Studio, including tests, coverage and documentation. The numbered scripts before it install the tools it needs.

## Tests

```bash
ctest --test-dir build --output-on-failure
```

There are 98 GoogleTest tests. The [GitHub Actions workflow](.github/workflows/cpp.yml) is set up to build and test on Windows, Linux and macOS.

## Code layout

```
src/
  legalcase/     Data structures, algorithms and menus
  legalcaseapp/  Program entry point
  utility/       Shared helpers
  tests/         GoogleTest tests
```

## Known limits

- The menu entries "Cases That May Be Connected" and "Cases That May Arise" are not connected yet. The graph code behind them exists.
- Huffman coding is there to practise the algorithm. It does not protect passwords, so do not use a real one.

## Team

Nezir Erdoğan, Miray Tiryaki and Öznur Beyazpınar.
