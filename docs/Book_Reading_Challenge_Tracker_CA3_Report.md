# BOOK READING CHALLENGE TRACKER
## CA3 Cumulative Project Report — CA1 + CA2 + CA3

**Course:** CAP455 — Object-Oriented Programming using C++  
**Programme:** MCA | **Institution:** Lovely Professional University  
**School:** School of Computer Application | **Session:** 2026–27  
**Submitted by:** Yash Jadhav  
**Registration Number:** [Enter official registration number]  
**Roll Number:** [Enter official roll number]  
**Faculty Guide:** [Confirm faculty guide]  
**Submission Date:** 29 November 2026  
**Project Type:** Individual academic project  
**Repository:** https://github.com/Yash1245y/Book_Reading_Challenge_Tracker  
**CA3 Branch:** https://github.com/Yash1245y/Book_Reading_Challenge_Tracker/tree/ca3-inheritance-operators-update-delete  
**Pull Request:** https://github.com/Yash1245y/Book_Reading_Challenge_Tracker/pull/1

---

## Abstract

Book Reading Challenge Tracker is a menu-driven C++ console application developed through three continuous assessment stages. CA1 established the ReadingEntry domain class and basic in-memory operations. CA2 extended the same application with fixed-size binary storage, persistence after restart, file-based search and progress updates. CA3 retains these foundations and adds printed and digital book types through inheritance, runtime polymorphism, operator overloading, user-defined type conversion, dynamic memory management, full-record update and confirmed deletion.

This is a cumulative report. It explains how one project evolved from CA1 to CA2 to CA3, which features were retained, why the architecture changed and how the final application works. The report distinguishes automated tests that passed in GitHub Actions from manual checks that still require execution on the student's own computer. Student-identification details not confirmed by the repository are left as editable fields.

## Table of Contents

1. Introduction and Project Overview
2. Project Development History: CA1 to CA3
3. CA1 Implementation — Initial In-Memory Application
4. CA2 Implementation — Binary File Persistence
5. CA3 Implementation — Inheritance and Advanced OOP
6. System Architecture and Data Storage Design
7. Application Workflow and Functional Modules
8. Testing, Verification and Results
9. CA1, CA2 and CA3 Comparative Analysis
10. Limitations and Future Enhancements
11. Conclusion and Learning Outcomes
12. Repository, Build and User Instructions
Appendix A — Important Code Concepts
Appendix B — Evidence and Pending Work
Appendix C — Academic Integrity and AI Assistance

---

# 1. Introduction and Project Overview

## 1.1 Introduction

Reading challenges encourage readers to set targets, track completed pages and finish books within a defined period. When multiple books or readers are involved, maintaining the information manually can make it difficult to retrieve a record, calculate progress or identify completed and unfinished books.

Book Reading Challenge Tracker provides a structured way to maintain reading records. Each record contains an Entry ID, reader name, book title, author, challenge name, pages read and total pages. The program calculates the progress percentage and reading status from the stored page values.

The application is implemented in C++ as a console-based menu program. Its development is divided into CA1, CA2 and CA3. Each phase extends the same project and preserves its earlier domain and core functionality.

## 1.2 Problem Statement

A manual register or an application that stores data only in memory has limitations. Records may be lost when the program closes, searching becomes inconvenient as the collection grows, and users need a controlled way to update or remove incorrect records. A reading tracker also needs validation so page counts remain meaningful and Entry IDs remain unique.

The project addresses these problems progressively. CA1 establishes the reading-record model and in-memory operations; CA2 introduces persistent binary storage; CA3 adds multiple book types, polymorphic behaviour, overloaded operators and safer record modification.

## 1.3 Aim and Objectives

**Aim:** To design and develop a C++ application that maintains reading challenge records and demonstrates the progressive application of object-oriented programming, file handling, persistence, inheritance, polymorphism, operator overloading, type conversion and dynamic memory management.

