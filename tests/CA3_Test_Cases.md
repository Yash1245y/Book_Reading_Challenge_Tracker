# CA3 Edge-Case Test Table — Book Reading Challenge Tracker

The CAP455 CA3 guide requires an edge-case test table. Automated checks are run by tests/run_ca3_tests.sh. The source revision c272377075816c2442ab3e217877b43f9e177391 passed the GitHub Actions build and test job. Manual cases must be run on the student's own computer and supported by genuine terminal screenshots.

| ID | Test scenario | Expected result | Verification |
|---|---|---|---|
| CA3-01 | Compile application with C++11 warning flags | Application builds without compiler errors or warnings | Passed — GitHub Actions CI |
| CA3-02 | Create printed and digital entries through derived classes | Correct derived type and extra field are retained | Passed — GitHub Actions CI |
| CA3-03 | Compare entries with the same Entry ID | Entries are treated as equal by unique key | Passed — GitHub Actions CI |
| CA3-04 | Compare different titles | Entries are ordered by book title | Passed — GitHub Actions CI |
| CA3-05 | Extract an entry and display it with stream operators | Common fields are read and formatted correctly | Passed — GitHub Actions CI |
| CA3-06 | Convert an entry to int | Conversion returns its progress percentage | Passed — GitHub Actions CI |
| CA3-07 | Increase pages within the total-page limit | Pages read increases by the requested amount | Passed — GitHub Actions CI |
| CA3-08 | Increase pages beyond total pages | out_of_range is raised; invalid increment is not applied | Passed — GitHub Actions CI |
| CA3-09 | Delete a derived object through a base-class pointer | Base destructor executes; live-object count returns to previous value | Passed — GitHub Actions CI |
| CA3-10 | Save and reload printed and digital records | Both derived types and extra information survive restart | Passed — GitHub Actions CI |
| CA3-11 | Search a saved record using seekg() | Correct record position is returned | Passed — GitHub Actions CI |
| CA3-12 | Update a saved fixed-size record using seekp() | Updated pages are stored and loaded again | Passed — GitHub Actions CI |
| CA3-13 | Delete one record while retaining another | Only the selected record is removed from the data file | Passed — GitHub Actions CI |
| CA3-14 | Load a CA2 file without a header | Existing CA2 records are migrated and retained as printed-book entries | Passed — GitHub Actions CI |
| CA3-15 | Add a record, confirm an update, cancel a delete, then confirm a delete | Menu reports each operation accurately | Passed — GitHub Actions CI |
| CA3-16 | Add a duplicate Entry ID | Duplicate is rejected; existing record remains unchanged | Manual test — pending student run |
| CA3-17 | Enter blank text, alphabetic page values, negative values, or pages greater than total pages | Invalid input is rejected and no invalid record is saved | Manual test — pending student run |
| CA3-18 | Enter a text field at or beyond its fixed binary capacity | Record is rejected rather than silently truncated | Manual test — pending student run |
| CA3-19 | Try to add the 101st record | Capacity message is shown; existing records remain unchanged | Manual test — pending student run |
| CA3-20 | Corrupt or truncate the data file | Application reports invalid/incomplete data instead of using partial records | Manual test — pending student run |
| CA3-21 | Choose N at the update confirmation | Original record remains unchanged | Manual test — pending student run |
| CA3-22 | Choose N at the delete confirmation | Record remains in memory and on disk | Passed — GitHub Actions CI |

## Running the tests

From the repository root:

    bash tests/run_ca3_tests.sh

The script compiles the application and test harness with -std=c++11 -Wall -Wextra -pedantic, runs operator / persistence tests in an isolated workspace, and exercises add, confirmed update, cancelled delete, and confirmed delete through the menu.

Do not change any manual-pending result to Passed until you have run that case yourself and saved its terminal evidence.
