#include "common.h"
#include "realmem.h"

extern const unsigned short D_00451018[]; // the CRC-16 table

// File name from FIFA 2005's librealsystemz.a (crc.cpp.obj).

INCLUDE_ASM("realcore/system/cmn/crc", MEM_crc16);
#ifdef SKIP_ASM
int MEM_crc16(const void* data, int size, int crc)
{
    unsigned int value = (unsigned short)crc;
    const unsigned char* p = (const unsigned char*)data;
    const unsigned char* end = p + size;

    while (p < end) {
        value = D_00451018[(*p++ ^ value) & 0xFF] ^ (value >> 8);
    }
    return (unsigned short)value;
}
#endif
