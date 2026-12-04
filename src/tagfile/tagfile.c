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

// A checksum type's function table (ChecksumCRC32QueryType returns one).
typedef struct ChecksumTypeT {
    int (*init)();
    int (*shutdown)();
    int (*isInitialized)();
    int (*start)(void);                              // 0x0C
    int (*calculate)(const void* data, unsigned int size); // 0x10
    int (*stop)(void* result);                       // 0x14
    int (*getSize)();
} ChecksumTypeT;

// A cipher type's function table (CryptXORQueryType returns one).
typedef struct CryptTypeT {
    int (*init)();
    int (*shutdown)();
    int (*isInitialized)();
    int (*start)(const void* key, unsigned int keySize); // 0x0C
    int (*encrypt)(void* data, unsigned int size);      // 0x10
    int (*decrypt)(void* data, unsigned int size);      // 0x14
    int (*stop)(void);                                  // 0x18
} CryptTypeT;

typedef struct TagFileDataT {
    char unk00[0x60];
    unsigned int fileID;    // 0x60
    const void* cryptKey;   // 0x64
    unsigned int cryptKeySize; // 0x68
    const CryptTypeT* crypt;       // 0x6C: NULL when the file isn't encrypted
    const ChecksumTypeT* checksum; // 0x70
    int unk74;
    int unk78;
    int unk7C;
    void* buffer;           // 0x80
    unsigned int tagSize;   // 0x84: the current tag, as _TagFileWriteData writes it
    int tagUnk08;           // 0x88
    int tagID;              // 0x8C
    int maxTags;            // 0x90
    int numTags;            // 0x94
    unsigned int dataEnd;   // 0x98: end of the last tag
    TagFileMapEntryT* tags; // 0x9C
    void* context;          // 0xA0: TibExtMem context
    unsigned int tagOffset; // 0xA4: where TagFileReadStart found the tag
    unsigned char unkA8;
    char padA9[3];
} TagFileDataT; // 0xAC

extern TagFileDataT* _TagFileData; // NULL until TagFileInit

int _TagFileConvertSFIOError(int error);
int _TagFileConvertCryptError(int error);
int _TagFileConvertChecksumError(int error);
int _TagFileOpenStart(const char* name, int unk, int device, int mode);
void _TagFileCalculateFileID(TagFileQuadT* fileID);

// What _TagFileCalculateChecksum hands back.
typedef struct TagFileChecksumT {
    int unk00;
    TagFileQuadT* value; // 0x04
} TagFileChecksumT;

