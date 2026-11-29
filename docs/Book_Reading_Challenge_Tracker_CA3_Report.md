# Book Reading Challenge Tracker — CA3 Implementation Report

**Course:** CAP455 — Object-Oriented Programming using C++  
**Academic session:** 2026–27  
**Assessment phase:** CA3 — Reuse & Delete  
**Project:** Book Reading Challenge Tracker

## 1. Project overview

Book Reading Challenge Tracker is a menu-driven C++ console application for maintaining reading records. Each record stores an Entry ID, reader name, book title, author, reading challenge, pages read, and total pages. It also calculates progress percentage and reading status.

CA3 extends the CA2 persistent application. It does not replace the project or introduce an unrelated application.

## 2. CA3 objectives

The implementation adds the Units IV–V concepts specified in the CAP455 CA3 guide:

1. A base class with at least two derived classes.
2. Overloaded <<, >>, ==, <, and an additional operator.
3. A type-conversion operator.
4. Dynamic allocation and release with new and delete.
5. Virtual functions and a virtual destructor.
6. Safe update and delete operations with user confirmation.
7. An edge-case test table and automated verification harness.

## 3. Class design

ReadingEntry is the base class containing the common reading fields and progress operations.

PrintedBookEntry derives from ReadingEntry and stores the book's shelf location.

DigitalBookEntry derives from ReadingEntry and stores the digital file format, such as PDF or EPUB.

The derived classes override virtual functions that return and update their type-specific information. The base destructor is virtual so derived instances can safely be destroyed through ReadingEntry*.

See CA3_Class_Diagram.md for the class relationship diagram.

## 4. Operator overloading and type conversion

| C++ feature | Implementation purpose |
|---|---|
| operator<< | Displays common and derived reading-entry information. |
| operator>> | Reads the common record fields from an input stream. |
| operator== | Compares records using the unique Entry ID. |
| operator< | Compares records by book title; used for sorted display. |
| operator+= | Adds pages read while preventing progress beyond total pages. |
| operator int() | Converts an entry to its progress percentage. |

## 5. Dynamic memory and polymorphism

The menu application maintains a fixed array of base-class pointers. It creates a PrintedBookEntry or DigitalBookEntry dynamically according to the selected type. Virtual functions provide the type-specific information while the program handles entries through the base-class interface.

Every dynamically allocated entry is released with delete, including when the application exits. The virtual destructor ensures correct destruction through a base-class pointer.

## 6. Persistence, update and delete

The CA2 fixed-size binary storage approach is retained. CA3 records include the original common fields, a type identifier, and one extra-information field. A small file header stores the file signature and version.

Headerless CA2 records are detected during loading and migrated to the CA3 record format. Legacy records are retained as printed-book entries, with the extra-information value "Migrated from CA2".

Searching continues to use seekg(). Updating writes the selected fixed-size record at its existing file position using seekp(), but only after the user confirms. Entry ID remains the unique key and cannot be changed during an update.

Deletion also requires confirmation. The program writes all non-selected records to a temporary file, checks the write, then replaces the original data file using a backup/rename step. The in-memory pointer is deleted and the array is shifted only after the file replacement succeeds.

## 7. Validation and testing

The program checks required text fields, fixed storage capacities, page limits, duplicate Entry IDs, record type values, and binary-file record boundaries.

The automated test harness verifies operator behaviour, inheritance, type conversion, polymorphic deletion, new-format persistence, seekg() search, seekp() update, delete-by-rewrite, and migration from the CA2 record layout. The shell test also exercises the menu for add, confirmed update, cancelled delete, and confirmed delete.

See ../tests/CA3_Test_Cases.md for the edge-case matrix. Cases labelled manual-pending still need to be executed on the student's own computer and supported by genuine screenshots.

## 8. Build and run

Compile from the repository root.

Windows PowerShell:

    g++ -std=c++11 -Wall -Wextra -pedantic .\src\main.cpp -o .\book_tracker.exe
    .\book_tracker.exe

Linux / macOS:

    g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o book_tracker
    ./book_tracker

Run the automated test suite:

    bash tests/run_ca3_tests.sh

Run the application from the repository root so the relative path data/reading_entries.dat resolves correctly.

## 9. Limitations and next phase

The CA3 version retains a fixed maximum of 100 records and a fixed-size binary record layout. It does not yet implement the CA4 requirements such as a full CRUD-integrated menu with custom exceptions, function/class templates, STL vector/list algorithms, or an advanced backup / CSV / undo feature.

## 10. Academic integrity and demonstration

The CAP455 Quick Guide states that this is individual work, that AI tools are for learning and clarification, and that such use must be disclosed in the report. The student must inspect, understand, explain, and be able to modify every submitted line, and must follow the course's disclosure requirements.

Before submission, run the manual-pending test cases, add genuine screenshots, verify any faculty feedback from the CA2 demonstration, and practise explaining the class hierarchy, overloaded operators, type conversion, file migration, seekg(), seekp(), confirmation flow, and memory cleanup.
