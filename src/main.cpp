#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cctype>
#include <cstring>
#include <sstream>
#include <cstdlib>
#include <cstdio>
#include <cstddef>
#include <stdexcept>

using namespace std;

const char DATA_FILE[] = "data/reading_entries.dat";
const char TEMP_FILE[] = "data/reading_entries.tmp";
const char BACKUP_FILE[] = "data/reading_entries.bak";
const int MAX_BOOKS = 100;
const int DATA_VERSION = 3;

struct LegacyReadingEntryRecord {
    char entryId[32];
    char readerName[64];
    char bookTitle[128];
    char authorName[64];
    char challengeName[64];
    int pagesRead;
    int totalPages;
};

struct ReadingEntryRecord {
    char entryId[32];
    char readerName[64];
    char bookTitle[128];
    char authorName[64];
    char challengeName[64];
    int pagesRead;
    int totalPages;
    char entryType[16];
    char extraInfo[64];
};

struct DataFileHeader {
    char signature[8];
    int version;
};

const char DATA_SIGNATURE[8] = {'B', 'R', 'C', 'T', 'C', 'A', '3', '\0'};

bool parseIntegerLine(const string& line, int& value) {
    istringstream input(line);
    long long number;
    char extra;
    if (!(input >> number) || (input >> extra) ||
        number < numeric_limits<int>::min() ||
        number > numeric_limits<int>::max()) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

bool isBlank(const string& value) {
    for (size_t i = 0; i < value.size(); ++i) {
        if (!isspace(static_cast<unsigned char>(value[i]))) return false;
    }
    return true;
}

bool copyText(char* destination, size_t capacity, const string& value) {
    if (value.size() >= capacity) return false;
    memset(destination, 0, capacity);
    memcpy(destination, value.c_str(), value.size() + 1);
    return true;
}

bool safeText(const char* source, size_t capacity, string& value) {
    const void* end = memchr(source, '\0', capacity);
    if (end == NULL) return false;
    size_t length = static_cast<const char*>(end) - source;
    value.assign(source, length);
    return true;
}

class ReadingEntry {
private:
    string entryId;
    string readerName;
    string bookTitle;
    string authorName;
    string challengeName;
    int pagesRead;
    int totalPages;
    static int totalEntries;
    static int liveObjects;

public:
    ReadingEntry()
        : entryId(""), readerName(""), bookTitle(""), authorName(""),
          challengeName(""), pagesRead(0), totalPages(0) {
        ++liveObjects;
    }

    ReadingEntry(const string& id, const string& reader, const string& title,
                 const string& author, const string& challenge,
                 int read, int total)
        : entryId(id), readerName(reader), bookTitle(title), authorName(author),
          challengeName(challenge), pagesRead(read), totalPages(total) {
        ++totalEntries;
        ++liveObjects;
    }

    ReadingEntry(const ReadingEntry& other)
        : entryId(other.entryId), readerName(other.readerName),
          bookTitle(other.bookTitle), authorName(other.authorName),
          challengeName(other.challengeName), pagesRead(other.pagesRead),
          totalPages(other.totalPages) {
        ++totalEntries;
        ++liveObjects;
    }

    virtual ~ReadingEntry() {
        --liveObjects;
    }

    virtual string getEntryType() const { return "GENERAL"; }
    virtual string getExtraInfo() const { return "Not specified"; }
    virtual void setExtraInfo(const string&) {}

    bool setDetails(const string& id, const string& reader,
                    const string& title, const string& author,
                    const string& challenge, int read, int total) {
        entryId = id;
        readerName = reader;
        bookTitle = title;
        authorName = author;
        challengeName = challenge;
        pagesRead = read;
        totalPages = total;
        return true;
    }

    bool setPagesRead(int pages) {
        if (pages < 0 || pages > totalPages) return false;
        pagesRead = pages;
        return true;
    }

    inline string getEntryId() const { return entryId; }
    inline string getReaderName() const { return readerName; }
    inline string getBookTitle() const { return bookTitle; }
    inline string getAuthorName() const { return authorName; }
    inline string getChallengeName() const { return challengeName; }
    inline int getPagesRead() const { return pagesRead; }
    inline int getTotalPages() const { return totalPages; }

    int getProgressPercent() const {
        return totalPages == 0 ? 0 : (pagesRead * 100) / totalPages;
    }

    string getStatus() const {
        if (pagesRead == 0) return "Not Started";
        if (pagesRead == totalPages) return "Completed";
        return "In Progress";
    }

    bool operator==(const ReadingEntry& other) const {
        return entryId == other.entryId;
    }

    bool operator==(const string& id) const {
        return entryId == id;
    }

    static void noteEntryCreated() { ++totalEntries; }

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

    operator int() const {
        return getProgressPercent();
    }

    bool toRecord(ReadingEntryRecord& record) const {
        memset(&record, 0, sizeof(record));
        if (!copyText(record.entryId, sizeof(record.entryId), entryId) ||
            !copyText(record.readerName, sizeof(record.readerName), readerName) ||
            !copyText(record.bookTitle, sizeof(record.bookTitle), bookTitle) ||
            !copyText(record.authorName, sizeof(record.authorName), authorName) ||
            !copyText(record.challengeName, sizeof(record.challengeName), challengeName) ||
            !copyText(record.entryType, sizeof(record.entryType), getEntryType()) ||
            !copyText(record.extraInfo, sizeof(record.extraInfo), getExtraInfo())) {
            return false;
        }
        record.pagesRead = pagesRead;
        record.totalPages = totalPages;
        return true;
    }

    static int getTotalEntries() { return totalEntries; }
    static int getLiveObjects() { return liveObjects; }

    friend ostream& operator<<(ostream& out, const ReadingEntry& entry);
    friend istream& operator>>(istream& in, ReadingEntry& entry);
};

int ReadingEntry::totalEntries = 0;
int ReadingEntry::liveObjects = 0;

class PrintedBookEntry : public ReadingEntry {
private:
    string shelfLocation;

public:
    PrintedBookEntry() : ReadingEntry(), shelfLocation("Not specified") {}

    PrintedBookEntry(const string& id, const string& reader, const string& title,
                     const string& author, const string& challenge,
                     int read, int total, const string& shelf)
        : ReadingEntry(id, reader, title, author, challenge, read, total),
          shelfLocation(shelf) {}

    virtual string getEntryType() const { return "PRINTED"; }
    virtual string getExtraInfo() const { return shelfLocation; }
    virtual void setExtraInfo(const string& value) { shelfLocation = value; }
};

class DigitalBookEntry : public ReadingEntry {
private:
    string fileFormat;

public:
    DigitalBookEntry() : ReadingEntry(), fileFormat("PDF") {}

    DigitalBookEntry(const string& id, const string& reader, const string& title,
                     const string& author, const string& challenge,
                     int read, int total, const string& format)
        : ReadingEntry(id, reader, title, author, challenge, read, total),
          fileFormat(format) {}

    virtual string getEntryType() const { return "DIGITAL"; }
    virtual string getExtraInfo() const { return fileFormat; }
    virtual void setExtraInfo(const string& value) { fileFormat = value; }
};

ostream& operator<<(ostream& out, const ReadingEntry& entry) {
    string typeName = "General Entry";
    if (entry.getEntryType() == "PRINTED") typeName = "Printed Book";
    else if (entry.getEntryType() == "DIGITAL") typeName = "Digital Book";

    out << "\n----------------------------------------\n"
        << "Entry ID       : " << entry.entryId << '\n'
        << "Reader         : " << entry.readerName << '\n'
        << "Book Title     : " << entry.bookTitle << '\n'
        << "Author         : " << entry.authorName << '\n'
        << "Challenge      : " << entry.challengeName << '\n'
        << "Entry Type     : " << typeName << '\n'
        << "Extra Detail   : " << entry.getExtraInfo() << '\n'
        << "Pages Read     : " << entry.pagesRead << " / " << entry.totalPages << '\n'
        << "Progress       : " << entry.getProgressPercent() << "%\n"
        << "Reading Status : " << entry.getStatus() << '\n'
        << "----------------------------------------\n";
    return out;
}

// The extraction operator reads seven lines in this order:
// ID, reader, title, author, challenge, pages read, and total pages.
istream& operator>>(istream& in, ReadingEntry& entry) {
    string id, reader, title, author, challenge, readLine, totalLine;
    int pagesRead = 0;
    int totalPages = 0;

    if (!getline(in, id) ||
        !getline(in, reader) ||
        !getline(in, title) ||
        !getline(in, author) ||
        !getline(in, challenge) ||
        !getline(in, readLine) ||
        !getline(in, totalLine)) {
        in.setstate(ios::failbit);
        return in;
    }

    if (!parseIntegerLine(readLine, pagesRead) ||
        !parseIntegerLine(totalLine, totalPages)) {
        in.setstate(ios::failbit);
        return in;
    }

    entry.setDetails(id, reader, title, author, challenge, pagesRead, totalPages);
    return in;
}

bool validFieldLengths(const ReadingEntry& entry) {
    return entry.getEntryId().size() < sizeof(((ReadingEntryRecord*)0)->entryId) &&
           entry.getReaderName().size() < sizeof(((ReadingEntryRecord*)0)->readerName) &&
           entry.getBookTitle().size() < sizeof(((ReadingEntryRecord*)0)->bookTitle) &&
           entry.getAuthorName().size() < sizeof(((ReadingEntryRecord*)0)->authorName) &&
           entry.getChallengeName().size() < sizeof(((ReadingEntryRecord*)0)->challengeName) &&
           entry.getExtraInfo().size() < sizeof(((ReadingEntryRecord*)0)->extraInfo);
}

bool validEntry(const ReadingEntry& entry) {
    return !isBlank(entry.getEntryId()) &&
           !isBlank(entry.getReaderName()) &&
           !isBlank(entry.getBookTitle()) &&
           !isBlank(entry.getAuthorName()) &&
           !isBlank(entry.getChallengeName()) &&
           !isBlank(entry.getExtraInfo()) &&
           entry.getTotalPages() >= 1 && entry.getTotalPages() <= 10000 &&
           entry.getPagesRead() >= 0 &&
           entry.getPagesRead() <= entry.getTotalPages() &&
           validFieldLengths(entry);
}

ReadingEntry* createEntry(const string& type) {
    ReadingEntry* entry = NULL;
    if (type == "PRINTED") entry = new PrintedBookEntry();
    else if (type == "DIGITAL") entry = new DigitalBookEntry();
    else entry = new ReadingEntry();
    ReadingEntry::noteEntryCreated();
    return entry;
}

bool writeHeader(ostream& out) {
    DataFileHeader header;
    memcpy(header.signature, DATA_SIGNATURE, sizeof(DATA_SIGNATURE));
    header.version = DATA_VERSION;
    out.write(reinterpret_cast<const char*>(&header), sizeof(header));
    return out.good();
}

bool hasFileSignature(const DataFileHeader& header) {
    return memcmp(header.signature, DATA_SIGNATURE, sizeof(DATA_SIGNATURE)) == 0;
}

bool ensureDataFile() {
    ifstream existing(DATA_FILE, ios::binary | ios::ate);
    if (existing.good()) {
        streamoff size = existing.tellg();
        existing.close();
        if (size > 0) return true;
    }

    ofstream created(DATA_FILE, ios::binary | ios::trunc);
    if (!created) return false;
    return writeHeader(created);
}

void deleteAllEntries(ReadingEntry* entries[], int count) {
    for (int i = 0; i < count; ++i) {
        delete entries[i];
        entries[i] = NULL;
    }
}

bool readRecordAt(fstream& file, streamoff position, ReadingEntryRecord& record) {
    file.clear();
    file.seekg(position, ios::beg);
    if (!file) return false;
    file.read(reinterpret_cast<char*>(&record), sizeof(record));
    return file.gcount() == static_cast<streamsize>(sizeof(record));
}

bool recordToEntry(const ReadingEntryRecord& record, ReadingEntry*& entry) {
    string id, reader, title, author, challenge, type, extra;
    if (!safeText(record.entryId, sizeof(record.entryId), id) ||
        !safeText(record.readerName, sizeof(record.readerName), reader) ||
        !safeText(record.bookTitle, sizeof(record.bookTitle), title) ||
        !safeText(record.authorName, sizeof(record.authorName), author) ||
        !safeText(record.challengeName, sizeof(record.challengeName), challenge) ||
        !safeText(record.entryType, sizeof(record.entryType), type) ||
        !safeText(record.extraInfo, sizeof(record.extraInfo), extra)) {
        return false;
    }

    if (type != "PRINTED" && type != "DIGITAL" && type != "GENERAL") return false;
    ReadingEntry* loaded = createEntry(type);
    loaded->setDetails(id, reader, title, author, challenge,
                       record.pagesRead, record.totalPages);
    loaded->setExtraInfo(extra);

    if (!validEntry(*loaded)) {
        delete loaded;
        return false;
    }
    entry = loaded;
    return true;
}

bool saveAllEntries(ReadingEntry* const entries[], int count) {
    if (count < 0 || count > MAX_BOOKS) return false;

    ofstream output(TEMP_FILE, ios::binary | ios::trunc);
    if (!output || !writeHeader(output)) return false;

    for (int i = 0; i < count; ++i) {
        ReadingEntryRecord record = {};
        if (entries[i] == NULL || !entries[i]->toRecord(record)) {
            output.close();
            remove(TEMP_FILE);
            return false;
        }
        output.write(reinterpret_cast<const char*>(&record), sizeof(record));
        if (!output.good()) {
            output.close();
            remove(TEMP_FILE);
            return false;
        }
    }

    output.flush();
    if (!output.good()) {
        output.close();
        remove(TEMP_FILE);
        return false;
    }
    output.close();

    ifstream current(DATA_FILE, ios::binary);
    bool hadCurrentFile = current.good();
    current.close();

    if (hadCurrentFile) {
        remove(BACKUP_FILE);
        if (rename(DATA_FILE, BACKUP_FILE) != 0) {
            remove(TEMP_FILE);
            return false;
        }
    }

    if (rename(TEMP_FILE, DATA_FILE) != 0) {
        if (hadCurrentFile) rename(BACKUP_FILE, DATA_FILE);
        remove(TEMP_FILE);
        return false;
    }

    if (hadCurrentFile) remove(BACKUP_FILE);
    return true;
}

bool loadEntries(ReadingEntry* entries[], int& count) {
    count = 0;
    ifstream input(DATA_FILE, ios::binary | ios::ate);
    if (!input) return false;

    streamoff fileSize = input.tellg();
    if (fileSize < 0) return false;
    input.seekg(0, ios::beg);

    if (fileSize == 0) {
        input.close();
        return ensureDataFile();
    }

    DataFileHeader header = {};
    input.read(reinterpret_cast<char*>(&header), sizeof(header));
    if (input && hasFileSignature(header)) {
        if (header.version != DATA_VERSION) return false;
        streamoff dataSize = fileSize - static_cast<streamoff>(sizeof(header));
        if (dataSize < 0 ||
            dataSize % static_cast<streamoff>(sizeof(ReadingEntryRecord)) != 0) {
            return false;
        }

        int recordCount = static_cast<int>(dataSize / sizeof(ReadingEntryRecord));
        if (recordCount > MAX_BOOKS) return false;
        input.seekg(static_cast<streamoff>(sizeof(header)), ios::beg);

        for (int i = 0; i < recordCount; ++i) {
            ReadingEntryRecord record = {};
            input.read(reinterpret_cast<char*>(&record), sizeof(record));
            if (!input || !recordToEntry(record, entries[count])) return false;
            ++count;
        }
        return true;
    }

    // CA2 files contained the original fixed-size records without a header.
    // They are loaded as printed books and migrated to the CA3 file format.
    input.clear();
    input.seekg(0, ios::beg);
    if (fileSize % static_cast<streamoff>(sizeof(LegacyReadingEntryRecord)) != 0) {
        return false;
    }

    int oldCount = static_cast<int>(fileSize / sizeof(LegacyReadingEntryRecord));
    if (oldCount > MAX_BOOKS) return false;

    for (int i = 0; i < oldCount; ++i) {
        LegacyReadingEntryRecord oldRecord = {};
        input.read(reinterpret_cast<char*>(&oldRecord), sizeof(oldRecord));
        if (!input) return false;

        string id, reader, title, author, challenge;
        if (!safeText(oldRecord.entryId, sizeof(oldRecord.entryId), id) ||
            !safeText(oldRecord.readerName, sizeof(oldRecord.readerName), reader) ||
            !safeText(oldRecord.bookTitle, sizeof(oldRecord.bookTitle), title) ||
            !safeText(oldRecord.authorName, sizeof(oldRecord.authorName), author) ||
            !safeText(oldRecord.challengeName, sizeof(oldRecord.challengeName), challenge)) {
            return false;
        }

        ReadingEntry* migrated = new PrintedBookEntry();
        migrated->setDetails(id, reader, title, author, challenge,
                             oldRecord.pagesRead, oldRecord.totalPages);
        migrated->setExtraInfo("Migrated from CA2");
        if (!validEntry(*migrated)) {
            delete migrated;
            return false;
        }
        entries[count++] = migrated;
    }
    input.close();

    if (!saveAllEntries(entries, count)) return false;
    return true;
}

// Search uses seekg() to inspect fixed-size records.
streamoff findEntryPosition(fstream& file, const string& id) {
    file.clear();
    file.seekg(0, ios::beg);
    DataFileHeader header = {};
    file.read(reinterpret_cast<char*>(&header), sizeof(header));
    if (!file || !hasFileSignature(header) || header.version != DATA_VERSION) return -2;

    file.clear();
    file.seekg(0, ios::end);
    streamoff fileSize = file.tellg();
    streamoff dataStart = static_cast<streamoff>(sizeof(DataFileHeader));
    if (fileSize < dataStart ||
        (fileSize - dataStart) % static_cast<streamoff>(sizeof(ReadingEntryRecord)) != 0) {
        return -2;
    }

    for (streamoff position = dataStart; position < fileSize;
         position += static_cast<streamoff>(sizeof(ReadingEntryRecord))) {
        ReadingEntryRecord record = {};
        if (!readRecordAt(file, position, record)) return -2;
        string storedId;
        if (!safeText(record.entryId, sizeof(record.entryId), storedId)) return -2;
        if (storedId == id) return position;
    }
    return -1;
}

// Update uses seekp() to replace one complete fixed-size record.
bool updateRecordAtPosition(streamoff position, const ReadingEntry& entry) {
    ReadingEntryRecord record = {};
    if (!entry.toRecord(record)) return false;

    fstream file(DATA_FILE, ios::in | ios::out | ios::binary);
    if (!file) return false;
    file.clear();
    file.seekp(position, ios::beg);
    if (!file) return false;

    file.write(reinterpret_cast<const char*>(&record), sizeof(record));
    file.flush();
    return file.good();
}

int findEntryIndex(ReadingEntry* const entries[], int count, const string& id) {
    for (int i = 0; i < count; ++i) {
        if (*entries[i] == id) return i;
    }
    return -1;
}

string readRequiredText(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) {
            cout << "\nInput ended. Exiting.\n";
            exit(EXIT_SUCCESS);
        }
        if (!isBlank(value)) return value;
        cout << "Input cannot be empty. Please try again.\n";
    }
}

