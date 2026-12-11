#include "common.h"
#include "realmem.h"
#include "util/localefile.h"
#include "filesys.h"
#include <string.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3978[] = "LOCT";
#endif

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
// The string for a string table index (LOCALE_getstr on the string table data).
unsigned short* cLocaleFile::getStringByIndex(unsigned int index)
{
    return LOCALE_getstr(mpStringTableData, index);
}
#endif

INCLUDE_ASM("util/localefile", getStringByHash__11cLocaleFileUi);
#ifdef SKIP_ASM
// The string for a string's hash, or 0 if the table has none. A binary search of the hash table, which is sorted
// by hash; mNumEntries is used as the last index.
unsigned short* cLocaleFile::getStringByHash(unsigned int hash)
{
    int low = 0;
    int high = mNumEntries;
    if (mpHashTableHeader != 0) {
        if (mpHashTableData[high].mHashID < hash || hash < mpHashTableData[0].mHashID) {
            return 0;
        }
        int mid = high >> 1;
        while (mpHashTableData[mid].mHashID != hash) {
            if (hash < mpHashTableData[mid].mHashID) {
                high = mid;
            } else {
                low = mid;
            }
            int next = ((high - low) >> 1) + low;
            if (next == mid) {
                return 0;
            }
            mid = next;
        }
        return reinterpret_cast<unsigned short*>(mpHashTableData[mid].mID);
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
    mNumEntries = LOCALE_getstate(mpStringTableData, 2);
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

