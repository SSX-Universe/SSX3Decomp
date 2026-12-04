#include "common.h"

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOGetDeviceInformation);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOMakeSearchName);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOMakeNames);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOProcessCreate);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOProcessDelete);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOValidateFilename);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOCalculateSaveSize);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOGetSignatureMethod);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOEnableSharing);
#ifdef SKIP_ASM
void llSFIOEnableSharing(void) {}
#endif

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOGetReservedSize);

INCLUDE_ASM("sharedfileio/llsharedfileio", llSFIOValidateSystemData);