int readIntInRange(const string& prompt, int minimum, int maximum) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            cout << "\nInput ended. Exiting.\n";
            exit(EXIT_SUCCESS);
        }
        int value;
        if (parseIntegerLine(line, value) && value >= minimum && value <= maximum) {
            return value;
        }
        cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
    }
}

bool readConfirmation(const string& prompt) {
    string answer;
    while (true) {
        cout << prompt << " (Y/N): ";
        if (!getline(cin, answer)) {
            cout << "\nInput ended. Exiting.\n";
            exit(EXIT_SUCCESS);
        }
        if (answer == "Y" || answer == "y") return true;
        if (answer == "N" || answer == "n") return false;
        cout << "Enter Y or N.\n";
    }
}

bool readCommonDetails(ReadingEntry& entry) {
    cout << "Enter each common field on a separate line.\n"
         << "Entry ID:\nReader name:\nBook title:\nAuthor name:\n"
         << "Challenge name:\nPages read:\nTotal pages:\n";
    if (!(cin >> entry)) {
        if (cin.eof()) {
            cout << "\nInput ended. Exiting.\n";
            exit(EXIT_SUCCESS);
        }
        cin.clear();
        cout << "Invalid numeric value or incomplete details. Record not changed.\n";
        return false;
    }
    if (!validEntry(entry)) {
        cout << "Invalid details. Check required fields, text lengths, and page limits.\n";
        return false;
    }
    return true;
}

