# CA2 Carry-Forward Review for CA3

## What was present in the CA2 repository

The tracked CA2 source used a ReadingEntry class, a fixed-size binary record, a 100-entry in-memory limit, Entry ID duplicate checks, seekg() search, and seekp() progress updates. It also checked text-field capacities and page-value ranges.

The CA2 test plan marked scripted build / add / restart / search / update checks as passed, while several boundary and invalid-input cases remained marked for manual verification.

## CA3 changes that build on CA2

| CA2 area | CA3 action |
|---|---|
| Fixed-size binary persistence | Retained fixed-size records and added a versioned file header. |
| Existing CA2 data file | Added detection and migration of headerless CA2 records; migrated records are represented as printed-book entries. |
| Search with seekg() | Retained fixed-record search using seekg(). |
| Update with seekp() | Extended update to rewrite the complete fixed-size record after confirmation. |
| Input and record validation | Retained required-field, field-capacity, and page-range checks; validates loaded records before accepting them. |
| No delete operation | Added confirmation-based deletion using a temporary file and safe replacement. |
| Single concrete entry class | Added printed-book and digital-book derived classes with virtual type-specific details. |
| No CA3 edge-case test table | Added CA3_Test_Cases.md and an automated C++ test harness / menu smoke test. |

## Faculty feedback status — verify before submission

No separate written faculty-feedback file was present in the repository's tracked text documentation when this CA3 branch was prepared. The repository contains a CA2 report PDF, but its faculty comments could not be confirmed from the text artifacts inspected here. Therefore, this document does not claim that specific instructor comments have been addressed.

Before final submission, compare the actual feedback received from the faculty member with the CA3 implementation, add each comment and its corresponding code/documentation change here, and retain the genuine feedback record. Do not invent feedback or mark it as addressed without checking it.

## Remaining student verification

The manual-pending cases in tests/CA3_Test_Cases.md must be executed on the submission computer. Capture genuine screenshots, and add any actual faculty feedback received after the CA2 demonstration.
