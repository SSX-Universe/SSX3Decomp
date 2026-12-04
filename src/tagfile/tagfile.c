#include "common.h"
#include "sharedfileio.h"
#include "tagfile.h"

typedef struct TagFileDataT {
    char unk00[0x74];
    int unk74;
    int unk78;
} TagFileDataT;

extern TagFileDataT* _TagFileData; // NULL until TagFileInit

int _TagFileConvertSFIOError(int error);
int _TagFileOpenStart(const char* dir, const char* name, int device, int mode);

INCLUDE_ASM("tagfile/tagfile", _TagFileConvertSFIOError);
#ifdef SKIP_ASM
int _TagFileConvertSFIOError(int error)
{
    switch (error) {
    case 0:
        return 0;
    default:
        return error + 100;
    }
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileConvertCryptError);
#ifdef SKIP_ASM
int _TagFileConvertCryptError(int error)
{
    switch (error) {
    case 0:
        return 0;
    default:
        return error + 200;
    }
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileConvertChecksumError);
#ifdef SKIP_ASM
int _TagFileConvertChecksumError(int error)
{
    switch (error) {
    case 0:
        return 0;
    default:
        return error + 300;
    }
}
#endif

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
#ifdef SKIP_ASM
int TagFileIsInitialized(void)
{
    return _TagFileData != 0;
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileInit);

INCLUDE_ASM("tagfile/tagfile", TagFileShutdown);

INCLUDE_ASM("tagfile/tagfile", TagFileCreateStart);
#ifdef SKIP_ASM
int TagFileCreateStart(const char* dir, unsigned int size, int device)
{
    _TagFileData->unk74 = 1;
    _TagFileData->unk78 = 1;
    return _TagFileConvertSFIOError(SFIOCreateStart(dir, size, device));
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileDeleteStart);

INCLUDE_ASM("tagfile/tagfile", TagFileReopenStart);

INCLUDE_ASM("tagfile/tagfile", TagFileOpenStart);
#ifdef SKIP_ASM
int TagFileOpenStart(const char* dir, const char* name, int device)
{
    return _TagFileOpenStart(dir, name, device, 4);
}
#endif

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