void addReadingEntry(ReadingEntry* entries[], int& count) {
    if (count >= MAX_BOOKS) {
        cout << "Storage is full. No more than " << MAX_BOOKS << " entries can be stored.\n";
        return;
    }

    cout << "\n--- Add Reading Record ---\n"
         << "1. Printed book\n2. Digital book\n";
    int typeChoice = readIntInRange("Choose entry type (1-2): ", 1, 2);
    string type = (typeChoice == 1) ? "PRINTED" : "DIGITAL";
    string extra = (typeChoice == 1)
        ? readRequiredText("Shelf location: ")
        : readRequiredText("Digital file format (PDF/EPUB/etc.): ");

    ReadingEntry common;
    if (!readCommonDetails(common)) return;

    if (findEntryIndex(entries, count, common.getEntryId()) >= 0) {
        cout << "Duplicate entry ID. Record was not added.\n";
        return;
    }

    ReadingEntry* entry = createEntry(type);
    entry->setDetails(common.getEntryId(), common.getReaderName(),
                      common.getBookTitle(), common.getAuthorName(),
                      common.getChallengeName(), common.getPagesRead(),
                      common.getTotalPages());
    entry->setExtraInfo(extra);

    fstream file(DATA_FILE, ios::in | ios::out | ios::binary);
    if (!file) {
        delete entry;
        cout << "Cannot open the binary data file.\n";
        return;
    }

    streamoff found = findEntryPosition(file, entry->getEntryId());
    if (found == -2) {
        delete entry;
        cout << "Data file is incomplete or corrupted. No record added.\n";
        return;
    }
    if (found >= 0) {
        delete entry;
        cout << "Duplicate entry ID in the data file. Record was not added.\n";
        return;
    }

    ReadingEntryRecord record = {};
    if (!entry->toRecord(record)) {
        delete entry;
        cout << "Record could not be converted to the fixed-size storage format.\n";
        return;
    }

    file.clear();
    file.seekp(0, ios::end);
    file.write(reinterpret_cast<const char*>(&record), sizeof(record));
    file.flush();
    if (!file.good()) {
        delete entry;
        cout << "File write failed. Record was not added to the active collection.\n";
        return;
    }

    entries[count++] = entry;
    cout << "Reading record saved successfully.\n";
}

