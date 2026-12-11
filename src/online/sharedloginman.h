#ifndef ONLINE_SHAREDLOGINMAN_H
#define ONLINE_SHAREDLOGINMAN_H

#include "common.h"
#include "dirtysock.h"
#include "sharedfileio.h"
#include "sharedlogin.h"

// Library routines (still asm); no confirmed names.
struct cSharedLoginMan;
class cPS2MemCard;

extern cSharedLoginMan* SharedLoginMan; // the object createSharedLoginMan allocates
extern int gLoginMemCardRequest; // the state the callbacks below leave for the manager
extern cPS2MemCard* gpLoginMemCard; // the memory card the functions below drive
extern int gSharedLoginDevice; // its device
extern int gSharedLoginRetries;
extern char D_004A33E8[]; // a sprintf format that joins two strings
extern char D_00480F30[]; // allocation tag
extern char D_00537190[]; // 0x40 bytes
extern int gSharedLoginDeviceFailed; // cleared when a request starts
// What the constructor passes to SLoginInit; no source name.
struct tUnknownLoginConfig {
    /* 0x0 */ const struct tUnknownLoginCallbacks* Unknown0;
    /* 0x4 */ int Unknown4;
};
extern tUnknownLoginConfig gSharedLoginConfig;
extern char gLoginWorkBuffer[]; // the request's work buffer; also the first of two 0x11-byte strings
extern char gLoginWorkString2[];

// The 8-byte object createSharedLoginMan allocates. Named from its allocation tag "cSharedLoginMan"; the instance's name
// is from the July 17 prototype's assert "!SharedLoginMan" (online/sharedloginman.cpp). Its states have no confirmed meanings.
struct cSharedLoginMan {
    cSharedLoginMan();
    ~cSharedLoginMan();
    // Unnamed (see docs/unnamed_symbols.md): set up and shut down.
    void init(); // descriptive name
    void shutdown(); // descriptive name
    void startLoad(); // starts the first request
    void requestLoad();
    void requestSave();
    void requestCreate();
    void requestDelete();
    void requestFormat();
    int startSave(); // descriptive name
    int startCreate(); // descriptive name
    int startDelete(); // descriptive name
    void resetLogin();

    /* 0x0 */ int State;
    /* 0x4 */ int Unknown4;
};

void createSharedLoginMan(); // unnamed; allocates SharedLoginMan
void sharedLoginClearCardChanged(cSharedLoginMan* login); // unnamed; ignores its argument
int sharedLoginGetFreeSpace(cSharedLoginMan* login); // unnamed; ignores its argument
void sharedLoginUpdate(cSharedLoginMan* login); // unnamed
void sharedLoginCheckDevice(cSharedLoginMan* login); // unnamed; ignores its argument
bool sharedLoginCardChanged(cSharedLoginMan* login); // unnamed; ignores its argument
void destroySharedLoginMan(); // unnamed
int sharedLoginIsUnformatted(cSharedLoginMan* login); // unnamed
bool sharedLoginIsAvailable(cSharedLoginMan* login); // unnamed; ignores its argument
void setLoginName(const char* string);
void setLoginPassword(const char* string);
int SFIOFreeSpaceCallback(const void* source);
int SFIOFreeEntryCallback(const void* source);
int SFIOUnMountCallback(const void* source);
void SFIOSetAttrCallback();
int SFIOProcessCallback(int* status, int* value);
int SFIOTranslateError(int error);

// The memory card callbacks the shared login library is given (SLoginInit); no source names. Size 0x48.
void SFIOFindCallback(const char* dir, const void* source);
void SFIOMountCallback(const void* source);
void SFIOOpenCallback(const char* first, const char* second, const void* source, int size);
void SFIOCloseCallback();
void SFIOCreateCallback(const char* first, int size, const void* source);
void SFIODeleteCallback(const char* first, const char* second, const void* source);
void SFIODestroyCallback(const char* first, const void* source);
void SFIOFlushCallback();
void SFIOGetFileCallback(char* dest);
// These three don't read their first argument; its type isn't known.
void SFIOReadCallback(void* unused, char* data, int size);
void SFIOWriteCallback(void* unused, char* data, int size);
void SFIOSeekCallback(void* unused, int slot, int mode);
struct tUnknownLoginCallbacks {
    /* 0x00 */ void (*Unknown00)(const char* dir, const void* source);
    /* 0x04 */ int (*Unknown04)(const void* source);
    /* 0x08 */ int (*Unknown08)(const void* source);
    /* 0x0C */ void (*Unknown0C)(const void* source);
    /* 0x10 */ int (*Unknown10)(const void* source);
    /* 0x14 */ void (*Unknown14)(const char* first, const char* second, const void* source, int size);
    /* 0x18 */ void (*Unknown18)();
    /* 0x1C */ void (*Unknown1C)(const char* first, int size, const void* source);
    /* 0x20 */ void (*Unknown20)(const char* first, const char* second, const void* source);
    /* 0x24 */ void (*Unknown24)(const char* first, const void* source);
    /* 0x28 */ void (*Unknown28)(void* unused, char* data, int size);
    /* 0x2C */ void (*Unknown2C)(void* unused, char* data, int size);
    /* 0x30 */ void (*Unknown30)(void* unused, int slot, int mode);
    /* 0x34 */ void (*Unknown34)();
    /* 0x38 */ void (*Unknown38)();
    /* 0x3C */ int (*Unknown3C)(int* status, int* value);
    /* 0x40 */ void (*Unknown40)(char* dest);
    /* 0x44 */ int Unknown44;
};
extern tUnknownLoginCallbacks gSharedLoginCallbacks;
extern unsigned char kSaveIconData[]; // the save icon (a PS2 .icn file) SLoginCreateStart writes to the card

#endif /* ONLINE_SHAREDLOGINMAN_H */
