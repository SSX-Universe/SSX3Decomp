#ifndef TAGFILE_H
#define TAGFILE_H

// EA TagFile (libTagFile.a): tagged, checksummed and optionally encrypted save files on top of SharedFileIO.
// Names come from Burnout 3's PS2 symbols.

#ifdef __cplusplus
extern "C" {
#endif

// A TagFile handle (the caller's; SharedLogin keeps one in its dynamic data).
typedef struct TagFileT {
    char unk00[0x60];
    unsigned int fileID; // 0x60
} TagFileT;

int TagFileShutdown(void);
int TagFileCloseStart(TagFileT* file);
int TagFileCreateStart(const char* name, int size, int device);
int TagFileDeleteStart(const char* name, int unk, int device);
int TagFileGetStorageMediaInfo(void* file);
int TagFileFree(char* memory, void* context, unsigned int size, int mode);
int TagFileOpenStart(const char* name, int unk, int device);
int TagFileCalculateDataSize(unsigned int size, unsigned int* dataSize);

#ifdef __cplusplus
}
#endif

#endif
