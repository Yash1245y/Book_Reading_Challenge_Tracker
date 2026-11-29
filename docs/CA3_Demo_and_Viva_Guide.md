# CA3 Demonstration and Viva Preparation

## Before the demonstration

1. Back up any personal data file before testing.
2. Open a terminal in the repository root.
3. Compile with the command below and confirm the build succeeds.

    g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o book_tracker

4. Run the application.

    ./book_tracker

On Windows PowerShell, use the corresponding .\book_tracker.exe output name and run that executable.

## Suggested live demonstration

Use sample details that you can explain. Do not use real personal data.

1. **Add a printed book.** Choose option 1, select Printed Book, enter a shelf location, then enter the common fields one per line. Example: Entry ID DEMO-01, Reader Demo Reader, Title The C++ Primer, Author Demo Author, Challenge CA3 Demonstration, pages read 40, total pages 200.
2. **Add a digital book.** Add another record with a different ID, select Digital Book, and enter EPUB or PDF as its file format.
3. **View and search.** Use View All and Search to show the common fields and the different type-specific details.
4. **Show operator overloading.** Use the title-sorted option to demonstrate the less-than operator. The test harness demonstrates stream extraction/output, equality, +=, and int conversion.
5. **Update safely.** Select Update, enter an existing ID, keep that ID unchanged, change a reader/book detail or progress, and enter Y at the confirmation. Explain that the record is rewritten at its fixed-size position using seekp().
6. **Cancel a deletion.** Select Delete, enter an ID, and enter N. Show that the application reports cancellation.
7. **Confirm a deletion.** Repeat and enter Y. Explain that the remaining records are written to a temporary file before the data file is replaced.
8. **Prove persistence.** Exit, restart the application, and show that the remaining entries are still available.

## Concepts to explain

- **Inheritance:** PrintedBookEntry and DigitalBookEntry reuse the common fields and behaviour in ReadingEntry.
- **Runtime polymorphism:** The program stores base-class pointers, while overridden virtual functions return the correct type and extra information.
- **Virtual destructor:** Deleting a derived object through a ReadingEntry pointer invokes the correct destructor chain.
- **Dynamic memory:** new creates an entry after the type is selected; delete releases each object on deletion and at shutdown.
- **Operator overloading:** << displays an entry; >> reads common fields; == compares Entry IDs; < compares titles; += adds pages safely.
- **Type conversion:** operator int() returns the progress percentage.
- **seekg() and seekp():** seekg() locates a fixed-size record; seekp() positions the output stream to update that record.
- **Safe deletion:** deletion is confirmed and the remaining records are saved to a temporary file before replacement.
- **CA2 migration:** a headerless CA2 binary file is recognized and migrated into the CA3 file format.

## Viva questions and concise answers

**Q1. What is inheritance?**  
Inheritance allows a derived class to reuse and extend the data and functions of a base class. Here, both book types inherit common reading details from ReadingEntry.

**Q2. Why are there two derived classes?**  
PrintedBookEntry adds a shelf location, while DigitalBookEntry adds a digital file format. They share the common reading progress fields.

**Q3. What is runtime polymorphism in this project?**  
The application calls virtual functions through ReadingEntry pointers. The derived class implementation supplies the correct type and extra information at runtime.

**Q4. Why is the base destructor virtual?**  
It ensures the derived object is destroyed correctly when delete is used through a base-class pointer.

**Q5. Which operators are overloaded?**  
<<, >>, ==, <, and +=. The class also defines operator int() for conversion to progress percentage.

**Q6. What does the equality operator compare?**  
It compares Entry IDs, because Entry ID is the unique key.

**Q7. What does the less-than operator compare?**  
It compares book titles and is used by the title-sorted display.

**Q8. What is the purpose of operator+=?**  
It adds pages read and throws out_of_range when the new value would exceed total pages.

**Q9. What is type conversion here?**  
The conversion operator changes a ReadingEntry object into an integer representing its progress percentage.

**Q10. How are new and delete used?**  
The selected derived object is allocated with new and its pointer is released with delete. All remaining pointers are released when the program exits.

**Q11. What is the difference between seekg() and seekp()?**  
seekg() moves the input/get position used for searching and reading. seekp() moves the output/put position used to update a record.

**Q12. How is deletion made safer?**  
The user must confirm. The application writes all other records to a temporary file, checks the write, and then replaces the original file. The in-memory array changes only after the file replacement succeeds.

**Q13. How does the application preserve CA2 data?**  
It detects the old headerless fixed-size record layout and migrates those records to the versioned CA3 layout.

**Q14. Why are std::string objects not written directly as raw binary records?**  
A std::string contains implementation-managed state and is not a portable fixed-size binary record. The application copies bounded text into fixed-size character arrays for storage.

**Q15. What remains for CA4?**  
The CA4 phase adds custom exceptions, function and class templates, STL vector/list algorithms, and an advanced feature such as backup, CSV export, or undo.

## Student verification

The student must compile, run, and explain the project independently. Complete the manual-pending cases in tests/CA3_Test_Cases.md, save genuine screenshots, and add the actual CA2 faculty feedback before final submission.
