#include "common.h"
#include "localelib.h"

// A locale (.loc) file's header (little-endian fields); only what LOC_getstring reads is named. The fields are read
// byte by byte through their addresses.
struct tUnknownLocaleHeader {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ unsigned int ChunkSize;
    /* 0x08 */ unsigned int Flags; // bit 0: has an index
    /* 0x0C */ unsigned short LanguageCount;
    /* 0x0E */ unsigned short LanguageId;
};
// One language's chunk; only the string count is named, the string offsets follow it.
struct tUnknownLocaleLanguage {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ unsigned int StringCount;
};

// Little-endian 32- and 16-bit file fields, read byte by byte.
static inline unsigned int readWord(const void* field)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(field);
    return (bytes[3] << 24) | (bytes[2] << 16) | (bytes[1] << 8) | bytes[0];
}
static inline unsigned int readHalf(const void* field)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(field);
    return (bytes[1] << 8) | bytes[0];
}

INCLUDE_ASM("_UnknownLib/func_003DBB68", LOC_getstring__FPCcUi);
#ifdef SKIP_ASM
// 90.71%: same behaviour (see docs/problematic_functions.md).
// The string for a string table ID, 0 when it is out of range (LOCALE_getstr in DevvyDont's decomp; name kept func_).
// A file with an index (flags bit 0) maps the id through it first. The language chunk is entry [language id] of the
// offset table after the header; its string offsets follow it.
unsigned short* LOC_getstring(const char* data, unsigned int id)
{
    const tUnknownLocaleHeader* header = reinterpret_cast<const tUnknownLocaleHeader*>(data);
    const tUnknownLocaleLanguage* language;
    const unsigned char* string;
    int index = id;
    if (readWord(&header->Flags) & 1) {
        index = getstringidbyindex(index & 0xFFFF, reinterpret_cast<unsigned char*>(const_cast<char*>(data)) +
                                                   readWord(&header->ChunkSize));
    }
    language = reinterpret_cast<const tUnknownLocaleLanguage*>(
        data + readWord(reinterpret_cast<const unsigned int*>(header + 1) + readHalf(&header->LanguageId)));
    string = reinterpret_cast<const unsigned char*>(language);
    if (index >= 0 && static_cast<unsigned int>(index) < readWord(&language->StringCount)) {
        string += readWord(reinterpret_cast<const unsigned int*>(language + 1) + index);
    } else {
        string = 0;
    }
    return reinterpret_cast<unsigned short*>(const_cast<unsigned char*>(string));
}
#endif
