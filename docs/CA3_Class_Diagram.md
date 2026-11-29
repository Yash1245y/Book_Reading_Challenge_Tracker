# CA3 Class Design — Book Reading Challenge Tracker

                         ReadingEntry
               (common reading information)
                  /                  \
                 /                    \
       PrintedBookEntry           DigitalBookEntry
       shelfLocation              fileFormat
       getEntryType()              getEntryType()
       getExtraInfo()              getExtraInfo()
       setExtraInfo()              setExtraInfo()

## Base-class operations

- Virtual functions: getEntryType(), getExtraInfo(), setExtraInfo().
- Virtual destructor: permits safe deletion through a ReadingEntry pointer.
- Overloaded stream operators: << displays a record; >> reads common fields.
- Equality operator: == compares the unique Entry ID.
- Less-than operator: < compares book titles.
- Additional operator: += increases pages read within the total-page limit.
- Type conversion: operator int() returns the progress percentage.

## Relationships

PrintedBookEntry and DigitalBookEntry publicly inherit from ReadingEntry. The application stores pointers to the base class and uses virtual functions to display the correct derived details.
