#include "common.h"
#include "util/bxustr.h"
#include "bx/memman.h"
#include "fe/felocale.h"
#include "util/localefile.h"
#include <string.h>

// This unit's .data: the string table paths and their language numbers, by file number (the real names aren't
// known).
#ifdef SKIP_ASM
const char* gLocaleFilenames[20] = {
    "data/locale/cmnamer.loc", "data/locale/cmnfren.loc", "data/locale/cmngrmn.loc", "data/locale/cmnspan.loc",
    "data/locale/feamer.loc", "data/locale/fefren.loc", "data/locale/fegrmn.loc", "data/locale/fespan.loc",
    "data/locale/cramer.loc", "data/locale/crfren.loc", "data/locale/crgrmn.loc", "data/locale/crspan.loc",
    "data/locale/ovamer.loc", "data/locale/ovfren.loc", "data/locale/ovgrmn.loc", "data/locale/ovspan.loc",
    "data/locale/tosamer.loc", "data/locale/tosfren.loc", "data/locale/tosgrmn.loc", "data/locale/tosspan.loc",
};
#else
// The asm build has the paths in the INCLUDE_RODATA lines below.
extern char D_00460210[], D_00460228[], D_00460240[], D_00460258[], D_00460270[];
extern char D_00460288[], D_004602A0[], D_004602B8[], D_004602D0[], D_004602E8[];
extern char D_00460300[], D_00460318[], D_00460330[], D_00460348[], D_00460360[];
extern char D_00460378[], D_00460390[], D_004603A8[], D_004603C0[], D_004603D8[];
const char* gLocaleFilenames[20] = {
    D_00460210, D_00460228, D_00460240, D_00460258, D_00460270,
    D_00460288, D_004602A0, D_004602B8, D_004602D0, D_004602E8,
    D_00460300, D_00460318, D_00460330, D_00460348, D_00460360,
    D_00460378, D_00460390, D_004603A8, D_004603C0, D_004603D8,
};
#endif
char kLocaleFileLanguages[20] = { 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3 };

INCLUDE_ASM("fe/felocale", __9cFELocale);
#ifdef SKIP_ASM
cFELocale::cFELocale()
{
    mNumLanguages = 4;
    Unknown58 = 0;
    memset(mpLocaleFile, 0, sizeof(mpLocaleFile));
}
#endif

INCLUDE_ASM("fe/felocale", _$_9cFELocale);
#ifdef SKIP_ASM
cFELocale::~cFELocale()
{
    deleteAllFiles();
}
#endif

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
#ifdef SKIP_ASM
// The string table paths and their language numbers, by file number (the real names aren't known).
extern const char* gLocaleFilenames[];
extern char kLocaleFileLanguages[];

// Loads a string table if it isn't loaded yet.
void cFELocale::addFile(char FileEntry)
{
    if (FileEntry >= 0 && !mpLocaleFile[FileEntry]) {
        mpLocaleFile[FileEntry] = new ("LocaleFile", 0, 0) cLocaleFile;
        mpLocaleFile[FileEntry]->InitLocale(gLocaleFilenames[FileEntry], kLocaleFileLanguages[FileEntry]);
    }
}
#endif

INCLUDE_ASM("fe/felocale", deleteFile__9cFELocalec);
#ifdef SKIP_ASM
void cFELocale::deleteFile(char FileEntry)
{
    if (mpLocaleFile[FileEntry]) {
        delete mpLocaleFile[FileEntry];
        mpLocaleFile[FileEntry] = 0;
    }
}
#endif

INCLUDE_ASM("fe/felocale", loadAllLanguages__9cFELocaleb);
#ifdef SKIP_ASM
// Empty in retail (PSP name; it sits at the same place in the PSP build's DWARF order).
void cFELocale::loadAllLanguages(bool load) {}
#endif

