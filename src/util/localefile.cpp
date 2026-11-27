#include "common.h"
#include "realmem.h"
#include "util/localefile.h"

INCLUDE_ASM("util/localefile", _$_11cLocaleFile);
#ifdef SKIP_ASM
cLocaleFile::~cLocaleFile()
{
    if (mpStringTableData != 0) {
        MEM_free(mpStringTableData);
    }
}
#endif

INCLUDE_ASM("util/localefile", func_002C6DC0);

INCLUDE_ASM("util/localefile", func_002C6DE0);

INCLUDE_ASM("util/localefile", InitLocale__11cLocaleFilePCcc);

