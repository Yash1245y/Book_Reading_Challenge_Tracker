#define BOOK_TRACKER_TEST
#include "../src/main.cpp"
#include <cassert>

int main() {
    PrintedBookEntry printed("P-01", "Reader A", "A Printed Book",
                             "Author A", "Winter Challenge", 40, 100, "Shelf A2");
    DigitalBookEntry digital("D-01", "Reader B", "Z Digital Book",
                             "Author B", "Winter Challenge", 25, 100, "EPUB");
    PrintedBookEntry sameId("P-01", "Another Reader", "Different Title",
                            "Author C", "Other Challenge", 0, 50, "Shelf B1");
    assert(printed == sameId);
    assert(printed < digital);

    int percentage = printed;
    assert(percentage == 40);
    printed += 15;
    assert(printed.getPagesRead() == 55);
    assert(static_cast<int>(printed) == 55);

    bool rejectedInvalidIncrement = false;
    try {
        printed += 1000;
    } catch (const out_of_range&) {
        rejectedInvalidIncrement = true;
    }
    assert(rejectedInvalidIncrement);

    ostringstream displayed;
    displayed << printed;
    assert(displayed.str().find("Printed Book") != string::npos);
    assert(displayed.str().find("Shelf A2") != string::npos);

    istringstream input("IN-01\nReader C\nInput Book\nAuthor C\nInput Challenge\n35\n100\n");
    ReadingEntry extracted;
    input >> extracted;
    assert(input.good() || input.eof());
    assert(extracted.getEntryId() == "IN-01");
    assert(extracted.getPagesRead() == 35);
    assert(static_cast<int>(extracted) == 35);

    int liveBefore = ReadingEntry::getLiveObjects();
    ReadingEntry* polymorphic = new DigitalBookEntry();
    assert(polymorphic->getEntryType() == "DIGITAL");
    delete polymorphic;
    assert(ReadingEntry::getLiveObjects() == liveBefore);

    assert(ensureDataFile());

    ReadingEntry* source[MAX_BOOKS] = {};
    source[0] = new PrintedBookEntry("P-02", "Reader D", "Persistent Print",
                                     "Author D", "CA3 Test", 20, 100, "Shelf C3");
    source[1] = new DigitalBookEntry("D-02", "Reader E", "Persistent Digital",
                                     "Author E", "CA3 Test", 50, 200, "PDF");
    assert(saveAllEntries(source, 2));
    deleteAllEntries(source, 2);

    ReadingEntry* loaded[MAX_BOOKS] = {};
    int count = 0;
    assert(loadEntries(loaded, count));
    assert(count == 2);
    assert(loaded[0]->getEntryType() == "PRINTED");
    assert(loaded[0]->getExtraInfo() == "Shelf C3");
    assert(loaded[1]->getEntryType() == "DIGITAL");
    assert(loaded[1]->getExtraInfo() == "PDF");

    fstream searchFile(DATA_FILE, ios::in | ios::binary);
    assert(searchFile.good());
    streamoff digitalPosition = findEntryPosition(searchFile, "D-02");
    searchFile.close();
    assert(digitalPosition >= 0);

    assert(loaded[1]->setPagesRead(75));
    assert(updateRecordAtPosition(digitalPosition, *loaded[1]));
    deleteAllEntries(loaded, count);

    assert(loadEntries(loaded, count));
    assert(count == 2);
    assert(loaded[1]->getPagesRead() == 75);

    ReadingEntry* keepOnlyDigital[1] = {loaded[1]};
    assert(saveAllEntries(keepOnlyDigital, 1));
    deleteAllEntries(loaded, count);

    assert(loadEntries(loaded, count));
    assert(count == 1);
    assert(loaded[0]->getEntryId() == "D-02");
    assert(loaded[0]->getPagesRead() == 75);
    deleteAllEntries(loaded, count);

    LegacyReadingEntryRecord oldRecord = {};
    assert(copyText(oldRecord.entryId, sizeof(oldRecord.entryId), "OLD-01"));
    assert(copyText(oldRecord.readerName, sizeof(oldRecord.readerName), "Legacy Reader"));
    assert(copyText(oldRecord.bookTitle, sizeof(oldRecord.bookTitle), "Legacy Book"));
    assert(copyText(oldRecord.authorName, sizeof(oldRecord.authorName), "Legacy Author"));
    assert(copyText(oldRecord.challengeName, sizeof(oldRecord.challengeName), "Legacy Challenge"));
    oldRecord.pagesRead = 10;
    oldRecord.totalPages = 80;

    ofstream legacyFile(DATA_FILE, ios::binary | ios::trunc);
    assert(legacyFile.good());
    legacyFile.write(reinterpret_cast<const char*>(&oldRecord), sizeof(oldRecord));
    legacyFile.close();

    assert(loadEntries(loaded, count));
    assert(count == 1);
    assert(loaded[0]->getEntryId() == "OLD-01");
    assert(loaded[0]->getEntryType() == "PRINTED");
    assert(loaded[0]->getExtraInfo() == "Migrated from CA2");
    deleteAllEntries(loaded, count);

    remove(DATA_FILE);
    remove(TEMP_FILE);
    remove(BACKUP_FILE);
    cout << "CA3 automated operator, inheritance, memory and persistence tests passed.\n";
    return 0;
}
