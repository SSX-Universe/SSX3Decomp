#include "common.h"
#include "fe/felocale.h"
#include "util/localefile.h"
#include <string.h>

INCLUDE_ASM("fe/felocale", __9cFELocale);
#ifdef SKIP_ASM
cFELocale::cFELocale()
{
    mNumLanguages = 4;
    Unknown58 = 0;
    memset(mpLocaleFile, 0, sizeof(mpLocaleFile));
}
#endif

INCLUDE_ASM("fe/felocale", func_001958F0);

INCLUDE_ASM("fe/felocale", deleteAllFiles__9cFELocale);
#ifdef SKIP_ASM
void cFELocale::deleteAllFiles()
{
    for (char i = 0; i < 20; i++) {
        deleteFile(i);
    }
}
#endif

INCLUDE_ASM("fe/felocale", addFile__9cFELocalec);

INCLUDE_ASM("fe/felocale", deleteFile__9cFELocalec);
#ifdef SKIP_ASM
void cFELocale::deleteFile(char file)
{
    if (mpLocaleFile[file]) {
        delete mpLocaleFile[file];
        mpLocaleFile[file] = 0;
    }
}
#endif

INCLUDE_ASM("fe/felocale", func_00195A98__Fv);
#ifdef SKIP_ASM
void func_00195A98() {}
#endif

INCLUDE_ASM("fe/felocale", setLanguage__9cFELocalec);

INCLUDE_ASM("fe/felocale", loadCommon__9cFELocale);
#ifdef SKIP_ASM
void cFELocale::loadCommon()
{
    char file = -1;
    switch (mLanguage) {
    case 0:
        file = 0;
        break;
    case 1:
        file = 1;
        break;
    case 2:
        file = 2;
        break;
    case 3:
        file = 3;
        break;
    }
    addFile(file);
}
#endif

INCLUDE_RODATA("fe/felocale", D_004603F0);