**Objectives:**
- Create and maintain reading records using a unique Entry ID.
- Validate required text fields and page values.
- Calculate reading progress and status.
- Preserve records after the application is closed.
- Search persistent records using fixed-record file positioning.
- Extend the model to support printed and digital books.
- Apply inheritance and runtime polymorphism through a common base class.
- Demonstrate stream, comparison, arithmetic-assignment and conversion operators.
- Allocate and release derived objects dynamically.
- Support confirmed full-record updates and deletion.
- Preserve compatible CA2 records through migration.

## 1.4 Intended Users and Scope

The application is intended for an individual reader, student or reading-challenge coordinator who wants to record book details and monitor progress locally. It is a single-user console application. Authentication, network access, database connectivity, simultaneous editing and a graphical user interface are outside the current scope.

The project includes record creation, viewing, searching, updating, deletion, progress summaries, title-sorted display, fixed-size binary persistence and printed/digital book details. It does not implement an online reading platform, automatic book metadata retrieval or cloud synchronisation.

## 1.5 Technologies Used

| Technology | Purpose |
|---|---|
| C++11 | Programming language and OOP implementation |
| Standard C++ string and stream libraries | Text handling and input/output |
| fstream / ifstream / ofstream | Binary file operations |
| Fixed-size structures | Persistent record representation |
| GCC / MinGW | Compilation and local execution |
| Git and GitHub | Version history and branch-based development |
| GitHub Actions | Automated build and test execution |

---

# 2. Project Development History: CA1 to CA3

## 2.1 Continuous Development

The three assessments represent successive stages of the same Book Reading Challenge Tracker. The project was not discarded and recreated for CA3. The original ReadingEntry domain, unique Entry ID, reading-progress calculations, validation and menu-driven interaction were carried forward and extended.

| Phase | Development stage | Main outcome |
|---|---|---|
| CA1 | Design and in-memory functionality | ReadingEntry class and basic in-memory record operations |
| CA2 | Persistence and file operations | Binary storage, restart persistence, file search and progress update |
| CA3 | Reuse, inheritance and safer record management | Printed/digital types, polymorphism, operators, conversion, dynamic allocation, full update and delete |

## 2.2 Development Timeline from Repository History

| Date | Phase | Repository evidence |
|---|---|---|
| 06 November 2026 | CA1 | Initial source and sample run committed |
| 18 November 2026 | CA2 | Binary file support and validation committed |
| 29 November 2026 | CA3 | Inheritance, operators, polymorphism and safe CRUD added on the CA3 branch |

These dates are repository commit milestones and are not necessarily the dates of classroom demonstrations.

## 2.3 Why the Architecture Changed

CA1 stored up to 100 ReadingEntry objects in a fixed in-memory array. This was sufficient for the initial assessment, but the records disappeared after program termination. CA2 introduced a separate fixed-size record structure and binary storage. This allowed the program to reload saved entries and use file positioning for searching and updating.

CA3 required advanced object-oriented features and safer record management. A single concrete ReadingEntry class could not represent printed and digital books with their own additional information. The CA3 design therefore keeps ReadingEntry as a common base class and adds PrintedBookEntry and DigitalBookEntry. A fixed array of base-class pointers allows the application to handle both derived types through one interface.

The binary file also needed to store the entry type and type-specific information. CA3 adds a versioned header and an extended fixed-size record. A migration path detects the older headerless CA2 record layout and converts compatible records into CA3 printed-book entries.

## 2.4 Continuity and Reuse

The following features remain part of CA3:
- The reading-record domain and common fields.
- Entry ID as the unique record key.
- Progress percentage and reading-status calculations.
- Required-field and page-range validation.
- The 100-record capacity limit.
- Fixed-size binary storage rather than writing raw objects containing std::string.
- seekg() for record search and seekp() for fixed-size record update.
- Restart persistence and the existing data-file location.

CA3 extends these features rather than replacing them with an unrelated application.

---

# 3. CA1 Implementation — Initial In-Memory Application

## 3.1 Objective and Class Design

CA1 established the basic Book Reading Challenge Tracker. The main purpose was to model a reading record using a C++ class and provide the basic operations needed to create, display and search records.

The original ReadingEntry class contained the following private data:

