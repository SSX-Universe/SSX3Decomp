#include "common.h"
#include "sharedfileio.h"

const void* ChecksumCRC32QueryType(void);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOGetDeviceInformation);
#ifdef SKIP_ASM
void llSFIOGetDeviceInformation(unsigned int device, char* info)
{
    switch (device) {
    case 0:
        info[0] = 0;
        info[1] = 0;
        break;
    case 1:
        info[0] = 0;
        info[1] = 1;
        break;
    case 2:
        info[0] = 0;
        info[1] = 2;
        break;
    case 3:
        info[0] = 0;
        info[1] = 3;
        break;
    case 4:
        info[1] = 0;
        info[0] = 1;
        break;
    case 5:
        info[0] = 1;
        info[1] = 1;
        break;
    case 6:
        info[0] = 1;
        info[1] = 2;
        break;
    case 7:
        info[0] = 1;
        info[1] = 3;
        break;
    }
}
#endif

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
void llSFIOEnableSharing(int enable) {}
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
int llSFIOValidateSystemData(const SFIOSaveInfoT* data)
{
    int result = 0xC;

    if (data != 0) {
        result = 0;
    }
    return result;
}
#endif
