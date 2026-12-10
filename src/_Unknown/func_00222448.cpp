#include "common.h"

INCLUDE_ASM("_Unknown/func_00222448", calcChecksum__FPCUci);
#ifdef SKIP_ASM
extern unsigned short kCRC16Table[]; // the 256-entry reflected CRC-16 table (polynomial 0xA001)

// Unnamed (devvy: calcCRC16, no callers): CRC-16 of the bytes, starting from 0xFBEA with no final xor.
unsigned int calcChecksum(const unsigned char* bytes, int count)
{
    const unsigned char* end = bytes + count;
    unsigned int crc = 0xFBEA;
    while (bytes < end) {
        crc = kCRC16Table[(*bytes++ ^ crc) & 0xFF] ^ (crc >> 8);
    }
    return crc;
}
#endif