int _TagFileCalculateChecksum(const void* data, unsigned int size, TagFileChecksumT** checksum);
void _TagFileGetAlignementConstraints(int mode, int* alignment, int* unk);
unsigned int _TagFileCalculatePaddedBufferSize(unsigned int size, int mode);
int _TagFileDecrypt(void* data, unsigned int size);
int _TagFileEncrypt(void* data, unsigned int size);
void _TagFileCreateTag(TagFileTagT* tag, int id, unsigned int size, const int* unk08);
char* _TagFileGetReservedArea(char* data, unsigned char check);
void _TagFileExtractTag(const TagFileTagT* tag, TagFileQuadT* id, TagFileQuadT* size, TagFileQuadT* unk08);
unsigned int _TagFileAddTagToMap(int id, unsigned int size, const int* value);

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
#ifdef SKIP_ASM
// 85.3%: retail keeps a jump table whose cases repeat the defaults, see docs/problematic_functions.md
void _TagFileGetAlignementConstraints(int mode, int* alignment, int* unk)
{
    int align;
    int block;

    switch (mode) {
    case 0:
        align = 4;
        block = 1;
        break;
    case 1:
        align = 4;
        block = 1;
        break;
    case 2:
        align = 4;
        block = 1;
        break;
    case 3:
        align = 4;
        block = 1;
        break;
    case 4:
        align = 4;
        block = 1;
        break;
    default:
        align = 4;
        block = 1;
        break;
    }
    *alignment = align;
    *unk = block;
}
#endif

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
#ifdef SKIP_ASM
void _TagFileCreateTag(TagFileTagT* tag, int id, unsigned int size, const int* unk08)
{
    tag->id = *(TagFileQuadT*)&id;
    tag->size = *(TagFileQuadT*)&size;
    tag->unk08 = *(const TagFileQuadT*)unk08;
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileDestroyTag);
#ifdef SKIP_ASM
void _TagFileDestroyTag(TagFileTagT* tag)
{
    *tag = *(const TagFileTagT*)D_00497550;
}
#endif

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
#ifdef SKIP_ASM
int _TagFileCalculateChecksum(const void* data, unsigned int size, TagFileChecksumT** checksum)
{
    const ChecksumTypeT* type = _TagFileData->checksum;
    int error;

    error = type->start();
    if (error != 0) {
        goto failed;
    }
    error = type->calculate(data, size);
    if (error != 0) {
        goto failed;
    }
    error = type->stop(checksum);
    if (error != 0) {
        goto failed;
    }
    return 0;

failed:
    return _TagFileConvertChecksumError(error);
}
#endif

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
#ifdef SKIP_ASM
int _TagFileEncrypt(void* data, unsigned int size)
{
    int error;

    if (_TagFileData->crypt != 0) {
        error = _TagFileData->crypt->start(_TagFileData->cryptKey, _TagFileData->cryptKeySize);
        if (error != 0) {
            goto failed;
        }
        error = _TagFileData->crypt->encrypt(data, size);
        if (error != 0) {
            goto failed;
        }
        error = _TagFileData->crypt->stop();
        if (error != 0) {
            goto failed;
        }
    }
    return 0;

failed:
    return _TagFileConvertCryptError(error);
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileDecrypt);
#ifdef SKIP_ASM
int _TagFileDecrypt(void* data, unsigned int size)
{
    int error;

    if (_TagFileData->crypt != 0) {
        error = _TagFileData->crypt->start(_TagFileData->cryptKey, _TagFileData->cryptKeySize);
        if (error != 0) {
            goto failed;
        }
        error = _TagFileData->crypt->decrypt(data, size);
        if (error != 0) {
            goto failed;
        }
        error = _TagFileData->crypt->stop();
        if (error != 0) {
            goto failed;
        }
    }
    return 0;

failed:
    return _TagFileConvertCryptError(error);
}
#endif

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
    return _TagFileConvertSFIOError(SFIOSeekStart((const SFIOFileT*)_TagFileData, 0, 0));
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
    return _TagFileConvertSFIOError(SFIOReadStart((const SFIOFileT*)_TagFileData, data->buffer, size));
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileSkipData);
#ifdef SKIP_ASM
// 96.8%: the beq operands are swapped, see docs/problematic_functions.md
int _TagFileSkipData(void)
{
    int id;
    unsigned int size = 0;
    int error;

    _TagFileData->unk78 = 11;
    error = _TagFileDecrypt(_TagFileData->buffer, 12);
    if (error != 0) {
        return error;
    }
    _TagFileExtractTag((const TagFileTagT*)_TagFileData->buffer, (TagFileQuadT*)&id, (TagFileQuadT*)&size,
                       (TagFileQuadT*)&_TagFileData->tagUnk08);
    if (_TagFileAddTagToMap(id, size, &_TagFileData->tagUnk08) == _TagFileData->dataEnd) {
        return 5;
    }
    return _TagFileConvertSFIOError(SFIOSeekStart((const SFIOFileT*)_TagFileData, _TagFileData->dataEnd, 0));
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileWriteData);
#ifdef SKIP_ASM
int _TagFileWriteData(void)
{
    char* area;
    int error;

    _TagFileData->unk78 = 6;
    area = _TagFileGetReservedArea((char*)_TagFileData->unk7C, 1);
    if (area == 0) {
        return 4;
    }
    _TagFileCreateTag((TagFileTagT*)area, _TagFileData->tagID, _TagFileData->tagSize, &_TagFileData->tagUnk08);
    error = _TagFileEncrypt(area, 12);
    if (error != 0) {
        return error;
    }
    error = _TagFileEncrypt((void*)_TagFileData->unk7C, _TagFileData->tagSize);
    if (error != 0) {
        return error;
    }
    return _TagFileConvertSFIOError(
        SFIOWriteStart((const SFIOFileT*)_TagFileData, area, _TagFileCalculatePaddedBufferSize(_TagFileData->tagSize, 2)));
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileReadData);
#ifdef SKIP_ASM
int _TagFileReadData(void)
{
    char* area;

    _TagFileData->unk78 = 10;
    area = _TagFileGetReservedArea((char*)_TagFileData->unk7C, 0);
    return _TagFileConvertSFIOError(
        SFIOReadStart((const SFIOFileT*)_TagFileData, area, _TagFileCalculatePaddedBufferSize(_TagFileData->tagSize, 1)));
}
#endif