| Data member | Type | Purpose |
|---|---|---|
| entryId | std::string | Unique record identifier |
| readerName | std::string | Reader name |
| bookTitle | std::string | Book title |
| authorName | std::string | Author |
| challengeName | std::string | Reading challenge or group |
| pagesRead | int | Pages completed |
| totalPages | int | Total pages in the book |
| totalEntries | static int | Class-level entry counter |

Public member functions controlled initialisation and access.

## 3.2 OOP Concepts Demonstrated in CA1

- **Class and objects:** ReadingEntry defines the structure and behaviour of a reading record; individual objects represent books being tracked.
- **Encapsulation:** Private data members prevent direct external modification.
- **Static member:** totalEntries belongs to the class and is accessed through a static member function.
- **Inline functions:** Getter functions provide controlled access to record details.
- **Friend function:** displayEntry() accesses private data to format a record for output.
- **std::string:** Text fields support values containing spaces.
- **this pointer:** setDetails() uses this-> to refer to the current object's members.
- **Array of objects:** ReadingEntry entries[MAX_BOOKS] stores up to 100 records in memory.
- **Pointers:** A pointer refers to an array element during insertion and search/display operations.

## 3.3 CA1 Functionalities

1. Add a reading record.
2. View all reading records.
3. Search a record by Entry ID.
4. View the reading challenge summary.
5. Exit the application.

Progress was calculated as (pagesRead × 100) / totalPages. The status was Not Started when pagesRead was zero, Completed when pagesRead equalled totalPages, and In Progress otherwise.

## 3.4 Input Validation

The CA1 implementation checked required text fields, duplicate Entry IDs, numeric input and page boundaries. Total pages had to be between 1 and 10,000. Pages read had to be between zero and the total page count. The collection was limited to 100 entries.

## 3.5 Storage Limitation and Outcome

All records existed in memory only. When the program terminated, the array was destroyed and the records were lost. The application had no persistent data file, no file-based search, no update operation and no delete operation.

CA1 established the domain model, encapsulation, validation rules, basic menu and reading-progress calculations. These became the foundation for later phases.

---

# 4. CA2 Implementation — Binary File Persistence

## 4.1 Objective

CA2 extended the existing CA1 program to store records permanently. The key change was the introduction of binary file handling while retaining the same ReadingEntry fields and progress behaviour.

## 4.2 Constructor and Destructor Development

The CA2 source added or formalised object lifecycle support through:
- Default constructor — creates an empty ReadingEntry object.
- Parameterised constructor — initialises an object with supplied reading details.
- Copy constructor — creates a new object from an existing ReadingEntry.
- Destructor — performs object-lifecycle cleanup and updates the live-object count.

These operations were added while retaining the existing class and its data members.

## 4.3 Separate Binary Record Structure

The application class contains std::string members. Writing the raw memory of such an object directly to a binary file would not provide a suitable persistent record representation. CA2 therefore introduced a separate fixed-size ReadingEntryRecord structure.

| Field | Storage | Purpose |
|---|---|---|
| entryId | char[32] | Entry identifier |
| readerName | char[64] | Reader name |
| bookTitle | char[128] | Book title |
| authorName | char[64] | Author name |
| challengeName | char[64] | Challenge name |
| pagesRead | int | Pages completed |
| totalPages | int | Total pages |

Text was copied into bounded character arrays before writing. Field capacity was checked to prevent silent truncation.

## 4.4 Binary File Operations

The CA2 data file was data/reading_entries.dat. The application used binary file streams to append records, load saved records and inspect fixed-size records. The maximum capacity remained 100 records.

## 4.5 Searching with seekg()

The program searched the binary file by moving the input position to each fixed-size record. seekg() moved the get position, and the selected record was read for comparison with the requested Entry ID. Search therefore changed from an in-memory-only operation to a file-backed operation.

## 4.6 Updating with seekp()

CA2 added an update operation for the pages-read value. It found the record position and used seekp() to move the output position to the pagesRead field inside the fixed-size record. Only the progress field was overwritten. This was a targeted update, not a complete edit of all record details.

## 4.7 Persistence After Restart

At startup, the program loaded binary records into the in-memory collection. Newly added records were appended to the data file. After the application closed, records remained in the file and were available during the next execution.

