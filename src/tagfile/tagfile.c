#include "common.h"

INCLUDE_ASM("tagfile/tagfile", _TagFileConvertSFIOError);

INCLUDE_ASM("tagfile/tagfile", _TagFileConvertCryptError);

INCLUDE_ASM("tagfile/tagfile", _TagFileConvertChecksumError);

INCLUDE_ASM("tagfile/tagfile", _TagFileGetAlignementConstraints);

INCLUDE_ASM("tagfile/tagfile", _TagFileCalculatePaddedBufferSize);

INCLUDE_ASM("tagfile/tagfile", _TagFileGetReservedArea);

INCLUDE_ASM("tagfile/tagfile", _TagFileCreateTag);

INCLUDE_ASM("tagfile/tagfile", _TagFileDestroyTag);

INCLUDE_ASM("tagfile/tagfile", _TagFileExtractTag);

INCLUDE_ASM("tagfile/tagfile", _TagFileLocateTag);

INCLUDE_ASM("tagfile/tagfile", _TagFileUpdateTag);

INCLUDE_ASM("tagfile/tagfile", _TagFileAddTagToMap);

INCLUDE_ASM("tagfile/tagfile", _TagFileCalculateChecksum);

INCLUDE_ASM("tagfile/tagfile", _TagFileCalculateFileID);

INCLUDE_ASM("tagfile/tagfile", _TagFileEncrypt);

INCLUDE_ASM("tagfile/tagfile", _TagFileDecrypt);

INCLUDE_ASM("tagfile/tagfile", _TagFileOpenStart);

INCLUDE_ASM("tagfile/tagfile", _TagFileParseInit);

INCLUDE_ASM("tagfile/tagfile", _TagFileParseTag);

INCLUDE_ASM("tagfile/tagfile", _TagFileSkipData);

INCLUDE_ASM("tagfile/tagfile", _TagFileWriteData);

INCLUDE_ASM("tagfile/tagfile", _TagFileReadData);

INCLUDE_ASM("tagfile/tagfile", _TagFileValidateData);

INCLUDE_ASM("tagfile/tagfile", TagFileIsInitialized);

INCLUDE_ASM("tagfile/tagfile", TagFileInit);

INCLUDE_ASM("tagfile/tagfile", TagFileShutdown);

INCLUDE_ASM("tagfile/tagfile", TagFileCreateStart);

INCLUDE_ASM("tagfile/tagfile", TagFileDeleteStart);

INCLUDE_ASM("tagfile/tagfile", TagFileReopenStart);

INCLUDE_ASM("tagfile/tagfile", TagFileOpenStart);

INCLUDE_ASM("tagfile/tagfile", TagFileCloseStart);

INCLUDE_ASM("tagfile/tagfile", TagFileWriteStart);

INCLUDE_ASM("tagfile/tagfile", TagFileReadStart);

INCLUDE_ASM("tagfile/tagfile", TagFileGetNumber);

INCLUDE_ASM("tagfile/tagfile", TagFileGetTagSize);

INCLUDE_ASM("tagfile/tagfile", TagFileGetStorageMediaInfo);

INCLUDE_ASM("tagfile/tagfile", TagFileProcess);

INCLUDE_ASM("tagfile/tagfile", TagFileSetSystemData);

INCLUDE_ASM("tagfile/tagfile", TagFileAlloc);

INCLUDE_ASM("tagfile/tagfile", TagFileFree);

INCLUDE_ASM("tagfile/tagfile", TagFileCalculateDataSize);
