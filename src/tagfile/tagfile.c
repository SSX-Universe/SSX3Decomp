#include "common.h"
#include "sharedfileio.h"
#include "tagfile.h"
#include "sharedlogin.h"
#include <string.h>

// One four-byte field of a tag, stored unaligned in the file.
typedef struct TagFileQuadT {
    char bytes[4];
} TagFileQuadT;

// A tag as stored in the file: id, size and a third field, 12 bytes, unaligned.
typedef struct TagFileTagT {
    TagFileQuadT id;
    TagFileQuadT size;
    TagFileQuadT unk08;
} TagFileTagT;

// An entry of the in-memory tag map.
typedef struct TagFileMapEntryT {
    int id;
    unsigned int offset; // 0x04: where the tag starts in the data
    unsigned int size; // 0x08
    int unk0C;
} TagFileMapEntryT;

typedef struct TagFileDataT {
    char unk00[0x60];
    unsigned int fileID;    // 0x60
    char unk64[0x10];
    int unk74;
    int unk78;
    int unk7C;
    void* buffer;           // 0x80
    char unk84[0xC];
    int maxTags;            // 0x90
    int numTags;            // 0x94
    unsigned int dataEnd;   // 0x98: end of the last tag
    TagFileMapEntryT* tags; // 0x9C
} TagFileDataT;

extern TagFileDataT* _TagFileData; // NULL until TagFileInit

int _TagFileConvertSFIOError(int error);
int _TagFileOpenStart(const char* name, int unk, int device, int mode);
void _TagFileCalculateFileID(TagFileQuadT* fileID);

// What _TagFileCalculateChecksum hands back.
typedef struct TagFileChecksumT {
    int unk00;
    TagFileQuadT* value; // 0x04
} TagFileChecksumT;

