#include "common.h"

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_Calculate);

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_CreateLookupTable);

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_Init);

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_Shutdown);

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_IsInitialized);

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_Start);

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_CalculateBuffer);

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_Stop);

INCLUDE_ASM("checksum/checksumcrc32", _ChecksumCRC32_GetSize);

INCLUDE_ASM("checksum/checksumcrc32", ChecksumCRC32QueryType);