## 4.8 CA2 Verification Record

The repository's CA2 test plan records these scripted checks as passed:
- C++11 compilation with warning flags.
- Adding a valid record.
- Restarting and loading the saved record.
- Searching an existing Entry ID using seekg().
- Updating pages read using seekp().
- Restarting after the update and confirming the new page value remained saved.

Other cases, including missing IDs, duplicate IDs, invalid values, over-capacity text, missing data directory and the 100-record capacity boundary, were marked for manual verification. They are not presented as passed tests.

## 4.9 CA2 Limitations Carried into CA3

CA2 improved persistence but retained a single concrete ReadingEntry type. The update operation was limited to pagesRead. The application did not yet support a printed/digital inheritance hierarchy, runtime polymorphism, the required operator overloads, user-defined type conversion, dynamic object ownership or deletion.

---

# 5. CA3 Implementation — Inheritance and Advanced OOP

## 5.1 Objectives

CA3 extends the existing persistent tracker with advanced OOP concepts and safer record management:
- Introduce one common base class and at least two derived classes.
- Demonstrate runtime polymorphism and function overriding.
- Implement stream and comparison operator overloading.
- Add an additional useful operator and a type-conversion operator.
- Use dynamic memory allocation and deallocation.
- Support full-record update and confirmed deletion.
- Preserve compatible CA2 data through migration.

## 5.2 Base Class: ReadingEntry

ReadingEntry is the common base class. It stores the fields shared by all reading records: Entry ID, reader name, book title, author, challenge name, pages read and total pages. It provides common progress calculations, accessors, operator overloads and conversion to the fixed-size storage record.

Its destructor is virtual so a derived object can be deleted safely through a pointer to the base class.

## 5.3 Derived Class: PrintedBookEntry

PrintedBookEntry publicly inherits from ReadingEntry. It reuses all common reading information and adds shelfLocation as its specific data member. It overrides getEntryType(), getExtraInfo() and setExtraInfo() to identify and manage the shelf location.

## 5.4 Derived Class: DigitalBookEntry

DigitalBookEntry publicly inherits from ReadingEntry. It reuses the common fields and adds fileFormat, such as PDF or EPUB. It overrides the same virtual functions to return and update digital-book information.

## 5.5 Runtime Polymorphism and Virtual Destructor

The application stores records in an array of ReadingEntry pointers. A pointer may refer to a PrintedBookEntry or DigitalBookEntry object. When virtual functions are called through the base pointer, the implementation belonging to the actual derived object is selected at runtime.

The base class declares a virtual destructor. This is important because derived objects are allocated dynamically and stored in base-class pointers. Deleting an object through a ReadingEntry pointer invokes the correct derived destruction chain.

## 5.6 Operator Overloading

| Operator | Project behaviour |
|---|---|
| << | Displays a reading entry, including type-specific information |
| >> | Reads common reading fields from an input stream |
| == | Compares two entries using the unique Entry ID |
| < | Compares entries by book title for sorted display |
| += | Adds pages read while checking the total-page limit |
| operator int() | Converts an entry to its progress percentage |

The additional += operator is directly related to reading progress. If an increment would produce a page count greater than totalPages, the operation throws std::out_of_range.

## 5.7 User-Defined Type Conversion

The conversion operator operator int() const returns the progress percentage. This permits an entry to be converted to an integer when a percentage value is required.

## 5.8 Dynamic Memory Management

The CA3 application creates selected entry types dynamically using new. The base-class pointer array stores the resulting addresses. delete is used when an entry is removed and when the program releases remaining entries at shutdown. The program also maintains a live-object counter for testing object lifecycle behaviour.

## 5.9 Full-Record Update

CA2 updated only the pagesRead field. CA3 extends this to full-record editing. The application locates the selected record, collects replacement values, validates the proposed record and asks for confirmation. The Entry ID remains the unique key. After confirmation, the complete fixed-size record is rewritten at its existing position using seekp(). If the user cancels, the original record remains unchanged.

## 5.10 Confirmed Delete

CA3 adds deletion. The application asks the user to confirm the operation. It writes the records that should remain into a temporary file, checks the write, and then replaces the active data file using a backup/rename sequence. The in-memory collection is changed only after the file replacement succeeds.