INCLUDE_ASM("tagfile/tagfile", _TagFileValidateData);
#ifdef SKIP_ASM
int _TagFileValidateData(void)
{
    int id;
    TagFileChecksumT* checksum = 0;
    unsigned int size = 0;
    char* area;
    int error;

    _TagFileData->unk78 = 10;
    area = _TagFileGetReservedArea((char*)_TagFileData->unk7C, 0);
    error = _TagFileDecrypt(area, 12);
    if (error != 0) {
        return error;
    }
    _TagFileExtractTag((const TagFileTagT*)area, (TagFileQuadT*)&id, (TagFileQuadT*)&size,
                       (TagFileQuadT*)&_TagFileData->tagUnk08);
    if (id != _TagFileData->tagID) {
        return 11;
    }
    if (size != _TagFileData->tagSize) {
        return 110;
    }
    error = _TagFileDecrypt((void*)_TagFileData->unk7C, _TagFileData->tagSize);
    if (error != 0) {
        return error;
    }
    error = _TagFileCalculateChecksum((void*)_TagFileData->unk7C, _TagFileData->tagSize, &checksum);
    if (error != 0) {
        return error;
    }
    if (checksum->unk00 != 4) {
        return 11;
    }
    if (memcmp(checksum->value, &_TagFileData->tagUnk08, 4) != 0) {
        return 10;
    }
    return 0;
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileIsInitialized);
#ifdef SKIP_ASM
int TagFileIsInitialized(void)
{
    return _TagFileData != 0;
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileInit);
#ifdef SKIP_ASM
int TagFileInit(const TagFileInitT* init)
{
    int error;

    if (TagFileIsInitialized()) {
        return 1;
    }
    error = SFIOInit(init->sfioUnk04, init->sfioUnk08, init->context);
    if (error != 0) {
        return _TagFileConvertSFIOError(error);
    }
    _TagFileData = (TagFileDataT*)TibExtMemAlloc(init->context, sizeof(TagFileDataT), 4);
    if (_TagFileData == 0) {
        goto noMemory;
    }
    SFIOGetSignatureMethod((const void**)&_TagFileData->checksum);
    error = _TagFileData->checksum->init(init->context);
    if (error != 0) {
        return _TagFileConvertChecksumError(error);
    }
    _TagFileData->crypt = (const CryptTypeT*)init->crypt;
    if (_TagFileData->crypt != 0) {
        error = _TagFileData->crypt->init(init->context);
        if (error != 0) {
            return _TagFileConvertCryptError(error);
        }
        _TagFileData->cryptKeySize = init->cryptKeySize;
        _TagFileData->cryptKey = TibExtMemAlloc(init->context, _TagFileData->cryptKeySize, 4);
        if (_TagFileData->cryptKey == 0) {
            goto noMemory;
        }
        memcpy((void*)_TagFileData->cryptKey, init->cryptKey, _TagFileData->cryptKeySize);
    }
    _TagFileData->maxTags = init->maxTags;
    _TagFileData->numTags = 0;
    _TagFileData->dataEnd = 0;
    _TagFileData->tags = (TagFileMapEntryT*)TibExtMemAlloc(init->context, init->maxTags * 16, 4);
    if (_TagFileData->tags == 0) {
    noMemory:
        return 6;
    }
    error = TagFileAlloc((char**)&_TagFileData->buffer, _TagFileData->context, 0, 1);
    if (error != 0) {
        return error;
    }
    _TagFileData->buffer = (char*)_TagFileData->buffer - 12;
    _TagFileData->context = init->context;
    _TagFileData->unkA8 = 0;
    return 0;
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileShutdown);
#ifdef SKIP_ASM
int TagFileShutdown(void)
{
    int error;

    if (!TagFileIsInitialized()) {
        return 2;
    }
    _TagFileDestroyTag((TagFileTagT*)_TagFileData->buffer);
    _TagFileData->buffer = (char*)_TagFileData->buffer + 12;
    error = TagFileFree((char*)_TagFileData->buffer, _TagFileData->context, 0, 1);
    if (error != 0) {
        return error;
    }
    TibExtMemFree(_TagFileData->context, (char*)_TagFileData->tags, _TagFileData->maxTags * 16, 4);
    _TagFileData->tags = 0;
    if (_TagFileData->crypt != 0) {
        error = _TagFileData->crypt->shutdown();
        if (error != 0) {
            return _TagFileConvertCryptError(error);
        }
        TibExtMemFree(_TagFileData->context, (char*)_TagFileData->cryptKey, _TagFileData->cryptKeySize, 4);
        _TagFileData->cryptKey = 0;
    }
    _TagFileData->crypt = 0;
    error = _TagFileData->checksum->shutdown();
    if (error != 0) {
        return _TagFileConvertChecksumError(error);
    }
    _TagFileData->checksum = 0;
    error = SFIOShutdown();
    if (error != 0) {
        return _TagFileConvertSFIOError(error);
    }
    TibExtMemFree(_TagFileData->context, (char*)_TagFileData, sizeof(TagFileDataT), 4);
    _TagFileData = 0;
    return 0;
}
#endif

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
#ifdef SKIP_ASM
int TagFileReopenStart(const TagFileT* file)
{
    *(TagFileT*)_TagFileData = *file;
    return _TagFileOpenStart(file->name, file->unk04, -1, 5);
}
#endif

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
    return _TagFileConvertSFIOError(SFIOCloseStart((const SFIOFileT*)file));
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileWriteStart);
#ifdef SKIP_ASM
int TagFileWriteStart(TagFileT* file, int id, int index, void* data, unsigned int size)
{
    TagFileChecksumT* checksum = 0;
    TagFileMapEntryT* tag;
    unsigned int offset;
    int error;

    _TagFileData->unk74 = 6;
    _TagFileData->unk78 = 5;
    *(TagFileT*)_TagFileData = *file;
    _TagFileData->tagSize = size;
    _TagFileData->unk7C = (int)data;
    _TagFileData->tagID = id;
    tag = _TagFileLocateTag(id, index);
    error = _TagFileCalculateChecksum((void*)_TagFileData->unk7C, _TagFileData->tagSize, &checksum);
    if (error != 0) {
        return error;
    }
    *(TagFileQuadT*)&_TagFileData->tagUnk08 = *checksum->value;
    if (tag == 0) {
        offset = _TagFileData->dataEnd;
        _TagFileAddTagToMap(id, _TagFileData->tagSize, &_TagFileData->tagUnk08);
    } else {
        offset = tag->offset;
        _TagFileUpdateTag(id, index, &_TagFileData->tagUnk08);
    }
    _TagFileCalculateFileID((TagFileQuadT*)&file->fileID);
    return _TagFileConvertSFIOError(SFIOSeekStart((const SFIOFileT*)file, offset, 0));
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileReadStart);
#ifdef SKIP_ASM
int TagFileReadStart(const TagFileT* file, int id, int index, void* data, unsigned int size)
{
    TagFileMapEntryT* tag;
    unsigned int offset;

    _TagFileData->unk74 = 8;
    _TagFileData->unk78 = 5;
    *(TagFileT*)_TagFileData = *file;
    _TagFileData->unk7C = (int)data;
    _TagFileData->tagID = id;
    _TagFileData->tagSize = size;
    tag = _TagFileLocateTag(id, index);
    if (tag == 0) {
        return 7;
    }
    if (size != tag->size) {
        return 110;
    }
    offset = tag->offset;
    _TagFileData->tagOffset = offset;
    return _TagFileConvertSFIOError(SFIOSeekStart((const SFIOFileT*)file, offset, 0));
}
#endif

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
#ifdef SKIP_ASM
int TagFileGetStorageMediaInfo(TagFileT* file)
{
    if (file == 0) {
        return 4;
    }
    *file = *(TagFileT*)_TagFileData;
    return 0;
}
#endif

