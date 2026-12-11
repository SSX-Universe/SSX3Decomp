// Descriptive file name (marked): the $I stub of fe/all_in_one_fe2's static initialiser, after the second fe unity
// unit's inline copies, and calcChecksum, emitted after it.
#include "common.h"

// Unnamed (src/fe/all_in_one_fe2): its second argument is compared with 0xFFFF, the first is a flag.
void func_002127E8(int unknown1, int unknown2);

INCLUDE_ASM("fe/all_in_one_fe2_stubs", func_00222428__Fv);
#ifdef SKIP_ASM
void func_00222428()
{
    func_002127E8(1, 0xFFFF);
}
#endif

INCLUDE_ASM("fe/all_in_one_fe2_stubs", calcChecksum__FPCUci);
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

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_00478078);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_004780B0);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_004780D0);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_004780F0);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_00478110);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_00478140);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_00478160);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_00478178);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_00478190);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_004781A8);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", D_004781C0);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kPeakRaceLocations);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kPeakFreestyleLocations);

INCLUDE_RODATA("fe/all_in_one_fe2_stubs", kPeakFreerideLocations);