## 5.11 Sorted Display and Menu

The application can display entries sorted by book title using the less-than operator. The CA3 menu is:

| Option | Operation |
|---|---|
| 1 | Add reading record |
| 2 | View all reading records |
| 3 | Search record by Entry ID |
| 4 | Update reading record |
| 5 | Delete reading record |
| 6 | View challenge summary |
| 7 | View records sorted by book title |
| 0 | Exit |

The add workflow allows the user to choose the entry type and enter the additional shelf-location or digital-format information.

---

# 6. System Architecture and Data Storage Design

## 6.1 Overall Architecture

The CA3 application has four logical parts:
1. Domain model — ReadingEntry, PrintedBookEntry and DigitalBookEntry.
2. Application operations — add, view, search, update, delete, summary and sorted display.
3. Validation and conversion — input validation, field-capacity checks and conversion between objects and fixed-size records.
4. Persistence — versioned binary file, header verification, legacy migration and safe file replacement.

## 6.2 Class Relationship

                    ReadingEntry
             (common reading information)
                         |
              +----------+----------+
              |                     |
      PrintedBookEntry       DigitalBookEntry
      shelfLocation           fileFormat
      getEntryType()          getEntryType()
      getExtraInfo()           getExtraInfo()
      setExtraInfo()           setExtraInfo()

PrintedBookEntry and DigitalBookEntry publicly inherit from ReadingEntry.

## 6.3 Object and Pointer Relationship

The main application maintains an array of base-class pointers with a maximum of 100 entries. Each pointer refers to an object created as the selected concrete type. The base-class interface provides common access while virtual functions provide type-specific details.

## 6.4 CA3 Binary Record Structure

The CA3 file uses a small header and a fixed-size record. The header contains a signature and data version. The record stores the common fields, a type tag and an additional-information field.

| Field | Storage | Meaning |
|---|---|---|
| entryId | char[32] | Unique record key |
| readerName | char[64] | Reader |
| bookTitle | char[128] | Book title |
| authorName | char[64] | Author |
| challengeName | char[64] | Challenge |
| pagesRead | int | Completed pages |
| totalPages | int | Total pages |
| entryType | char[16] | PRINTED, DIGITAL or GENERAL |
| extraInfo | char[64] | Shelf location or file format |

The file header uses signature BRCTCA3 and version 3.

## 6.5 CA2-to-CA3 Data Migration

The CA2 file contains headerless fixed-size records. When CA3 loads a file without the CA3 signature, it checks whether the file size is a valid multiple of the legacy record size. Compatible records are read, validated and converted to PrintedBookEntry objects. Their extra information is set to Migrated from CA2.

The migrated entries are then saved using the CA3 header and record format. Migration is performed when the CA3 application first loads the legacy file. A backup of personal data should be retained before testing a new build.

## 6.6 Why Application Objects Are Not Written Directly

ReadingEntry contains std::string members and virtual behaviour. Its in-memory object representation is not a stable fixed-size file record. The program therefore converts each object into a separate structure made of bounded character arrays, integers and a type tag before writing it to disk.

---

# 7. Application Workflow and Functional Modules

## 7.1 Startup and Loading

The application checks or creates the data file, reads its header and validates the format. A valid CA3 file is loaded record by record. A compatible headerless CA2 file is migrated. Unsupported versions, incomplete records or invalid stored data cause loading to fail rather than silently accepting partial records.

## 7.2 Add Record

The user selects a printed or digital book type. The program collects common reading fields and the type-specific field. It checks required text, field capacities, page limits, collection size and duplicate Entry IDs. A valid record is converted to the fixed-size representation and appended to the binary file.

## 7.3 View and Search

The view operation iterates over the base-class pointer collection and displays common and derived details, progress percentage and reading status. Search accepts an Entry ID and scans fixed-size records using seekg(). A not-found message is displayed when no matching record exists.

## 7.4 Update

The user selects a record by Entry ID. The application accepts updated common fields and type-specific details, validates them and requests confirmation. If confirmed, it writes the complete fixed-size record at the located file position using seekp() and updates the in-memory object.