void viewAllEntries(ReadingEntry* const entries[], int count) {
    cout << "\n--- All Reading Records ---\n";
    if (count == 0) {
        cout << "No reading records available.\n";
        return;
    }
    for (int i = 0; i < count; ++i) cout << *entries[i];
    cout << "Total records: " << count << '\n';
}

void viewEntriesSortedByTitle(ReadingEntry* const entries[], int count) {
    cout << "\n--- Reading Records Sorted by Book Title ---\n";
    if (count == 0) {
        cout << "No reading records available.\n";
        return;
    }

    ReadingEntry* sorted[MAX_BOOKS];
    for (int i = 0; i < count; ++i) sorted[i] = entries[i];

    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            if (*sorted[j + 1] < *sorted[j]) {
                ReadingEntry* temporary = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temporary;
            }
        }
    }
    for (int i = 0; i < count; ++i) cout << *sorted[i];
}

void searchEntry(ReadingEntry* const entries[], int count) {
    cout << "\n--- Search Reading Record (seekg) ---\n";
    string id = readRequiredText("Enter entry ID: ");
    fstream file(DATA_FILE, ios::in | ios::binary);
    if (!file) {
        cout << "Cannot open the binary data file.\n";
        return;
    }

    streamoff position = findEntryPosition(file, id);
    if (position == -2) {
        cout << "Data file is incomplete or corrupted.\n";
        return;
    }
    if (position == -1) {
        cout << "No reading record found for ID: " << id << '\n';
        return;
    }

    int index = findEntryIndex(entries, count, id);
    if (index >= 0) {
        cout << *entries[index];
        return;
    }

    ReadingEntryRecord record = {};
    if (readRecordAt(file, position, record)) {
        ReadingEntry* found = NULL;
        if (recordToEntry(record, found)) {
            cout << *found;
            delete found;
            return;
        }
    }
    cout << "The matching record could not be displayed because it is invalid.\n";
}

