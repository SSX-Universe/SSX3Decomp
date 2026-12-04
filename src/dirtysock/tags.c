#include "common.h"
#include "dirtysock/tags.h"
#include <string.h>

INCLUDE_ASM("dirtysock/tags", _ParseNumber);

INCLUDE_ASM("dirtysock/tags", _SecsToTime);

INCLUDE_ASM("dirtysock/tags", _TimeToSecs);

INCLUDE_ASM("dirtysock/tags", func_003EB190);

//100%
//https://decomp.me/scratch/fZ4tu
INCLUDE_ASM("dirtysock/tags", _TagFieldNametag);
#ifdef SKIP_ASM
// DirtySDK's static helper _TagFieldNametag (C).
char* _TagFieldNametag(char* message, char* buffer, char* key)
{
    if (key == (char*)0x0) {
        *message = 0;
    }
    else {
        while (*key != 0x0) {
            *buffer = *key;
            key = key + 1;
            buffer = buffer + 1;
        }
        *buffer = '=';
        buffer = buffer + 1;
    }
    return buffer;
}
#endif

INCLUDE_ASM("dirtysock/tags", _TagFieldInsert);

INCLUDE_ASM("dirtysock/tags", TagFieldDivider);
#ifdef SKIP_ASM
// DirtySock's TagFieldDivider: sets the character that separates tag fields and returns the previous one.
extern char D_004A4A70;

char TagFieldDivider(char divider)
{
    char old = D_004A4A70;
    D_004A4A70 = divider;
    return old;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldFormat);

INCLUDE_ASM("dirtysock/tags", TagFieldFind);

INCLUDE_ASM("dirtysock/tags", TagFieldFind2);
#ifdef SKIP_ASM
const char* TagFieldFind2(const char* record, const char* prefix, const char* name)
{
    char fullName[256];

    const char* result;
    if (prefix == 0) {
        result = TagFieldFind(record, name);
    } else if (name == 0) {
        result = TagFieldFind(record, prefix);
    } else {
        strcpy(fullName, prefix);
        strcat(fullName, name);
        result = TagFieldFind(record, fullName);
    }
    return result;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSkip);
#ifdef SKIP_ASM
const char* TagFieldSkip(const char* record)
{
    const unsigned char* value = (const unsigned char*)(TagFieldFind(record, "~~"));
    if (value) {
        while (*value != 0 && *value <= 0x20) {
            value++;
        }
        if (*value == 0) {
            value = 0;
        }
    }
    return (const char*)(value);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldDelete);

INCLUDE_ASM("dirtysock/tags", TagFieldRename);

INCLUDE_ASM("dirtysock/tags", TagFieldDupl);
#ifdef SKIP_ASM
// DirtySock's TagFieldDupl: copies a string into a buffer of the given size, truncating it, and returns the
// number of characters copied.
int TagFieldDupl(char* buffer, int size, const char* string)
{
    int remaining = size;
    while (remaining > 1 && *string != 0) {
        *buffer++ = *string++;
        remaining--;
    }
    if (remaining > 0) {
        *buffer = 0;
    }
    return size - remaining;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldFirst);

INCLUDE_ASM("dirtysock/tags", TagFieldSetBulk);
#ifdef SKIP_ASM
// Cuts the record at its first '=' or ':' that is followed by a control character (or at its end), then
// appends value as a text block ("=\n" and the text, truncated to fit). Returns -1 when there is no room.
int TagFieldSetBulk(char* record, int reclen, const char* value)
{
    char* cursor = record;
    unsigned char c;
    char* end;
    while ((c = *cursor) != 0) {
        if ((c == '=' || c == ':') && (unsigned char)(cursor[1]) < 0x20) {
            break;
        }
        cursor++;
    }
    *cursor = 0;
    if (value == 0) {
        return 0;
    }
    end = record + reclen - 1;
    if (end - cursor < 5) {
        return -1;
    }
    *cursor++ = '=';
    *cursor++ = '\n';
    while (*value != 0 && cursor != end) {
        *cursor++ = *value++;
    }
    *cursor = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetRecord);

INCLUDE_ASM("dirtysock/tags", TagFieldSetNumber);

INCLUDE_ASM("dirtysock/tags", TagFieldSetFlags);
#ifdef SKIP_ASM
// The flag letters are indexed by bit number.
int TagFieldSetFlags(char* record, int reclen, char* name, int value)
{
    char data[0x120];
    char* end = _TagFieldNametag(record, data, name);
    const char* letter = "@ABCDEFGHIJKLMNOPQRSTUVWXYZ0123";
    while (value != 0 && *letter != 0) {
        if (value & 1) {
            *end++ = *letter;
        }
        value >>= 1;
        letter++;
    }
    *end = 0;
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetAddress);

INCLUDE_ASM("dirtysock/tags", TagFieldSetToken);
#ifdef SKIP_ASM
int TagFieldSetToken(char* record, int reclen, char* name, int value)
{
    char data[0x120];
    char* end = _TagFieldNametag(record, data, name);
    while (value != 0) {
        if (value > 0x20FFFFFF) {
            *end++ = value >> 24;
        }
        value <<= 8;
    }
    *end = 0;
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetString);