## 7.5 Delete

The user selects a record and confirms deletion. The application writes the remaining entries to a temporary file and replaces the active file after successful checks. The deleted object is released and the pointer collection is compacted only after successful persistence.

## 7.6 Summary and Sorted Display

The summary reports total reading records, completed books, in-progress books, not-started books, pages read and total pages across the collection. The sorted view orders records by book title using the overloaded less-than operator.

---

# 8. Testing, Verification and Results

## 8.1 Testing Approach

Testing is divided into automated and manual checks. The automated suite compiles the application and a C++ test harness, runs operator and persistence tests in isolated working directories, and performs a menu-level smoke test. Manual checks must be executed on the student's own computer and supported with genuine terminal evidence.

## 8.2 Automated Test Results

The repository's CA3 edge-case test table records these automated cases as passed by GitHub Actions:

| Test ID | Scenario | Result |
|---|---|---|
| CA3-01 | Compile with C++11 warning flags | Passed |
| CA3-02 | Create printed and digital entries | Passed |
| CA3-03 | Equality comparison by Entry ID | Passed |
| CA3-04 | Less-than comparison by title | Passed |
| CA3-05 | Stream insertion and extraction | Passed |
| CA3-06 | Conversion to integer progress percentage | Passed |
| CA3-07 | Valid pages-read increment | Passed |
| CA3-08 | Reject increment beyond total pages | Passed |
| CA3-09 | Delete derived object through base pointer | Passed |
| CA3-10 | Save and reload both derived types | Passed |
| CA3-11 | Search record using seekg() | Passed |
| CA3-12 | Update record using seekp() | Passed |
| CA3-13 | Delete selected record while retaining another | Passed |
| CA3-14 | Migrate headerless CA2 data | Passed |
| CA3-15 | Menu add, confirmed update, cancelled delete and confirmed delete | Passed |
| CA3-22 | Cancel deletion and retain the record | Passed |

## 8.3 Manual Tests Pending

The following cases remain marked pending in the repository and must not be described as passed until they are run locally:
- Duplicate Entry ID through the menu.
- Blank text, alphabetic numeric input, negative values and pages greater than total pages.
- Text fields at or beyond binary storage capacity.
- Attempt to add the 101st record.
- Corrupt or truncated data file.
- Cancelled update and confirmation behaviour on the target computer.

The exact cases and expected results are listed in tests/CA3_Test_Cases.md.

## 8.4 Build and Automated Test Commands

The test script is run from the repository root:

    bash tests/run_ca3_tests.sh

The application and test harness are compiled using:

    g++ -std=c++11 -Wall -Wextra -pedantic

## 8.5 Continuous Integration Evidence

The GitHub Actions workflow named CAP455 CA3 Build and Tests completed successfully on 29 November 2026.

Workflow run: https://github.com/Yash1245y/Book_Reading_Challenge_Tracker/actions/runs/46288284481

This result verifies the automated build and test workflow. It does not replace manual testing, a classroom demonstration or a viva.

## 8.6 Screenshot Evidence

No genuine local Windows terminal screenshots were available in the repository when this report was prepared. Screenshots should be inserted after running the application and manual tests on the student's own computer. Do not use fabricated terminal images or treat the sample output file as evidence for tests that were not actually run.

---

# 9. CA1, CA2 and CA3 Comparative Analysis

