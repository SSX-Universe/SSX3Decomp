#ifndef SHAREDFILEIO_H
#define SHAREDFILEIO_H

// EA SharedFileIO (libSharedFileIO.a), the memory card layer under SharedLogin. Names come from Burnout 3's
// PS2 symbols; the struct layouts are read from the PS2 asm.

#ifdef __cplusplus
extern "C" {
#endif

// The game's callbacks, installed by SFIOInit. Offsets match Burnout 3's CB3SFIOCallbacks members.
typedef struct SFIOCallbacksT {
    int unk00;
    int (*find)(const char* name, int device);                                  // 0x04
    int (*freeSpace)(int device);                                               // 0x08
    int (*freeEntry)(int device);                                               // 0x0C
    int (*mount)(int device);                                                   // 0x10
    int (*unMount)(int device);                                                 // 0x14
    int (*open)(const char* dir, const char* name, int device, unsigned int mode); // 0x18
    int (*close)(int handle);                                                   // 0x1C
    int (*create)(const char* dir, unsigned int size, int device);             // 0x20
    int (*remove)(const char* dir, const char* name, int device);              // 0x24
    int (*destroy)(const char* dir, int device);                               // 0x28
    int (*read)(int handle, void* data, unsigned int size);                    // 0x2C
    int (*write)(int handle, const void* data, unsigned int size);             // 0x30
    int (*seek)(int handle, int offset, int whence);                           // 0x34
    int (*flush)(int handle);                                                   // 0x38
    int (*setAttr)(int handle, unsigned int attr);                             // 0x3C
    int (*process)(int* action, int* result);                                  // 0x40
    char* (*getFile)(char* name);                                               // 0x44
    int (*getTerritory)(void);                                                  // 0x48
} SFIOCallbacksT;

typedef struct SFIOStateT {
    int state;     // 0x00: 11..13 while a recover step runs
    int action;    // 0x04: the operation in progress (1 mount, 2 find, 3 free space, 4 free entry, ...)
    int lastError; // 0x08
    int handle;    // 0x0C: the open file
} SFIOStateT;

// What SFIOCalculateSaveSize sizes: the icon and the data, each rounded up to 1 KB.
typedef struct SFIOSaveInfoT {
    int unk000;
    unsigned int dataSize; // 0x004
    char unk008[0x3C4];
    unsigned int iconSize; // 0x3CC
} SFIOSaveInfoT;

extern SFIOStateT* _SFIOState;         // 0x004A4BD8 ($gp)
extern SFIOCallbacksT* _SFIOCallbacks; // 0x004A4BDC ($gp); non-NULL once initialised

int SFIOGetFirstDevice(unsigned short devices);
int SFIOGetLastDevice(unsigned short devices);
int SFIOGetNumDevices(unsigned short devices);
void SFIOSetLastError(int error);
int SFIOGetLastError(void);
int SFIOIsInitialized(void);
int SFIOGetDeviceInformation(const void* device, char* info);
int SFIOValidateFilename(const char* name);
void SFIOCalculateSaveSize(const SFIOSaveInfoT* info, unsigned int* size, int* blocks);
void SFIOGetSignatureMethod(const void** method);
int SFIOGetReservedSize(void);
int SFIOCreateStart(const char* name, int size, int device);
int SFIODeleteStart(const char* name, int unk, int device);
int SFIOSetSystemData(const void* data);
int SFIOSeekStart(void* file, int offset, int whence);
int SFIOOpenStart(const char* name, int unk, int device);
int SFIOCloseStart(void* file);
int SFIOInit(int unk0, int unk1, void* context);
int SFIOShutdown(void);
int SFIOProcess(int* state, unsigned int* size);
int SFIOGetStorageMediaInfo(void* info);
int SFIOReadStart(void* file, void* data, unsigned int size);
int SFIOWriteStart(void* file, const void* data, unsigned int size);

int llSFIOValidateFilename(const char* name);
void llSFIOCalculateSaveSize(const SFIOSaveInfoT* info, unsigned int* size, int* blocks);
void llSFIOGetSignatureMethod(const void** method);
int llSFIOGetReservedSize(void);

#ifdef __cplusplus
}
#endif

#endif
