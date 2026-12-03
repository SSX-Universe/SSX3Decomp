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

INCLUDE_ASM("util/localefile", func_002C6DC0__11cLocaleFileUi);
#ifdef SKIP_ASM
// Converts a hash entry ID through the library's table (func_003DBB68 on the string table data).
unsigned int cLocaleFile::func_002C6DC0(unsigned int id)
{
    return func_003DBB68(mpStringTableData, id);
}
#endif

INCLUDE_ASM("util/localefile", func_002C6DE0);

INCLUDE_ASM("util/localefile", InitLocale__11cLocaleFilePCcc);
#ifdef SKIP_ASM
// Loads the table and turns each hash entry's ID into the library's.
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
            mpHashTableData[i].mID = func_002C6DC0(mpHashTableData[i].mID);
        }
    }
}
#endif

