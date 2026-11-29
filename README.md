# Book Reading Challenge Tracker

A menu-driven C++ console application for tracking reading progress in printed and digital books. This repository carries the same CAP455 minor project forward from CA1 and CA2 into CA3.

## Cumulative project report

The complete CA1–CA3 development report is available at [docs/Book_Reading_Challenge_Tracker_CA3_Report.md](docs/Book_Reading_Challenge_Tracker_CA3_Report.md). It documents the original in-memory CA1 tracker, the CA2 binary persistence extension, the CA3 inheritance and polymorphism upgrade, comparative analysis, testing and submission evidence.

## CA3 features

- Inheritance: ReadingEntry base class with PrintedBookEntry and DigitalBookEntry derived classes.
- Operator overloading: <<, >>, ==, <, and +=.
- Type conversion: operator int() returns progress percentage.
- Dynamic memory: derived entries are created using new and released using delete.
- Polymorphism: virtual type/detail methods and a virtual base destructor.
- Persistent Add, View, Search, Update and Delete operations.
- Update and Delete ask for confirmation before changing stored records.
- Searching uses seekg(); updating a fixed-size record uses seekp().
- CA2 headerless binary records are detected and migrated when the application first loads them.
- Reading progress summary and book-title sorted display.

## Requirements

- C++11-compatible compiler (GCC / MinGW recommended).
- Run the program from the project root because the data path is data/reading_entries.dat.

## Build and run

**Windows PowerShell**

    New-Item -ItemType Directory -Force -Path .\data
    g++ -std=c++11 -Wall -Wextra -pedantic .\src\main.cpp -o .\book_tracker.exe
    .\book_tracker.exe

**Linux / macOS**

    mkdir -p data
    g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o book_tracker
    ./book_tracker

## Automated verification

From the repository root:

    bash tests/run_ca3_tests.sh

This builds the application and operator test harness, verifies persistence and CA2-format migration in isolated workspaces, and runs a menu smoke test for add, confirmed update, cancelled delete, and confirmed delete.

## Repository structure

- src/main.cpp — application source.
- data/ — versioned runtime binary data file.
- docs/ — CA1/CA2 documents plus CA3 report, class design, CA2 review, viva guide and submission checklist.
- tests/ — CA1/CA2 records plus CA3 test harness, script and edge-case matrix.
- .github/workflows/ — automated C++ build and test workflow.

## Data-format note

The application writes fixed-size ReadingEntryRecord structures, not raw C++ objects. The binary header identifies the CA3 record version. Existing CA2 records without a header are migrated to the new layout; legacy entries are retained as printed-book records. Back up any personal data file before trying a new build.

## Submission note

The CA3 test table separates automated checks from manual checks. Do not claim manual cases have passed until you have run them on your own computer and saved genuine evidence. Check the CA2 feedback received from faculty and add the exact comments and the changes made before final submission. Disclose AI assistance as required by the CAP455 guide and be ready to explain and modify the code.