void _TagFileCalculateChecksum(const void* data, unsigned int size, TagFileChecksumT** checksum);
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
#ifdef SKIP_ASM
void _TagFileExtractTag(const TagFileTagT* tag, TagFileQuadT* id, TagFileQuadT* size, TagFileQuadT* unk08)
{
    if (id != 0) {
        *id = tag->id;
    }
    if (size != 0) {
        *size = tag->size;
    }
    if (unk08 != 0) {
        *unk08 = tag->unk08;
    }
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileLocateTag);
#ifdef SKIP_ASM
// 95.2%: entry and end swap registers, see docs/problematic_functions.md
TagFileMapEntryT* _TagFileLocateTag(int id, int index)
{
    TagFileMapEntryT* entry;
    TagFileMapEntryT* end;
    int found = 0;

    for (entry = _TagFileData->tags, end = entry + _TagFileData->numTags; entry < end; entry++) {
        if (id == entry->id) {
            if (index == found) {
                return entry;
            }
            found++;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileUpdateTag);
#ifdef SKIP_ASM
// 95.2%: entry and end swap registers (as in _TagFileLocateTag), see docs/problematic_functions.md
void _TagFileUpdateTag(int id, int index, const int* value)
{
    TagFileMapEntryT* entry;
    TagFileMapEntryT* end;
    int found = 0;

    for (entry = _TagFileData->tags, end = entry + _TagFileData->numTags; entry < end; entry++) {
        if (id == entry->id) {
            if (index == found) {
                entry->unk0C = *value;
            }
            found++;
        }
    }
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileAddTagToMap);
#ifdef SKIP_ASM
// 91.3%: retail reloads _TagFileData after the value store, see docs/problematic_functions.md
unsigned int _TagFileAddTagToMap(int id, unsigned int size, const int* value)
{
    TagFileMapEntryT* entry;
    unsigned int length;

    if (_TagFileData->numTags == _TagFileData->maxTags) {
        return _TagFileData->dataEnd;
    }
    entry = _TagFileData->tags + _TagFileData->numTags;
    if (_TagFileData->numTags == 0) {
        _TagFileData->tags->offset = 0;
    }
    entry->id = id;
    entry->size = size;
    length = size + 12;
    if (length == 0) {
        length = 1;
    }
    entry->unk0C = *value;
    _TagFileData->numTags++;
    _TagFileData->dataEnd = entry->offset + length;
    if (_TagFileData->numTags != _TagFileData->maxTags) {
        entry[1].offset = _TagFileData->dataEnd;
    }
    return entry->offset;
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileCalculateChecksum);

INCLUDE_ASM("tagfile/tagfile", _TagFileCalculateFileID);
#ifdef SKIP_ASM
// 93.9%: v0/v1 swap in the final copy, see docs/problematic_functions.md
void _TagFileCalculateFileID(TagFileQuadT* fileID)
{
    TagFileChecksumT* checksum;
    unsigned int size = _TagFileData->numTags * sizeof(TagFileMapEntryT);

    if (size == 0) {
        *(int*)fileID = 0;
        return;
    }
    _TagFileCalculateChecksum(_TagFileData->tags, size, &checksum);
    *fileID = *checksum->value;
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileEncrypt);

INCLUDE_ASM("tagfile/tagfile", _TagFileDecrypt);

INCLUDE_ASM("tagfile/tagfile", _TagFileOpenStart);
#ifdef SKIP_ASM
int _TagFileOpenStart(const char* name, int unk, int device, int mode)
{
    int error = SFIOOpenStart(name, unk, device);

    _TagFileData->unk78 = 4;
    _TagFileData->dataEnd = 0;
    _TagFileData->numTags = 0;
    _TagFileData->unk74 = mode;
    return _TagFileConvertSFIOError(error);
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileParseInit);
#ifdef SKIP_ASM
int _TagFileParseInit(void)
{
    _TagFileData->unk78 = 9;
    return _TagFileConvertSFIOError(SFIOSeekStart(_TagFileData, 0, 0));
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileParseTag);
#ifdef SKIP_ASM
int _TagFileParseTag(void)
{
    TagFileDataT* data = _TagFileData;
    unsigned int size;

    data->unk78 = 7;
    size = _TagFileCalculatePaddedBufferSize(0, 1);
    return _TagFileConvertSFIOError(SFIOReadStart(_TagFileData, data->buffer, size));
}
#endif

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
int TagFileCreateStart(const char* name, int size, int device)
{
    _TagFileData->unk74 = 1;
    _TagFileData->unk78 = 1;
    return _TagFileConvertSFIOError(SFIOCreateStart(name, size, device));
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileDeleteStart);
#ifdef SKIP_ASM
int TagFileDeleteStart(const char* name, int unk, int device)
{
    _TagFileData->unk74 = 2;
    _TagFileData->unk78 = 2;
    return _TagFileConvertSFIOError(SFIODeleteStart(name, unk, device));
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileReopenStart);

INCLUDE_ASM("tagfile/tagfile", TagFileOpenStart);
#ifdef SKIP_ASM
int TagFileOpenStart(const char* name, int unk, int device)
{
    return _TagFileOpenStart(name, unk, device, 4);
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileCloseStart);
#ifdef SKIP_ASM
// 90.3%: retail reloads _TagFileData after the fileID store, see docs/problematic_functions.md
int TagFileCloseStart(TagFileT* file)
{
    _TagFileCalculateFileID((TagFileQuadT*)&file->fileID);
    _TagFileData->fileID = file->fileID;
    _TagFileData->unk74 = 3;
    _TagFileData->numTags = 0;
    _TagFileData->dataEnd = 0;
    _TagFileData->unk78 = 3;
    return _TagFileConvertSFIOError(SFIOCloseStart(file));
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileWriteStart);

INCLUDE_ASM("tagfile/tagfile", TagFileReadStart);

INCLUDE_ASM("tagfile/tagfile", TagFileGetNumber);
#ifdef SKIP_ASM
// 96.8%: v0/v1 swap in the loop setup, see docs/problematic_functions.md
int TagFileGetNumber(TagFileT* file, int id, int* count)
{
    TagFileMapEntryT* entry;
    TagFileMapEntryT* end;

    if (!TagFileIsInitialized()) {
        return 2;
    }
    if (file == 0) {
        return 4;
    }
    if (count == 0) {
        return 4;
    }
    *count = 0;
    for (entry = _TagFileData->tags, end = entry + _TagFileData->numTags; entry < end; entry++) {
        if (id == entry->id) {
            (*count)++;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileGetTagSize);
#ifdef SKIP_ASM
int TagFileGetTagSize(TagFileT* file, int id, int index, unsigned int* size)
{
    int result = 0;
    TagFileMapEntryT* entry;

    if (!TagFileIsInitialized()) {
        return 2;
    }
    if (file == 0) {
        return 4;
    }
    if (size == 0) {
        return 4;
    }
    *size = 0;
    entry = _TagFileLocateTag(id, index);
    if (entry != 0) {
        *size = entry->size;
    } else {
        result = 7;
    }
    return result;
}
#endif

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
