#include "common.h"

INCLUDE_ASM("_Unknown/func_00222448", func_00222448__FPCUci);
#ifdef SKIP_ASM
extern unsigned short D_00441D38[]; // the 256-entry reflected CRC-16 table (polynomial 0xA001)

// Unnamed (devvy: calcCRC16, no callers): CRC-16 of the bytes, starting from 0xFBEA with no final xor.
unsigned int func_00222448(const unsigned char* bytes, int count)
{
    const unsigned char* end = bytes + count;
    unsigned int crc = 0xFBEA;
    while (bytes < end) {
        crc = D_00441D38[(*bytes++ ^ crc) & 0xFF] ^ (crc >> 8);
    }
    return crc;
}
#endif