void updateReadingEntry(ReadingEntry* entries[], int count) {
    cout << "\n--- Update Reading Record ---\n";
    string id = readRequiredText("Enter Entry ID to update: ");
    int index = findEntryIndex(entries, count, id);
    if (index < 0) {
        cout << "Reading record not found.\n";
        return;
    }

    cout << "Current record:\n" << *entries[index];
    ReadingEntry updated;
    if (!readCommonDetails(updated)) return;
    if (updated.getEntryId() != id) {
        cout << "Entry ID is the unique key and cannot be changed during update.\n";
        return;
    }

    string extra = (entries[index]->getEntryType() == "PRINTED")
        ? readRequiredText("New shelf location: ")
        : readRequiredText("New digital file format: ");

    if (!readConfirmation("Save these changes")) {
        cout << "Update cancelled. The original record is unchanged.\n";
        return;
    }

    ReadingEntry* replacement = createEntry(entries[index]->getEntryType());
    int oldPagesRead = entries[index]->getPagesRead();
    if (updated.getTotalPages() >= oldPagesRead &&
        updated.getPagesRead() >= oldPagesRead) {
        replacement->setDetails(id, updated.getReaderName(), updated.getBookTitle(),
                                 updated.getAuthorName(), updated.getChallengeName(),
                                 oldPagesRead, updated.getTotalPages());
        try {
            *replacement += updated.getPagesRead() - oldPagesRead;
        } catch (const out_of_range&) {
            delete replacement;
            cout << "Page update is outside the valid range. No changes saved.\n";
            return;
        }
    } else {
        replacement->setDetails(id, updated.getReaderName(), updated.getBookTitle(),
                                 updated.getAuthorName(), updated.getChallengeName(),
                                 updated.getPagesRead(), updated.getTotalPages());
    }
    replacement->setExtraInfo(extra);

    fstream file(DATA_FILE, ios::in | ios::out | ios::binary);
    if (!file) {
        delete replacement;
        cout << "Cannot open the binary data file.\n";
        return;
    }
    streamoff position = findEntryPosition(file, id);
    file.close();
    if (position < 0 || !updateRecordAtPosition(position, *replacement)) {
        delete replacement;
        cout << "Update failed. The existing record was kept in memory.\n";
        return;
    }

    delete entries[index];
    entries[index] = replacement;
    cout << "Reading record updated successfully.\n";
}