| Feature | CA1 | CA2 | CA3 |
|---|---|---|---|
| Main class | ReadingEntry | ReadingEntry | ReadingEntry base class |
| Book types | One general entry type | One general entry type | PrintedBookEntry and DigitalBookEntry |
| Encapsulation | Implemented | Retained | Retained |
| Static member | totalEntries | Retained; lifecycle counter added | Retained with live-object tracking |
| Inline getters | Implemented | Retained | Retained |
| Friend display | Implemented | Retained | Stream operators are friends |
| std::string fields | Implemented | Retained | Retained |
| this pointer | Used in setDetails() | Retained | Retained |
| Array / collection | Fixed array of 100 objects | Fixed array of 100 objects | Fixed array of 100 base-class pointers |
| Constructors | Default constructor | Default, parameterised and copy constructors | Base and derived constructors |
| Destructor | Not present in CA1 baseline | Destructor added | Virtual base destructor |
| Input validation | Implemented | Extended for binary storage | Extended for type-specific and loaded-record validation |
| Storage | In-memory only | Fixed-size binary file | Versioned binary file with type tag |
| Persistence after restart | Not available | Available | Available |
| Search | In-memory search | File search with seekg() | File search with seekg() |
| Update | Not available | Pages-read field only, using seekp() | Full-record update after confirmation |
| Delete | Not available | Not available | Confirmed delete with temporary-file replacement |
| Inheritance | Not implemented | Not implemented | Implemented |
| Runtime polymorphism | Not implemented | Not implemented | Implemented through virtual functions |
| Operator overloading | Not implemented | Not implemented | <<, >>, ==, < and += |
| Type conversion | Not implemented | Not implemented | operator int() |
| Dynamic allocation | Pointer-based access to array objects | Pointer-based access to array objects | new/delete for base and derived objects |
| Data migration | Not applicable | Initial persistent format | CA2 headerless records migrated to CA3 |

## 9.1 Overall Progress

CA1 established what a reading record is and how the application can manage it in memory. CA2 made the records persistent and introduced file-based search and progress update. CA3 changed the object model so the same tracker can represent different kinds of books and added more complete record management.

    CA1: In-memory tracker
       ↓
    CA2: Persistent tracker
       ↓
    CA3: Polymorphic tracker with full update and delete

---

# 10. Limitations and Future Enhancements

## 10.1 Current Limitations

- The application is console-based and local to one computer.
- The collection has a fixed maximum of 100 records.
- The binary format uses fixed-size fields and is intended for this project environment.
- There is no database backend or multi-user concurrency.
- There is no online book catalogue or automatic metadata retrieval.
- Manual test evidence and screenshots still need to be collected by the student.

## 10.2 Future Enhancements

Possible future improvements include STL containers such as vector or list, custom exception classes, function and class templates, CSV export/import, an undo facility, scheduled backup, a database backend, a graphical user interface, user accounts and multi-device synchronisation. These are future enhancements and are not claimed as implemented CA3 functionality.

---

# 11. Conclusion and Learning Outcomes

The Book Reading Challenge Tracker has developed through three continuous assessment stages. CA1 introduced the ReadingEntry class, object-oriented design, validation, an in-memory array and basic reading operations. CA2 extended the same project with constructors and destructor support, a separate fixed-size binary record, file handling, persistence, search using seekg() and progress updates using seekp(). CA3 retained this foundation and introduced a base/derived class hierarchy, runtime polymorphism, operator overloading, type conversion, dynamic memory management, full-record update and confirmed deletion.

The most important result is the continuity of the application. The original reading-record information and progress calculations remain central to the program. Later phases add capabilities around the same domain rather than replacing the project.

## 11.1 Learning Outcomes

- Designing classes around a practical problem.
- Applying encapsulation and controlled data access.
- Using constructors, copy construction and destructors.
- Separating in-memory objects from binary file records.
- Performing binary input/output and fixed-record positioning.
- Applying inheritance and virtual function overriding.
- Understanding runtime polymorphism and virtual destructors.
- Overloading stream, comparison and arithmetic-assignment operators.
- Implementing user-defined type conversion.
- Managing dynamically allocated objects through base-class pointers.
- Updating and deleting persistent records safely.
- Maintaining source history and automated verification through GitHub.

---

# 12. Repository, Build and User Instructions

## 12.1 Repository Information

Repository: https://github.com/Yash1245y/Book_Reading_Challenge_Tracker  
CA3 branch: https://github.com/Yash1245y/Book_Reading_Challenge_Tracker/tree/ca3-inheritance-operators-update-delete  
Pull request: https://github.com/Yash1245y/Book_Reading_Challenge_Tracker/pull/1

## 12.2 Repository Structure

