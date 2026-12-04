#include "common.h"
#include "sharedfileio.h"
#include "tagfile.h"
#include "sharedlogin.h"
#include <string.h>

typedef struct TagFileDataT {
    char unk00[0x74];
    int unk74;
    int unk78;
} TagFileDataT;

extern TagFileDataT* _TagFileData; // NULL until TagFileInit

int _TagFileConvertSFIOError(int error);
int _TagFileOpenStart(const char* dir, const char* name, int device, int mode);
void _TagFileGetAlignementConstraints(int mode, int* alignment, int* unk);
unsigned int _TagFileCalculatePaddedBufferSize(unsigned int size, int mode);

extern const char D_00497550[12]; // the empty tag _TagFileDestroyTag writes and _TagFileGetReservedArea checks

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
#ifdef SKIP_ASM
// 93.3%: the + 12 lands after the add, see docs/problematic_functions.md
unsigned int _TagFileCalculatePaddedBufferSize(unsigned int size, int mode)
{
    int alignment = 4;
    unsigned int block = 1;
    unsigned int total;

    _TagFileGetAlignementConstraints(mode, &alignment, (int*)&block);
    total = size + 12;
    if (total < block) {
        return block;
    }
    return size + (block - total % block) % block + 12;
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileGetReservedArea);
#ifdef SKIP_ASM
char* _TagFileGetReservedArea(char* data, unsigned char check)
{
    char* area = data - 12;

    if (check && memcmp(area, D_00497550, 12) != 0) {
        area = 0;
    }
    return area;
}
#endif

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
#ifdef SKIP_ASM
int _TagFileParseInit(void)
{
    _TagFileData->unk78 = 9;
    return _TagFileConvertSFIOError(SFIOSeekStart(_TagFileData, 0, 0));
}
#endif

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
#ifdef SKIP_ASM
int TagFileDeleteStart(const char* dir, const char* name, int device)
{
    _TagFileData->unk74 = 2;
    _TagFileData->unk78 = 2;
    return _TagFileConvertSFIOError(SFIODeleteStart(dir, name, device));
}
#endif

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
#ifdef SKIP_ASM
int TagFileSetSystemData(const void* data)
{
    if (!TagFileIsInitialized()) {
        return 2;
    }
    return _TagFileConvertSFIOError(SFIOSetSystemData(data));
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileAlloc);

INCLUDE_ASM("tagfile/tagfile", TagFileFree);
#ifdef SKIP_ASM
int TagFileFree(char* memory, void* context, unsigned int size, int mode)
{
    int alignment = 4;
    int unk = 1;
    unsigned int padded;

    _TagFileGetAlignementConstraints(mode, &alignment, &unk);
    padded = _TagFileCalculatePaddedBufferSize(size, mode);
    if (memory == 0) {
        return 4;
    }
    TibExtMemFree(context, memory - 12, padded, alignment);
    return 0;
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileCalculateDataSize);
#ifdef SKIP_ASM
int TagFileCalculateDataSize(unsigned int size, unsigned int* dataSize)
{
    if (dataSize == 0) {
        return 4;
    }
    *dataSize = _TagFileCalculatePaddedBufferSize(size, 2);
    return 0;
}
#endif
