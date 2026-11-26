#include "common.h"
#include "dirtysock/tags.h"

//100%
//https://decomp.me/scratch/fZ4tu
INCLUDE_ASM("dirtysock/tags", _TagFieldSetupAppend);
#ifdef SKIP_ASM
// DirtySDK's static helper _TagFieldSetupAppend (C).
char* _TagFieldSetupAppend(char* message, char* buffer, char* key)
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

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag__TagFieldSetupTerm);

INCLUDE_ASM("dirtysock/tags", func_003EB578);

INCLUDE_ASM("dirtysock/tags", func_003EB588);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldFind);

INCLUDE_ASM("dirtysock/tags", func_003EB840);

INCLUDE_ASM("dirtysock/tags", func_003EB8B8);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldDelete);

INCLUDE_ASM("dirtysock/tags", func_003EB9E8);

INCLUDE_ASM("dirtysock/tags", TagFieldDupl);
#ifdef SKIP_ASM
// DirtySock's TagFieldDupl: copies a string into a buffer of the given size, truncating it, and returns the
// number of characters copied.
extern "C" int TagFieldDupl(char* buffer, int size, const char* string)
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

INCLUDE_ASM("dirtysock/tags", func_003EBBA8);

INCLUDE_ASM("dirtysock/tags", func_003EBCB0);

INCLUDE_ASM("dirtysock/tags", func_003EBD70);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldSetNumber);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldSetFlags);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldSetAddress);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldSetFourCC);
#ifdef SKIP_ASM
extern "C" int cDirtysock_tag_TagFieldSetFourCC(char* record, int reclen, char* name, int value)
{
    char data[0x120];
    char* end = _TagFieldSetupAppend(record, data, name);
    while (value != 0) {
        if (value > 0x20FFFFFF) {
            *end++ = value >> 24;
        }
        value <<= 8;
    }
    *end = 0;
    return cDirtysock_tag__TagFieldSetupTerm(record, reclen, data);
}
#endif

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldSetString);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldSetBinary);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldSetStructure);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldSetCrypt);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldSetEpoch);

INCLUDE_ASM("dirtysock/tags", func_003EC8B8);

INCLUDE_ASM("dirtysock/tags", func_003EC9A0);

INCLUDE_ASM("dirtysock/tags", func_003ECA88);

INCLUDE_ASM("dirtysock/tags", func_003ECB00);

INCLUDE_ASM("dirtysock/tags", func_003ECBD8);

INCLUDE_ASM("dirtysock/tags", func_003ECE38);

INCLUDE_ASM("dirtysock/tags", TagFieldGetNumber);
#ifdef SKIP_ASM
int TagFieldGetNumber(const char* data, int defval)
{
    if (!data) {
        return defval;
    }
    int sign = 1;
    if (*data == '+') {
        data++;
    } else if (*data == '-') {
        data++;
        sign = -1;
    }
    int value = 0;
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
INCLUDE_ASM("dirtysock/tags", TagFieldGetAddr);
#ifdef SKIP_ASM
int TagFieldGetAddr(const char* data, int defval)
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

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldGetFourCC);

INCLUDE_ASM("dirtysock/tags", func_003ED0F8);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldGetString);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldGetBinary);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldGetStructure);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldGetCrypt);

INCLUDE_ASM("dirtysock/tags", cDirtysock_tag_TagFieldGetTime);

INCLUDE_ASM("dirtysock/tags", func_003EDD70);

INCLUDE_ASM("dirtysock/tags", func_003EDE80);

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

