#include "common.h"
#include "sharedlogin.h"
#include "checksumtype.h"

// The CRC32 checksum's state (one per program).
typedef struct ChecksumCRC32DataT {
    unsigned int* table; // 0x00: 256-entry lookup table, NULL until _ChecksumCRC32_Init
    int size;            // 0x04: checksum size in bytes (4)
    void* unk08;         // 0x08: points at the final value once _ChecksumCRC32_Stop has run
    unsigned int crc;    // 0x0C: running value
    void* context;       // 0x10: passed to TibExtMemAlloc/TibExtMemFree
} ChecksumCRC32DataT;

ChecksumCRC32DataT _ChecksumCRC32_Data = { 0, 4, 0, 0xFFFFFFFF, 0 };
extern const ChecksumTypeT _ChecksumCRC32_Type; // the checksum type's description (ChecksumCRC32QueryType)
#ifdef SKIP_ASM
unsigned int gChecksumCRC32; // the final checksum _ChecksumCRC32_Stop hands out (unnamed small global; a common)
#endif

unsigned int _ChecksumCRC32_Calculate(unsigned int value);
void _ChecksumCRC32_CreateLookupTable(unsigned int* table);

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_Calculate);
#ifdef SKIP_ASM
unsigned int _ChecksumCRC32_Calculate(unsigned int value)
{
    unsigned char bit;

    for (bit = 8; bit != 0; bit--) {
        if (value & 1) {
            value = (value >> 1) ^ 0xEDB88320;
        } else {
            value >>= 1;
        }
    }
    return value;
}
#endif

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_CreateLookupTable);
#ifdef SKIP_ASM
void _ChecksumCRC32_CreateLookupTable(unsigned int* table)
{
    unsigned int i;

    for (i = 0; i < 0x100; i++) {
        *table++ = _ChecksumCRC32_Calculate(i);
    }
}
#endif

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_Init);
#ifdef SKIP_ASM
int _ChecksumCRC32_Init(void* context)
{
    if (_ChecksumCRC32_Data.table != 0) {
        return 5;
    }
    _ChecksumCRC32_Data.table = TibExtMemAlloc(context, 0x400, 4);
    if (_ChecksumCRC32_Data.table == 0) {
        return 1;
    }
    _ChecksumCRC32_Data.context = context;
    _ChecksumCRC32_CreateLookupTable(_ChecksumCRC32_Data.table);
    _ChecksumCRC32_Data.size = 4;
    _ChecksumCRC32_Data.crc = 0xFFFFFFFF;
    _ChecksumCRC32_Data.unk08 = 0;
    return 0;
}
#endif

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_Shutdown);
#ifdef SKIP_ASM
int _ChecksumCRC32_Shutdown(void)
{
    if (_ChecksumCRC32_Data.table == 0) {
        return 6;
    }
    TibExtMemFree(_ChecksumCRC32_Data.context, (char*)_ChecksumCRC32_Data.table, 0x400, 4);
    _ChecksumCRC32_Data.table = 0;
    return 0;
}
#endif

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_IsInitialized);
#ifdef SKIP_ASM
int _ChecksumCRC32_IsInitialized(void)
{
    return _ChecksumCRC32_Data.table != 0;
}
#endif

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_Start);
#ifdef SKIP_ASM
int _ChecksumCRC32_Start(void)
{
    if (_ChecksumCRC32_Data.table == 0) {
        return 6;
    }
    _ChecksumCRC32_Data.crc = 0xFFFFFFFF;
    return 0;
}
#endif

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_CalculateBuffer);
#ifdef SKIP_ASM
// Adds size bytes of data to the running checksum.
int _ChecksumCRC32_CalculateBuffer(const void* data, unsigned int size)
{
    const unsigned char* bytes = (const unsigned char*)data;
    unsigned int crc = _ChecksumCRC32_Data.crc;
    unsigned int i;

    if (_ChecksumCRC32_Data.table == 0) {
        return 6;
    }
    if (data == 0) {
        return 2;
    }
    for (i = 0; i < size; i++) {
        crc = ((crc >> 8) & 0xFFFFFF) ^ _ChecksumCRC32_Data.table[(crc ^ bytes[i]) & 0xFF];
    }
    _ChecksumCRC32_Data.crc = crc;
    return 0;
}
#endif

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_Stop);
#ifdef SKIP_ASM
// Finishes the checksum and hands out its size and value (the size word followed by a pointer to the value).
int _ChecksumCRC32_Stop(int** result)
{
    if (_ChecksumCRC32_Data.table == 0) {
        return 6;
    }
    if (result == 0) {
        return 2;
    }
    _ChecksumCRC32_Data.unk08 = &gChecksumCRC32;
    _ChecksumCRC32_Data.size = 4;
    gChecksumCRC32 = ~_ChecksumCRC32_Data.crc;
    *result = &_ChecksumCRC32_Data.size;
    return 0;
}
#endif

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_GetSize);
#ifdef SKIP_ASM
int _ChecksumCRC32_GetSize(int* size)
{
    if (_ChecksumCRC32_Data.table == 0) {
        return 6;
    }
    if (size == 0) {
        return 2;
    }
    *size = 4;
    return 0;
}
#endif

INCLUDE_ASM("checksum/checksumcrc32", ChecksumCRC32QueryType);
#ifdef SKIP_ASM
const void* ChecksumCRC32QueryType(void)
{
    return &_ChecksumCRC32_Type;
}
#endif

#ifdef SKIP_ASM
// .rodata at this point of the file in retail (the linked build takes it from the asm piece).
const ChecksumTypeT _ChecksumCRC32_Type = {
    _ChecksumCRC32_Init, _ChecksumCRC32_Shutdown, _ChecksumCRC32_IsInitialized, _ChecksumCRC32_Start,
    _ChecksumCRC32_CalculateBuffer, (int (*)(void*))_ChecksumCRC32_Stop, _ChecksumCRC32_GetSize,
};
#endif
