#ifndef TAGFILE_H
#define TAGFILE_H

// EA TagFile (libTagFile.a): tagged, checksummed and optionally encrypted save files on top of SharedFileIO.
// Names come from Burnout 3's PS2 symbols.

#ifdef __cplusplus
extern "C" {
#endif

// A TagFile handle (the caller's; SharedLogin keeps one in its dynamic data).
// TagFileGetStorageMediaInfo copies it out of the library's data and TagFileReopenStart copies it back.
typedef struct TagFileT {
    int unk00;
    int unk04;           // 0x04: passed back to _TagFileOpenStart on reopen
    char unk08[0x40];
    char name[0x18];     // 0x48: the file name
    unsigned int fileID; // 0x60
} TagFileT;

// What TagFileInit takes.
typedef struct TagFileInitT {
    int maxTags;               // 0x00
    const int* devices;                        // 0x04: passed to SFIOInit
    const struct SFIOGameCallbacksT* callbacks; // 0x08: passed to SFIOInit
    const void* cryptKey;      // 0x0C
    unsigned int cryptKeySize; // 0x10
    const void* crypt;         // 0x14: a cipher type (CryptXORQueryType), or NULL
    void* context;             // 0x18: TibExtMem context
} TagFileInitT;

int TagFileInit(const TagFileInitT* init);
int TagFileIsInitialized(void);
int TagFileShutdown(void);
int TagFileAlloc(char** memory, void* context, unsigned int size, int mode);
int TagFileWriteStart(TagFileT* file, int id, int index, void* data, unsigned int size);
int TagFileProcess(int* state, unsigned int* size);
int TagFileReadStart(const TagFileT* file, int id, int index, void* data, unsigned int size);
int TagFileCloseStart(TagFileT* file);
int TagFileCreateStart(const char* name, int size, int device);
int TagFileDeleteStart(const char* name, int unk, int device);
int TagFileGetStorageMediaInfo(TagFileT* file);
int TagFileReopenStart(const TagFileT* file);
int TagFileFree(char* memory, void* context, unsigned int size, int mode);
int TagFileOpenStart(const char* name, int unk, int device);
int TagFileCalculateDataSize(unsigned int size, unsigned int* dataSize);

#ifdef __cplusplus
}
#endif

#endif
