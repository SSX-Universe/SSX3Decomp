#include "common.h"
#include "realmem.h"
#include "util/localefile.h"
#include "filesys.h"
#include <string.h>

INCLUDE_ASM("util/localefile", _$_11cLocaleFile);
#ifdef SKIP_ASM
cLocaleFile::~cLocaleFile()
{
    if (mpStringTableData != 0) {
        MEM_free(mpStringTableData);
    }
}
#endif

INCLUDE_ASM("util/localefile", getStringByIndex__11cLocaleFileUi);
#ifdef SKIP_ASM
// The string for a string table index (func_003DBB68 on the string table data).
unsigned short* cLocaleFile::getStringByIndex(unsigned int index)
{
    return func_003DBB68(mpStringTableData, index);
}
#endif

INCLUDE_ASM("util/localefile", getStringByHash__11cLocaleFileUi);
#ifdef SKIP_ASM
// Binary search of the hash table (sorted by hash; mNumEntries is used as the last index), or -1.
// Partial (see docs/problematic_functions.md): retail keeps more copies of the table pointer.
static inline int findHashIndex(tHashEntry* table, int count, unsigned int hash)
{
    int low = 0;
    int high = count;
    if (table[high].mHashID < hash || hash < table[0].mHashID) {
        return -1;
    }
    int mid = high >> 1;
    while (table[mid].mHashID != hash) {
        if (hash < table[mid].mHashID) {
            high = mid;
        } else {
            low = mid;
        }
        int next = ((high - low) >> 1) + low;
        if (next == mid) {
            return -1;
        }
        mid = next;
    }
    return mid;
}

// The string for a string's hash, or 0 if the table has none.
unsigned short* cLocaleFile::getStringByHash(unsigned int hash)
{
    if (mpHashTableHeader != 0) {
        int index = findHashIndex(mpHashTableData, mNumEntries, hash);
        if (index >= 0) {
            return reinterpret_cast<unsigned short*>(mpHashTableData[index].mID);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("util/localefile", InitLocale__11cLocaleFilePCcc);
#ifdef SKIP_ASM
// Loads the table and replaces each hash entry's string index with the string's address.
void cLocaleFile::InitLocale(const char* path, char language)
{
    int size;
    mLanguage = language;
    mpStringTableData = FILE_load(path, 0);
    mNumEntries = func_003DB9D8(mpStringTableData, 2);
    size = reinterpret_cast<int*>(mpStringTableData)[1];
    mpHashTableHeader = mpStringTableData + size;
    if (strncmp(mpHashTableHeader, "LOCT", 4) != 0) {
        mpHashTableHeader = 0;
    } else {
        size = reinterpret_cast<int*>(mpHashTableHeader)[1];
        mpHashTableData = reinterpret_cast<tHashEntry*>(mpHashTableHeader + size);
        for (unsigned int i = 0; i < mNumEntries; i++) {
            mpHashTableData[i].mID = reinterpret_cast<unsigned int>(getStringByIndex(mpHashTableData[i].mID));
        }
    }
}
#endif

