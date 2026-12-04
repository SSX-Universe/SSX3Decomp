#include "common.h"
#include "sharedfileio.h"

const void* ChecksumCRC32QueryType(void);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOGetDeviceInformation);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOMakeSearchName);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOMakeNames);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOProcessCreate);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOProcessDelete);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOValidateFilename);
#ifdef SKIP_ASM
int llSFIOValidateFilename(const char* name)
{
    return 1;
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOCalculateSaveSize);
#ifdef SKIP_ASM
// 43.9%: GCC uses conditional moves where retail branches, see docs/problematic_functions.md
void llSFIOCalculateSaveSize(const SFIOSaveInfoT* info, unsigned int* size, int* blocks)
{
    unsigned int icon = info->iconSize;
    unsigned int iconKB = (icon & 0x3FF) ? (icon >> 10) + 1 : icon >> 10;
    unsigned int data = info->dataSize;
    unsigned int dataKB = (data & 0x3FF) ? (data >> 10) + 1 : data >> 10;

    *size = (iconKB << 10) + (dataKB << 10) + 0x1400;
    *blocks = 3;
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOGetSignatureMethod);
#ifdef SKIP_ASM
void llSFIOGetSignatureMethod(const void** method)
{
    const void* type = ChecksumCRC32QueryType();

    if (method != 0) {
        *method = type;
    }
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOEnableSharing);
#ifdef SKIP_ASM
void llSFIOEnableSharing(void) {}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOGetReservedSize);
#ifdef SKIP_ASM
int llSFIOGetReservedSize(void)
{
    return 0;
}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOValidateSystemData);
#ifdef SKIP_ASM
int llSFIOValidateSystemData(const void* data)
{
    int result = 0xC;

    if (data != 0) {
        result = 0;
    }
    return result;
}
#endif