void deleteReadingEntry(ReadingEntry* entries[], int& count) {
    cout << "\n--- Delete Reading Record ---\n";
    if (count == 0) {
        cout << "There are no records to delete.\n";
        return;
    }

    string id = readRequiredText("Enter Entry ID to delete: ");
    int index = findEntryIndex(entries, count, id);
    if (index < 0) {
        cout << "Reading record not found.\n";
        return;
    }

    cout << "Selected record:\n" << *entries[index];
    if (!readConfirmation("Permanently delete this record")) {
        cout << "Delete cancelled. The record remains saved.\n";
        return;
    }

    ReadingEntry* remaining[MAX_BOOKS];
    int nextCount = 0;
    for (int i = 0; i < count; ++i) {
        if (i != index) remaining[nextCount++] = entries[i];
    }

    // Save the remaining records to a temporary file, then safely replace the data file.
    if (!saveAllEntries(remaining, nextCount)) {
        cout << "Delete failed while saving the data file. No in-memory record was removed.\n";
        return;
    }

    delete entries[index];
    for (int i = index; i < count - 1; ++i) entries[i] = entries[i + 1];
    entries[count - 1] = NULL;
    --count;
    cout << "Reading record deleted successfully.\n";
}

void showSummary(ReadingEntry* const entries[], int count) {
    cout << "\n--- Reading Challenge Summary ---\n";
    if (count == 0) {
        cout << "No reading records available for summary.\n";
        return;
    }

    int completed = 0, inProgress = 0, notStarted = 0;
    int printed = 0, digital = 0;
    long long totalPagesRead = 0, totalPagesInBooks = 0;
    for (int i = 0; i < count; ++i) {
        string status = entries[i]->getStatus();
        if (status == "Completed") ++completed;
        else if (status == "In Progress") ++inProgress;
        else ++notStarted;

        if (entries[i]->getEntryType() == "PRINTED") ++printed;
        else if (entries[i]->getEntryType() == "DIGITAL") ++digital;

        totalPagesRead += entries[i]->getPagesRead();
        totalPagesInBooks += entries[i]->getTotalPages();
    }

    cout << "Total reading records : " << count << '\n'
         << "Printed books         : " << printed << '\n'
         << "Digital books         : " << digital << '\n'
         << "Completed books       : " << completed << '\n'
         << "In-progress books     : " << inProgress << '\n'
         << "Not-started books     : " << notStarted << '\n'
         << "Pages read            : " << totalPagesRead << '\n'
         << "Total book pages      : " << totalPagesInBooks << '\n'
         << "Records initialised   : " << ReadingEntry::getTotalEntries() << '\n';
}