INCLUDE_ASM("tagfile/tagfile", TagFileProcess);
#ifdef SKIP_ASM
// 97.7%: retail reloads *state after the first test, see docs/problematic_functions.md
int TagFileProcess(int* state, unsigned int* size)
{
    unsigned int fileID;
    char* area;
    int step;
    int error;

    if (!TagFileIsInitialized()) {
        return 2;
    }
    if (state == 0) {
        return 4;
    }
    if (size == 0) {
        return 4;
    }
    error = SFIOProcess(state, size);
    if (*state == 0 && _TagFileData->unk74 != 0) {
        return 8;
    }
    if (*state != 2) {
        goto convert;
    }
    if (error != 0 && _TagFileData->unk74 != 4 && _TagFileData->unk74 != 5) {
        goto convert;
    }
    if (_TagFileData->unk74 == 1 && error == 0) {
        _TagFileData->unkA8 = 1;
    }
    if (_TagFileData->unk74 != 1 && _TagFileData->unk74 != 4) {
        _TagFileData->unkA8 = 0;
    }

    if (_TagFileData->unk74 == 6) {
        if (_TagFileData->unk78 == 5) {
            *state = 1;
            return _TagFileWriteData();
        }
        if (_TagFileData->unk78 == 6) {
            _TagFileDestroyTag((TagFileTagT*)_TagFileGetReservedArea((char*)_TagFileData->unk7C, 0));
            if (_TagFileCalculatePaddedBufferSize(_TagFileData->tagSize, 2) != *size) {
                return 110;
            }
            *size = _TagFileData->tagSize;
            {
                int cryptError = _TagFileDecrypt((void*)_TagFileData->unk7C, _TagFileData->tagSize);
                if (cryptError != 0) {
                    return _TagFileConvertCryptError(cryptError);
                }
            }
            if (error == 0) {
                _TagFileCalculateFileID((TagFileQuadT*)&_TagFileData->fileID);
            }
        }
    }

    if (_TagFileData->unk74 == 8) {
        if (_TagFileData->unk78 == 5) {
            *state = 1;
            return _TagFileReadData();
        }
        if (_TagFileData->unk78 == 10) {
            area = _TagFileGetReservedArea((char*)_TagFileData->unk7C, 0);
            if (_TagFileCalculatePaddedBufferSize(_TagFileData->tagSize, 1) != *size) {
                error = 110;
            } else {
                *size = _TagFileData->tagSize;
                error = _TagFileValidateData();
            }
            _TagFileDestroyTag((TagFileTagT*)area);
            return error;
        }
    }

    if ((unsigned int)(_TagFileData->unk74 - 4) < 2) {
        step = _TagFileData->unk78;
        if (step == 4) {
            if (error != 0) {
                _TagFileData->unkA8 = 0;
                goto convert;
            }
            SFIOGetStorageMediaInfo((SFIOFileT*)_TagFileData);
            *state = 1;
            return _TagFileParseInit();
        }
        if (step == 9) {
            if (error != 0) {
                _TagFileData->unkA8 = 0;
                goto convert;
            }
            if (_TagFileData->unkA8 != 0) {
                _TagFileData->unkA8 = 0;
                *state = 2;
                return 0;
            }
            _TagFileData->unkA8 = 0;
            *state = 1;
            return _TagFileParseTag();
        }
        if (step == 7) {
            switch (error) {
            case 0:
                if (_TagFileData->numTags != _TagFileData->maxTags) {
                    goto skip;
                }
            case 10:
                break;
            default:
                _TagFileData->unkA8 = 0;
                goto convert;
            }
            *state = 2;
            _TagFileDestroyTag((TagFileTagT*)_TagFileData->buffer);
            _TagFileCalculateFileID((TagFileQuadT*)&fileID);
            if (_TagFileData->unk74 == 5) {
                if (memcmp(&fileID, &_TagFileData->fileID, 4) != 0) {
                    return 9;
                }
                return 0;
            }
            _TagFileData->fileID = fileID;
            return 0;

        skip:
            *state = 1;
            return _TagFileSkipData();
        }
        if (error != 0) {
            goto convert;
        }
        *state = 1;
        return _TagFileParseTag();
    }
    if (*state == 2) {
        _TagFileData->unk74 = 0;
        _TagFileData->unk78 = 0;
    }

convert:
    return _TagFileConvertSFIOError(error);
}
#endif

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
#ifdef SKIP_ASM
int TagFileAlloc(char** memory, void* context, unsigned int size, int mode)
{
    int alignment = 4;
    int block = 1;
    unsigned int padded;

    _TagFileGetAlignementConstraints(mode, &alignment, &block);
    padded = _TagFileCalculatePaddedBufferSize(size, mode);
    if (memory == 0) {
        return 4;
    }
    if ((*memory = (char*)TibExtMemAlloc(context, padded, alignment)) != 0) {
        memset(*memory, 0, padded);
        *(TagFileTagT*)*memory = *(const TagFileTagT*)D_00497550;
        *memory += 12;
        return 0;
    }
    return 6;
}
#endif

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
