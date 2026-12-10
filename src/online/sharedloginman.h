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
extern int D_004A33DC; // its device
extern int D_004A33E4;
extern char D_004A33E8[]; // a sprintf format that joins two strings
extern char D_00480F30[]; // allocation tag
extern char D_00537190[]; // 0x40 bytes
extern int D_004A33E0; // cleared when a request starts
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
    void func_00265DF0();
    void func_00265E00();
    void func_00265E10();
    void func_00265E20();
    void func_00265E30();
    int startSave(); // descriptive name
    int startCreate(); // descriptive name
    int startDelete(); // descriptive name
    void func_00265F00();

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
void func_00265F18(const char* string);
void func_00265F68(const char* string);
int func_00266010(const void* source);
int func_00266038(const void* source);
int func_002660A0(const void* source);
void func_00266348();
int func_00266358(int* status, int* value);
int func_00266578(int error);

// The memory card callbacks the shared login library is given (SLoginInit); no source names. Size 0x48.
void func_00265FB8(const char* dir, const void* source);
void func_00266060(const void* source);
void func_002660C8(const char* first, const char* second, const void* source, int size);
void func_00266148();
void func_00266170(const char* first, int size, const void* source);
void func_002661D8(const char* first, const char* second, const void* source);
void func_00266240(const char* first, const void* source);
void func_00266320();
void func_00266550(char* dest);
// These three don't read their first argument; its type isn't known.
void func_00266298(void* unused, char* data, int size);
void func_002662C0(void* unused, char* data, int size);
void func_002662E8(void* unused, int slot, int mode);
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