void displayMenu() {
    cout << "\n========================================\n"
         << "     BOOK READING CHALLENGE TRACKER\n"
         << "========================================\n"
         << "1. Add reading record\n"
         << "2. View all reading records\n"
         << "3. Search record by Entry ID (seekg)\n"
         << "4. Update reading record (seekp)\n"
         << "5. Delete reading record\n"
         << "6. View challenge summary\n"
         << "7. View records sorted by book title (<)\n"
         << "0. Exit\n"
         << "========================================\n";
}

#ifndef BOOK_TRACKER_TEST
int main() {
    if (!ensureDataFile()) {
        cerr << "Cannot create/open " << DATA_FILE << ".\n"
             << "Create the data directory in the project root first.\n";
        return 1;
    }

    ReadingEntry* entries[MAX_BOOKS] = {};
    int count = 0;
    if (!loadEntries(entries, count)) {
        cerr << "Unable to load records. Check the binary file and record capacity.\n";
        deleteAllEntries(entries, count);
        return 1;
    }

    cout << "Saved reading records loaded: " << count << '\n'
         << "Data file: " << DATA_FILE << '\n';

    int choice;
    do {
        displayMenu();
        choice = readIntInRange("Enter choice (0-7): ", 0, 7);
        switch (choice) {
            case 1: addReadingEntry(entries, count); break;
            case 2: viewAllEntries(entries, count); break;
            case 3: searchEntry(entries, count); break;
            case 4: updateReadingEntry(entries, count); break;
            case 5: deleteReadingEntry(entries, count); break;
            case 6: showSummary(entries, count); break;
            case 7: viewEntriesSortedByTitle(entries, count); break;
            case 0: cout << "Exiting. Records remain saved in the data file.\n"; break;
        }
    } while (choice != 0);

    deleteAllEntries(entries, count);
    return 0;
}
#endif