INCLUDE_ASM("dirtysock/tags", TagFieldSetBinary);
#ifdef SKIP_ASM
// The high and low hex digit of every byte value (unnamed; see docs/unnamed_symbols.md).
extern const unsigned char D_00495FC0[256];
extern const unsigned char D_004960C0[256];

// Sets a field to '$' followed by two hex digits per byte of value.
int TagFieldSetBinary(char* record, int reclen, char* name, const void* value, int length)
{
    char data[0x1100];
    const unsigned char* bytes = (const unsigned char*)(value);
    char* end = _TagFieldNametag(record, data, name);
    *end++ = '$';
    while (length > 0) {
        *end++ = D_00495FC0[*bytes];
        *end++ = D_004960C0[*bytes];
        bytes++;
        length--;
    }
    *end = 0;
    return _TagFieldInsert(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetStructure);

INCLUDE_ASM("dirtysock/tags", TagFieldSetCrypt);

INCLUDE_ASM("dirtysock/tags", TagFieldSetEpoch);

INCLUDE_ASM("dirtysock/tags", TagFieldSetDate);

INCLUDE_ASM("dirtysock/tags", TagFieldSetPackedDate);

INCLUDE_ASM("dirtysock/tags", TagFieldSetCopy);
#ifdef SKIP_ASM
int TagFieldSetCopy(char* record, int reclen, const char* name, const char* source)
{
    const char* field = TagFieldFind(source, name);
    if (field == 0) {
        return 0;
    }
    // Back up to the start of the line, where the name begins.
    while (field != source && (unsigned char)(field[-1]) >= 0x20) {
        field--;
    }
    return _TagFieldInsert(record, reclen, field);
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldSetMerge);

INCLUDE_ASM("dirtysock/tags", TagFieldPrintf);

INCLUDE_ASM("dirtysock/tags", TagFieldGetBulk);

INCLUDE_ASM("dirtysock/tags", TagFieldGetNumber);
#ifdef SKIP_ASM
int TagFieldGetNumber(const char* data, int defval)
{
    int sign;
    int value;
    if (!data) {
        return defval;
    }
    sign = 1;
    if (*data == '+') {
        data++;
    } else if (*data == '-') {
        data++;
        sign = -1;
    }
    value = 0;
    while (*data >= '0' && *data <= '9') {
        value = value * 10 + (*data++ & 15);
    }
    return sign * value;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetFlags);
#ifdef SKIP_ASM
// Maps a flag letter to its bit (the inverse of the letters TagFieldSetFlags writes).
extern int D_004965E0[];

int TagFieldGetFlags(const char* data, int defval)
{
    if (data) {
        int flags = 0;
        int bit;
        while ((bit = D_004965E0[*data]) != 0) {
            flags |= bit;
            data++;
        }
        defval = flags;
    }
    return defval;
}
#endif

//56.50%
//https://decomp.me/scratch/98Kir
INCLUDE_ASM("dirtysock/tags", TagFieldGetAddress);
#ifdef SKIP_ASM
int TagFieldGetAddress(const char* data, int defval)
{
    unsigned int addr = 0;
    if (data == 0) {
        return defval;
    }
    for (;; data++) {
        if (*data >= '0' && *data <= '9') {
            addr = (addr & 0xFFFFFF00) | ((addr & 0xFF) * 10 + (*data & 15));
        } else if (*data == '.') {
            addr <<= 8;
        } else {
            break;
        }
    }
    return addr;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetToken);
#ifdef SKIP_ASM
// Packs up to four printable characters of a field value into a four-character token, space padded. Returns
// defval if the value does not start with a printable character.
int TagFieldGetToken(const char* data, int defval)
{
    int token;
    if (data == 0 || *data <= ' ' || *data >= 127) {
        return defval;
    }
    for (token = 0x20202020; token < 0x20FFFFFF && *data > ' ' && *data < 127; data++) {
        token = (token << 8) | *data;
    }
    return token;
}
#endif

INCLUDE_ASM("dirtysock/tags", TagFieldGetDelim);

INCLUDE_ASM("dirtysock/tags", TagFieldGetString);

INCLUDE_ASM("dirtysock/tags", TagFieldGetBinary);

INCLUDE_ASM("dirtysock/tags", TagFieldGetStructure);

INCLUDE_ASM("dirtysock/tags", TagFieldGetCrypt);

INCLUDE_ASM("dirtysock/tags", TagFieldGetEpoch);

INCLUDE_ASM("dirtysock/tags", TagFieldGetDate);

INCLUDE_ASM("dirtysock/tags", TagFieldGetPackedDate);

INCLUDE_RODATA("dirtysock/tags", D_00495FC0);

INCLUDE_RODATA("dirtysock/tags", D_004960C0);

INCLUDE_RODATA("dirtysock/tags", D_004961C0);

INCLUDE_RODATA("dirtysock/tags", D_004962C0);

INCLUDE_RODATA("dirtysock/tags", D_004963C0);

INCLUDE_RODATA("dirtysock/tags", D_004964C0);

INCLUDE_RODATA("dirtysock/tags", D_004965C0);

INCLUDE_RODATA("dirtysock/tags", D_004965E0);

INCLUDE_RODATA("dirtysock/tags", D_004969E0);

INCLUDE_RODATA("dirtysock/tags", D_00496A40);

INCLUDE_ASM("dirtysock/tags", TagFieldCmpString);