| Path | Contents |
|---|---|
| src/main.cpp | Main C++ application |
| data/ | Runtime binary data file and data notes |
| docs/ | CA1 baseline documents, CA2 report and CA3 documentation |
| tests/ | CA1, CA2 and CA3 test plans, automated test harness and script |
| .github/workflows/ | GitHub Actions build and test workflow |
| README.md | Project overview and build/run instructions |

## 12.3 Requirements

- C++11-compatible compiler (GCC or MinGW recommended).
- Terminal or command prompt.
- Run the program from the repository root so relative data/ paths resolve correctly.

## 12.4 Build and Run — Windows PowerShell

    New-Item -ItemType Directory -Force -Path .\data
    g++ -std=c++11 -Wall -Wextra -pedantic .\src\main.cpp -o .\book_tracker.exe
    .\book_tracker.exe

## 12.5 Build and Run — Linux / macOS

    mkdir -p data
    g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o book_tracker
    ./book_tracker

## 12.6 Run Automated Tests

    bash tests/run_ca3_tests.sh

Run this script from the repository root in an environment with Bash and a C++11-compatible GCC compiler.

---

# Appendix A — Important Code Concepts

## A.1 Inheritance

    class PrintedBookEntry : public ReadingEntry {
        // Adds shelfLocation and overrides virtual detail functions.
    };

    class DigitalBookEntry : public ReadingEntry {
        // Adds fileFormat and overrides virtual detail functions.
    };

## A.2 Virtual Destructor and Runtime Polymorphism

    virtual ~ReadingEntry() {
        --liveObjects;
    }

    virtual string getEntryType() const { return "GENERAL"; }
    virtual string getExtraInfo() const { return "Not specified"; }

The derived classes override the virtual functions to return their specific book type and additional information.

## A.3 Operator Overloading

    bool operator==(const ReadingEntry& other) const {
        return entryId == other.entryId;
    }

    bool operator<(const ReadingEntry& other) const {
        return bookTitle < other.bookTitle;
    }

    ReadingEntry& operator+=(int pages) {
        if (pages < 0 || static_cast<long long>(pagesRead) + pages > totalPages) {
            throw out_of_range("The page update exceeds the book's total pages.");
        }
        pagesRead += pages;
        return *this;
    }

## A.4 Type Conversion

    operator int() const {
        return getProgressPercent();
    }

## A.5 File Positioning

    file.seekg(position, ios::beg); // Locate/read a record
    file.seekp(position, ios::beg); // Position for writing an updated record

The complete implementations are available in src/main.cpp.

---

# Appendix B — Evidence and Pending Work

## B.1 Automated Evidence

The automated test suite and GitHub Actions workflow are available in the repository. The recorded successful CI run is:

https://github.com/Yash1245y/Book_Reading_Challenge_Tracker/actions/runs/46288284481

## B.2 Manual Evidence to Add

Insert genuine screenshots after running the program locally:
1. Application startup and menu.
2. Add a printed-book record.
3. Add a digital-book record.
4. View and search records.
5. Full-record update with confirmation.
6. Delete cancellation.
7. Delete confirmation.
8. Restart and verify persistence.
9. Manual invalid-input and boundary tests.

## B.3 Final Submission Checklist

- [ ] Confirm the student's official name, registration number and roll number on the cover page.
- [ ] Confirm the faculty guide name.
- [ ] Run all manual-pending test cases on the submission computer.
- [ ] Add genuine screenshots and ensure captions match the actual output.
- [ ] Verify that the report and source code are the same CA3 revision.
- [ ] Review actual faculty feedback after CA1/CA2 and record corresponding changes. No separately verifiable faculty-feedback document was found in the inspected repository materials.
- [ ] Read and understand all submitted code before the demonstration and viva.
- [ ] Disclose AI assistance according to CAP455 instructions.

---

# Appendix C — Academic Integrity and AI Assistance

AI assistance was used to help inspect the repository, organise technical documentation, prepare report text and support implementation/testing workflows. The student must review the final source code, verify the report against the submitted project, disclose assistance in the format required by the faculty, and be able to explain and modify the code independently.

No faculty feedback, local screenshots or manual test outcomes have been invented. Editable student-identification fields and pending verification items are intentionally shown where the inspected materials did not establish the required information.
