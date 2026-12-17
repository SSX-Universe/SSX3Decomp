#ifndef SHAREDFILEIO_H
#define SHAREDFILEIO_H

// EA SharedFileIO (libSharedFileIO.a), the memory card layer under SharedLogin. Names come from Burnout 3's
// PS2 symbols; the struct layouts are read from the PS2 asm.

#ifdef __cplusplus
extern "C" {
#endif

// What SFIOCalculateSaveSize sizes: the icon and the data, each rounded up to 1 KB.
typedef struct SFIOSaveInfoT {
    int unk000;
    unsigned int dataSize; // 0x004
    char unk008[0x3C4];
    unsigned int iconSize; // 0x3CC
} SFIOSaveInfoT;

// What SFIOGetDeviceInformation reports for a device: its memory card port and slot. The type and uSlot are
// descriptive names; uPort is from a July 17 assert ("MemCardDevice == (int)DeviceInfo.uPort").
typedef struct SFIODeviceInfoT {
    unsigned char uPort; // 0x00
    unsigned char uSlot; // 0x01: descriptive name
    char unk02[0xE];
} SFIODeviceInfoT; // 0x10, descriptive name

// The library's state block: the game's callbacks (copied by SFIOInit from the struct it is passed, which starts
// at find) plus the handler tables and the system data. Callback offsets match Burnout 3's CB3SFIOCallbacks members.
typedef struct SFIOCallbacksT {
    unsigned short devices; // 0x00: bit n set when device n (port * 4 + slot) may be used
    short unk02;
    void (*find)(const char* name, int device);                                  // 0x04
    void (*freeSpace)(int device);                                               // 0x08
    void (*freeEntry)(int device);                                               // 0x0C
    void (*mount)(int device);                                                   // 0x10
    void (*unMount)(int device);                                                 // 0x14
    void (*open)(const char* dir, const char* name, int device, unsigned int mode); // 0x18
    void (*close)(int handle);                                                  // 0x1C
    void (*create)(const char* dir, unsigned int size, int device);             // 0x20
    void (*remove)(const char* dir, const char* name, int device);              // 0x24
    void (*destroy)(const char* dir, int device);                               // 0x28
    void (*read)(int handle, void* data, unsigned int size);                    // 0x2C
    void (*write)(int handle, const void* data, unsigned int size);             // 0x30
    void (*seek)(int handle, int offset, int whence);                           // 0x34
    void (*flush)(int handle);                                                   // 0x38
    void (*setAttr)(int handle, unsigned int attr);                             // 0x3C
    int (*process)(int* action, int* result);                                  // 0x40
    void (*getFile)(char* name);                                               // 0x44
    int (**processFuncs)(int error, int* state, unsigned int* size); // 0x48: _SFIOProcessFuncs, by SFIOStateT state
    int (**validateFuncs)(int error, int state, unsigned int size);  // 0x4C: _SFIOValidateFuncs, by SFIOStateT action
    SFIOSaveInfoT systemData; // 0x050: SFIOSetSystemData's copy
    unsigned int saveSize;    // 0x420
    int saveBlocks;           // 0x424
    void* context;            // 0x428: TibExtMem context
} SFIOCallbacksT; // 0x42C

// An open file as SharedFileIO tracks it (the start of TagFileT).
typedef struct SFIOFileT {
    int handle;       // 0x00
    int device;       // 0x04
    char dir[0x20];   // 0x08: built by llSFIOMakeNames
    char path[0x20];  // 0x28
    char name[0x18];  // 0x48
} SFIOFileT; // 0x60

typedef struct SFIOStateT {
    int state;     // 0x00: 11..13 while a recover step runs
    int action;    // 0x04: the operation in progress (1 mount, 2 find, 3 free space, 4 free entry, ...)
    int lastError; // 0x08
    SFIOFileT file; // 0x0C: the file the operation is on
    int unk6C;
    int unk70;
} SFIOStateT; // 0x74


// The game's callbacks as SFIOInit takes them (it copies them into SFIOCallbacksT from find on).
typedef struct SFIOGameCallbacksT {
    void (*find)(const char* name, int device);
    void (*freeSpace)(int device);
    void (*freeEntry)(int device);
    void (*mount)(int device);
    void (*unMount)(int device);
    void (*open)(const char* dir, const char* name, int device, unsigned int mode);
    void (*close)(int handle);
    void (*create)(const char* dir, unsigned int size, int device);
    void (*remove)(const char* dir, const char* name, int device);
    void (*destroy)(const char* dir, int device);
    void (*read)(int handle, void* data, unsigned int size);
    void (*write)(int handle, const void* data, unsigned int size);
    void (*seek)(int handle, int offset, int whence);
    void (*flush)(int handle);
    void (*setAttr)(int handle, unsigned int attr);
    int (*process)(int* action, int* result);
    void (*getFile)(char* name);
} SFIOGameCallbacksT;

extern SFIOStateT* _SFIOState;         // 0x004A4BD8 ($gp)
extern SFIOCallbacksT* _SFIOCallbacks; // 0x004A4BDC ($gp); non-NULL once initialised

int SFIOGetFirstDevice(unsigned short devices);
int SFIOGetLastDevice(unsigned short devices);
int SFIOGetNumDevices(unsigned short devices);
int SFIOGetNextDevice(unsigned short devices, int direction);
void SFIOSetLastError(int error);
int SFIOGetLastError(void);
// The recovery steps after a failed operation: flush, close or unmount, then report the saved error.
int SFIORecoverFlushStart(const SFIOFileT* file, int* started);
int SFIORecoverCloseStart(const SFIOFileT* file, int* started);
int SFIORecoverUnMountStart(int device, int* started);
int SFIOIsInitialized(void);
// device = port * 4 + slot (0-7); info gets {port, slot}.
int SFIOGetDeviceInformation(const void* device, SFIODeviceInfoT* info);
int SFIOValidateFilename(const char* name);
void SFIOCalculateSaveSize(const SFIOSaveInfoT* info, unsigned int* size, int* blocks);
void SFIOGetSignatureMethod(const void** method);
int SFIOGetReservedSize(void);
// device -1 picks one: the only one there is, else the first (selection 0) or the last (selection 1).
int SFIOCreateStart(const char* name, int device, int selection);
int SFIODeleteStart(const char* name, int device, int selection);
int SFIOSetSystemData(const SFIOSaveInfoT* data);
int SFIOSeekStart(const SFIOFileT* file, int offset, int whence);
int SFIOOpenStart(const char* name, int device, int selection);
int SFIOCloseStart(const SFIOFileT* file);
// devices lists the usable devices (0-7, or 9 for all of them), ended by -1.
int SFIOInit(const int* devices, const SFIOGameCallbacksT* callbacks, void* context);
int SFIOShutdown(void);
void SFIOStringToShiftJIS(const char* string, unsigned short* sjis);
void SFIOShiftJISToString(const unsigned short* sjis, char* string);
int SFIOProcess(int* state, unsigned int* size);
int SFIOGetStorageMediaInfo(SFIOFileT* info);
int SFIOReadStart(const SFIOFileT* file, void* data, unsigned int size);
int SFIOWriteStart(const SFIOFileT* file, const void* data, unsigned int size);

void llSFIOGetDeviceInformation(unsigned int device, SFIODeviceInfoT* info);
int llSFIOValidateFilename(const char* name);
void llSFIOCalculateSaveSize(const SFIOSaveInfoT* info, unsigned int* size, int* blocks);
void llSFIOGetSignatureMethod(const void** method);
int llSFIOGetReservedSize(void);
void llSFIOEnableSharing(int enable);
char* llSFIOMakeSearchName(char* search, const SFIOSaveInfoT* info, const char* name);
void llSFIOMakeNames(char* dir, char* path, const SFIOSaveInfoT* info, const char* name);
int llSFIOValidateSystemData(const SFIOSaveInfoT* data);

#ifdef __cplusplus
}
#endif

#endif