INCLUDE_ASM("fe/felocale", setLanguage__9cFELocalec);
#ifdef SKIP_ASM
// Swaps the common string table to the new language's. The second flag bit of the display options stops that.
void cFELocale::setLanguage(char l)
{
    if (mLanguage == l) {
        return;
    }
    mLanguage = l;
    char flags = mAttrLocale.mFlags;
    if (flags & 1) {
        return;
    }
    deleteAllFiles();
    char file = -1;
    switch (l) {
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
    if (Unknown58 == 1) {
        loadFE();
    } else {
        loadOV();
    }
}
#endif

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

INCLUDE_RODATA("fe/felocale", D_00460210);

INCLUDE_RODATA("fe/felocale", D_00460228);

INCLUDE_RODATA("fe/felocale", D_00460240);

INCLUDE_RODATA("fe/felocale", D_00460258);

INCLUDE_RODATA("fe/felocale", D_00460270);

INCLUDE_RODATA("fe/felocale", D_00460288);

INCLUDE_RODATA("fe/felocale", D_004602A0);

INCLUDE_RODATA("fe/felocale", D_004602B8);

INCLUDE_RODATA("fe/felocale", D_004602D0);

INCLUDE_RODATA("fe/felocale", D_004602E8);

INCLUDE_RODATA("fe/felocale", D_00460300);

INCLUDE_RODATA("fe/felocale", D_00460318);

INCLUDE_RODATA("fe/felocale", D_00460330);

INCLUDE_RODATA("fe/felocale", D_00460348);

INCLUDE_RODATA("fe/felocale", D_00460360);

INCLUDE_RODATA("fe/felocale", D_00460378);

INCLUDE_RODATA("fe/felocale", D_00460390);

INCLUDE_RODATA("fe/felocale", D_004603A8);

INCLUDE_RODATA("fe/felocale", D_004603C0);

INCLUDE_RODATA("fe/felocale", D_004603D8);

INCLUDE_RODATA("fe/felocale", D_004603F0);

INCLUDE_ASM("fe/felocale", loadFE__9cFELocale);
#ifdef SKIP_ASM
// Sets Unknown58 to 1 and loads the current language's front end string files (4-7, 8-11 and 16-19). The second
// switch does not reset the file, so an unknown language adds the same file twice (as retail does).
void cFELocale::loadFE()
{
    Unknown58 = 1;
    char file = -1;
    switch (mLanguage) {
    case 0:
        file = 4;
        break;
    case 1:
        file = 5;
        break;
    case 2:
        file = 6;
        break;
    case 3:
        file = 7;
        break;
    }
    addFile(file);
    switch (mLanguage) {
    case 0:
        file = 8;
        break;
    case 1:
        file = 9;
        break;
    case 2:
        file = 10;
        break;
    case 3:
        file = 11;
        break;
    }
    addFile(file);
    file = -1;
    switch (mLanguage) {
    case 0:
        file = 16;
        break;
    case 1:
        file = 17;
        break;
    case 2:
        file = 18;
        break;
    case 3:
        file = 19;
        break;
    }
    addFile(file);
}
#endif

INCLUDE_ASM("fe/felocale", unloadFE__9cFELocale);
#ifdef SKIP_ASM
// Frees the front end's string files unless the display option bit keeps them.
void cFELocale::unloadFE()
{
    char flags = mAttrLocale.mFlags;
    if (flags & 1) {
        return;
    }
    deleteFile(4);
    deleteFile(5);
    deleteFile(6);
    deleteFile(7);
    deleteFile(16);
    deleteFile(17);
    deleteFile(18);
    deleteFile(19);
}
#endif

INCLUDE_ASM("fe/felocale", loadOV__9cFELocale);
#ifdef SKIP_ASM
// Sets Unknown58 to 2 and loads the current language's string table from files 12-15.
void cFELocale::loadOV()
{
    Unknown58 = 2;
    char file = -1;
    switch (mLanguage) {
    case 0:
        file = 12;
        break;
    case 1:
        file = 13;
        break;
    case 2:
        file = 14;
        break;
    case 3:
        file = 15;
        break;
    }
    addFile(file);
}
#endif

INCLUDE_ASM("fe/felocale", unloadOV__9cFELocale);
#ifdef SKIP_ASM
// Frees string files 12-15 (the ones loadOV loads) unless the display option bit keeps them.
void cFELocale::unloadOV()
{
    char flags = mAttrLocale.mFlags;
    if (flags & 1) {
        return;
    }
    deleteFile(12);
    deleteFile(13);
    deleteFile(14);
    deleteFile(15);
}
#endif

INCLUDE_ASM("fe/felocale", getStringByHash__9cFELocaleUi);
#ifdef SKIP_ASM
// The string with this hash from the current language's loaded files; failing that (or in a display mode other
// than 0) a single space.
unsigned short* cFELocale::getStringByHash(unsigned int StringID)
{
    if (mDisplayMode == 0) {
        for (char i = 0; i < 20; i++) {
            if (mpLocaleFile[i] != 0 && mpLocaleFile[i]->mLanguage == mLanguage) {
                unsigned short* string = mpLocaleFile[i]->getStringByHash(StringID);
                if (string != 0) {
                    return string;
                }
            }
        }
    }
    sprintf(TempString, " ");
    return TempString;
}
#endif

INCLUDE_ASM("fe/felocale", getStringByIndex__9cFELocaleUi);
#ifdef SKIP_ASM
// The string at index from the first loaded locale file that has it, or 0.
unsigned short* cFELocale::getStringByIndex(unsigned int index)
{
    for (char i = 0; i < 20; i++) {
        if (mpLocaleFile[i] != 0) {
            unsigned short* string = mpLocaleFile[i]->getStringByIndex(index);
            if (string != 0) {
                return string;
            }
        }
    }
    return 0;
}
#endif

