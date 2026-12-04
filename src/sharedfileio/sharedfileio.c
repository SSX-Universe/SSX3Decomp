#include "common.h"

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetFirstDevice);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetLastDevice);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetNextDevice);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetNumDevices);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOSetLastError);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetLastError);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIORecoverFlushStart);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIORecoverCloseStart);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIORecoverUnMountStart);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateNoAction);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateMount);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateFind);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateSeekReadWrite);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateFlush);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateClose);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateUnMount);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateCreate);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateOpen);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateDelete);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateDestroy);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateGetFreeSpace);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateGetFreeEntry);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOValidateSetAttr);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessNoAction);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessOpen);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessSeekReadWrite);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessClose);

INCLUDE_ASM("sharedfileio/sharedfileio", _SFIOProcessRecover);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOIsInitialized);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOInit);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOShutdown);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetStorageMediaInfo);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIODeleteStart);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOCreateStart);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOOpenStart);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOCloseStart);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOSeekStart);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOReadStart);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOWriteStart);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOProcess);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetDeviceInformation);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOSetSystemData);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOValidateFilename);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOStringToShiftJIS);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOShiftJISToString);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOCalculateSaveSize);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetSignatureMethod);

INCLUDE_ASM("sharedfileio/sharedfileio", SFIOGetReservedSize);
