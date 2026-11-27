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

INCLUDE_ASM("util/localefile", func_002C6DE0);

INCLUDE_ASM("util/localefile", InitLocale__11cLocaleFilePCcc);
#ifdef SKIP_ASM
// Loads the table and turns each hash entry's ID into the library's.
// Partial (97.5%): a0 and v1 are swapped around the two chunk offsets (docs/problematic_functions.md).
void cLocaleFile::InitLocale(const char* path, char language)
{
    mLanguage = language;
    mpStringTableData = FILE_load(path, 0);
    mNumEntries = func_003DB9D8(mpStringTableData, 2);
    mpHashTableHeader = mpStringTableData + reinterpret_cast<int*>(mpStringTableData)[1];
    if (strncmp(mpHashTableHeader, "LOCT", 4) != 0) {
        mpHashTableHeader = 0;
    } else {
        mpHashTableData = reinterpret_cast<tHashEntry*>(mpHashTableHeader + reinterpret_cast<int*>(mpHashTableHeader)[1]);
        for (unsigned int i = 0; i < mNumEntries; i++) {
            mpHashTableData[i].mID = func_002C6DC0(mpHashTableData[i].mID);
        }
    }
}
#endif

