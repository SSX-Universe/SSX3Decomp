#include "common.h"
#include "stdlib.h"

// EA realcore locale (.loc) string files. GoldenEye: Rogue Agent's symbols.tsv (mitsevox/nflstreet2 references,
// lines 22887-22888, 22972, 27722 and 6547) has this object's six functions in this order: LOCALE_getstate,
// LOCALE_setstate, compare, getstringidbyindex, LOCALE_getstr, LOCALE_create; FIFA 2005's fifa_z.map (9856-9859) has
// setstate, getstr and create in librealstdz's locale.cpp. The GameCube builds mangle compare and
// getstringidbyindex (a C++ file with a C API), but here the file only matches compiled as C: as C++,
// getstringidbyindex folds the index's count pointer into the index and LOCALE_getstate and LOCALE_getstr miss
// (93.5%, 91.2% and 90.7%).

// A locale file's header (little-endian fields, read byte by byte through their addresses).
typedef struct {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ unsigned int ChunkSize;
    /* 0x08 */ unsigned int Flags; // bit 0: has an index
    /* 0x0C */ unsigned short LanguageCount;
    /* 0x0E */ unsigned short LanguageId;
} LOCALE_HEADER;
// One language's chunk; only the string count is named, the string offsets follow it.
typedef struct {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ unsigned int StringCount;
} LOCALE_LANGUAGE;

// Little-endian 32- and 16-bit file fields, read byte by byte.
static inline unsigned int readWord(const void* field)
{
    const unsigned char* bytes = (const unsigned char*)field;
    return (bytes[3] << 24) | (bytes[2] << 16) | (bytes[1] << 8) | bytes[0];
}
static inline unsigned int readHalf(const void* field)
{
    const unsigned char* bytes = (const unsigned char*)field;
    return (bytes[1] << 8) | bytes[0];
}

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_getstate);
#ifdef SKIP_ASM
// A value of a locale file's header, read little-endian (GoldenEye and DevvyDont name; the PSP inlines it as geti):
// state 0 the current language id, 1 the language count, 2 the current language's string count (its chunk's offset is
// entry [language id] of the table after the header), 3 whether the file has an index (bit 0 of the flags); 0 for any
// other state. cLocaleFile reads state 2.
int LOCALE_getstate(const char* table, int state)
{
    const LOCALE_HEADER* header = (const LOCALE_HEADER*)table;
    const LOCALE_LANGUAGE* language;

    switch (state) {
    case 0:
        return readHalf(&header->LanguageId);
    case 1:
        return readHalf(&header->LanguageCount);
    case 2:
        language = (const LOCALE_LANGUAGE*)(table + readWord((const unsigned int*)(header + 1) + header->LanguageId));
        return readWord(&language->StringCount);
    case 3:
        return readWord(&header->Flags) & 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_setstate);
#ifdef SKIP_ASM
// Sets the current language id, unless skip is set.
void LOCALE_setstate(unsigned char* data, int skip, unsigned int value)
{
    if (!skip) {
        ((LOCALE_HEADER*)data)->LanguageId = value;
        data[0xE] = value;
        data[0xF] = value >> 8;
    }
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", compare);
#ifdef SKIP_ASM
// bsearch's comparator for the index: the 16-bit key minus the entry's little-endian id.
int compare(const unsigned short* value, const unsigned char* bytes)
{
    return *value - ((bytes[1] << 8) | bytes[0]);
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", getstringidbyindex);
#ifdef SKIP_ASM
// Looks a string id up in a locale file's index (devvy and the PSP map: getstringidbyindex): a binary search over the 4-byte entries
// from +0x10 (count, little-endian, at +0x8) with the comparator compare. Returns the entry's second halfword
// (the string number), or -1 when the id isn't there.
int getstringidbyindex(unsigned short key, unsigned char* index)
{
    short k = key;
    unsigned char* count = index + 8;
    unsigned char* found = func_004187E8(&k, index + 0x10, (count[3] << 24) | (count[2] << 16) | (count[1] << 8) | count[0],
                                         4, (int (*)(const void*, const void*))compare);
    if (found == 0) {
        return -1;
    }
    found += 2;
    return (found[1] << 8) | found[0];
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_getstr);
#ifdef SKIP_ASM
// The string for a string table ID, 0 when it is out of range (GoldenEye, FIFA 2005 and PSP name).
// A file with an index (flags bit 0) maps the id through it first. The language chunk is entry [language id] of the
// offset table after the header; its string offsets follow it.
unsigned short* LOCALE_getstr(const char* data, unsigned int id)
{
    const LOCALE_HEADER* header = (const LOCALE_HEADER*)data;
    const LOCALE_LANGUAGE* language;
    const unsigned char* string;
    int index = id;
    if (readWord(&header->Flags) & 1) {
        index = getstringidbyindex(index & 0xFFFF, (unsigned char*)data + readWord(&header->ChunkSize));
    }
    language = (const LOCALE_LANGUAGE*)(data + readWord((const unsigned int*)(header + 1) + readHalf(&header->LanguageId)));
    string = (const unsigned char*)language;
    if (index >= 0 && (unsigned int)index < readWord(&language->StringCount)) {
        string += readWord((const unsigned int*)(language + 1) + index);
    } else {
        string = 0;
    }
    return (unsigned short*)string;
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_create);
#ifdef SKIP_ASM
int LOCALE_create(int value)
{
    return value;
}
#endif
