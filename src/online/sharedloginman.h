#ifndef ONLINE_SHAREDLOGINMAN_H
#define ONLINE_SHAREDLOGINMAN_H

#include "common.h"
#include "dirtysock.h"
#include "sharedfileio.h"
#include "sharedlogin.h"

// Library routines (still asm); no confirmed names.
struct tUnknownLoginState;
class cPS2MemCard;

extern tUnknownLoginState* D_004A33D0; // the object func_00265880 allocates
extern int D_004A33D4; // the state the callbacks below leave for the manager
extern cPS2MemCard* D_004A33D8; // the memory card the functions below drive
extern int D_004A33DC; // its device
extern int D_004A33E4;
extern char D_004A33E8[]; // a sprintf format that joins two strings
extern char D_00480F30[]; // allocation tag
extern char D_00537190[]; // 0x40 bytes
extern int D_004A33E0; // cleared when a request starts
extern char D_00442A60[];
extern char D_00442A18[];
// What the constructor passes to SLoginInit; no source name.
struct tUnknownLoginConfig {
    /* 0x0 */ const char* Unknown0;
    /* 0x4 */ int Unknown4;
};
extern tUnknownLoginConfig D_004A5B48;
extern char D_00536760[]; // the request's work buffer; also the first of two 0x11-byte strings
extern char D_00536771[];

// The 8-byte object func_00265880 allocates; no source name. Its states have no confirmed meanings.
struct tUnknownLoginState {
    tUnknownLoginState();
    ~tUnknownLoginState();
    // Unnamed (see docs/unnamed_symbols.md): set up and shut down.
    void func_00265950();
    void func_002659C0();
    // Memory card requests that don't use the object.
    void func_00266298(char* data, int size);
    void func_002662C0(char* data, int size);
    void func_002662E8(int slot, int mode);
    void func_00265D98(); // starts the first request
    void func_00265DF0();
    void func_00265E00();
    void func_00265E10();
    void func_00265E20();
    void func_00265E30();
    int func_00265E40();
    int func_00265E80();
    int func_00265EC8();
    void func_00265F00();

    /* 0x0 */ int State;
    /* 0x4 */ int Unknown4;
};

void func_00265880(); // unnamed; allocates D_004A33D0
void func_00265D08(tUnknownLoginState* login); // unnamed; ignores its argument
int func_00265A38(tUnknownLoginState* login); // unnamed; ignores its argument
void func_00265A68(tUnknownLoginState* login); // unnamed
void func_002659E8(tUnknownLoginState* login); // unnamed; ignores its argument
bool func_00265D38(tUnknownLoginState* login); // unnamed; ignores its argument
void func_002658B8(); // unnamed
int func_00265CB0(tUnknownLoginState* login); // unnamed
bool func_00265D68(tUnknownLoginState* login); // unnamed; ignores its argument
void func_00265768(int handle, int code); // unnamed
void func_00265F18(const char* string);
void func_00265F68(const char* string);
int func_00266010(const void* source);
int func_00266038(const void* source);
int func_002660A0(const void* source);
void func_00266348();
int func_00266358(int* status, int* value);
int func_00266578(int error);
void* func_00266728(void* context, int size, int alignment);
void func_00266760(void* context, char* memory);

#endif /* ONLINE_SHAREDLOGINMAN_H */
