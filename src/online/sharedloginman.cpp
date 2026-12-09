#include "common.h"
#include "util/bxps2memcard.h"
#include "main/memcard.h"
#include "online/sharedloginman.h"
#include "realmem.h"
#include "bx/memman.h"
#include <string.h>
#include <stdio.h>

tUnknownLoginCallbacks gSharedLoginCallbacks = {
    func_00265FB8, func_00266010, func_00266038, func_00266060, func_002660A0, func_002660C8,
    func_00266148, func_00266170, func_002661D8, func_00266240,
    func_00266298, func_002662C0, func_002662E8,
    func_00266320, func_00266348, func_00266358, func_00266550, 0
};

unsigned char kSaveIconData[] = {
#include "online/sharedloginicon.inc"
};

cSharedLoginMan* SharedLoginMan = 0;
int D_004A33D4 = 0;
cPS2MemCard* D_004A33D8 = 0;
int D_004A33DC = 0;
int D_004A33E0 = 0;
int D_004A33E4 = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A33E8[] = "%s/%s";
#endif

INCLUDE_ASM("online/sharedloginman", func_00265880__Fv);
#ifdef SKIP_ASM
void func_00265880()
{
    SharedLoginMan = new (D_00480F30, 0x20000000, 0) cSharedLoginMan;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002658B8__Fv);
#ifdef SKIP_ASM
void func_002658B8()
{
    if (SharedLoginMan != 0) {
        delete SharedLoginMan;
        SharedLoginMan = 0;
    }
}
#endif

INCLUDE_ASM("online/sharedloginman", __15cSharedLoginMan);
#ifdef SKIP_ASM
cSharedLoginMan::cSharedLoginMan()
{
    func_00265950();
}
#endif

INCLUDE_ASM("online/sharedloginman", _$_15cSharedLoginMan);
#ifdef SKIP_ASM
cSharedLoginMan::~cSharedLoginMan()
{
    func_002659C0();
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265950__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::func_00265950()
{
    State = 1;
    D_004A33D4 = 0;
    Unknown4 = 0;
    D_004A5B48.Unknown0 = &gSharedLoginCallbacks;
    D_004A33E0 = 0;
    D_004A33DC = 0;
    D_004A33E4 = 0;
    D_004A5B48.Unknown4 = 0;
    SLoginInit(&D_004A5B48);
    MEM_fill(D_00537190, 0, 0x40);
    D_004A33D8 = static_cast<cPS2MemCard*>(cMemCard::CreateInstance());
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002659C0__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::func_002659C0()
{
    State = 0;
    SLoginShutdown();
    cMemCard::DeleteInstance(D_004A33D8);
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002659E8__FP15cSharedLoginMan);
#ifdef SKIP_ASM
void func_002659E8(cSharedLoginMan* login)
{
    if (!D_004A33D8->IsBusy()) {
        D_004A33D8->CheckDevice(D_004A33DC);
    }
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265A38__FP15cSharedLoginMan);
#ifdef SKIP_ASM
int func_00265A38(cSharedLoginMan* login)
{
    return D_004A33D8->GetFreeSpace();
}
#endif

INCLUDE_RODATA("online/sharedloginman", D_00480F30);

INCLUDE_ASM("online/sharedloginman", func_00265A68__FP15cSharedLoginMan);
#ifdef SKIP_ASM
void func_00265A68(cSharedLoginMan* login)
{
    D_004A33D8->Update();
    int status = 0;
    switch (login->State) {
    case 0:
    case 1:
    case 5:
    case 9:
    case 13:
    case 17:
    case 22:
        break;
    case 2:
        if (!D_004A33D8->IsBusy()) {
            login->func_00265D98();
        }
        break;
    case 6:
        if (!D_004A33D8->IsBusy()) {
            login->func_00265E40();
        }
        break;
    case 10:
        if (!D_004A33D8->IsBusy()) {
            login->func_00265E80();
        }
        break;
    case 14:
        if (!D_004A33D8->IsBusy()) {
            login->func_00265EC8();
        }
        break;
    case 18:
        if (!D_004A33D8->IsBusy()) {
            login->func_00265F00();
        }
        break;
    case 3:
    case 7:
    case 11:
    case 15:
        login->Unknown4 = SLoginProcess(&status);
        if (login->Unknown4 == 0) {
            if (status == 2) {
                login->State += 1;
            }
        } else {
            login->State += 2;
        }
        break;
    case 4:
    case 8:
    case 12:
    case 16:
    case 21:
        if (!D_004A33D8->IsBusy()) {
            D_004A33D8->CheckDevice(0);
        }
        break;
    case 19:
        if (!D_004A33D8->IsBusy()) {
            D_004A33D8->Format();
            login->State = 0x14;
        }
        break;
    case 20:
        if (!D_004A33D8->IsBusy()) {
            if (D_004A3940) {
                login->State = 0x16;
            } else {
                login->State = 0x15;
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265CB0__FP15cSharedLoginMan);
#ifdef SKIP_ASM
bool func_00265CB0()
{
    if (D_004A33D8->IsAvailable()) {
        return !D_004A33D8->IsFormatted();
    }
    return false;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265D08__FP15cSharedLoginMan);
#ifdef SKIP_ASM
void func_00265D08(cSharedLoginMan* login)
{
    D_004A33D8->ClearCardChanged();
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265D38__FP15cSharedLoginMan);
#ifdef SKIP_ASM
bool func_00265D38(cSharedLoginMan* login)
{
    return D_004A33D8->CardChanged();
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265D68__FP15cSharedLoginMan);
#ifdef SKIP_ASM
bool func_00265D68(cSharedLoginMan* login)
{
    return !D_004A33D8->IsAvailable();
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265D98__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::func_00265D98()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    MEM_fill(D_00536760, 0, 0x24);
    int result = SLoginLoadStart(D_00536760); // unused; keeping it in a local gives retail's registers
    State = 3;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265DF0__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::func_00265DF0()
{
    State = 2;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E00__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::func_00265E00()
{
    State = 6;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E10__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::func_00265E10()
{
    State = 0xA;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E20__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::func_00265E20()
{
    State = 0xE;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E30__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::func_00265E30()
{
    State = 0x12;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E40__15cSharedLoginMan);
#ifdef SKIP_ASM
int cSharedLoginMan::func_00265E40()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    int result = SLoginSaveStart(D_00536760);
    State = 7;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E80__15cSharedLoginMan);
#ifdef SKIP_ASM
int cSharedLoginMan::func_00265E80()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    int result = SLoginCreateStart(kSaveIconData, D_00536760);
    State = 0xB;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265EC8__15cSharedLoginMan);
#ifdef SKIP_ASM
int cSharedLoginMan::func_00265EC8()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    int result = SLoginDeleteStart();
    State = 0xF;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265F00__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::func_00265F00()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    State = 0x13;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265F18__FPCc);
#ifdef SKIP_ASM
void func_00265F18(const char* string)
{
    MEM_fill(D_00536760, 0, 0x11);
    strcpy(D_00536760, string);
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265F68__FPCc);
#ifdef SKIP_ASM
void func_00265F68(const char* string)
{
    MEM_fill(D_00536771, 0, 0x11);
    strcpy(D_00536771, string);
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265FB8__FPCcPCv);
#ifdef SKIP_ASM
void func_00265FB8(const char* dir, const void* source)
{
    char converted[0x10];
    SFIOGetDeviceInformation(source, converted);
    MEM_fill(D_00537190, 0, 0x40);
    D_004A33D8->func_002C6810(dir);
    D_004A33D4 = 2;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266010__FPCv);
#ifdef SKIP_ASM
int func_00266010(const void* source)
{
    char text[16];
    int result = SFIOGetDeviceInformation(source, text);
    D_004A33D4 = 9;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266038__FPCv);
#ifdef SKIP_ASM
int func_00266038(const void* source)
{
    char text[16];
    int result = SFIOGetDeviceInformation(source, text);
    D_004A33D4 = 0xA;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266060__FPCv);
#ifdef SKIP_ASM
void func_00266060(const void* source)
{
    unsigned char converted[0x10];
    SFIOGetDeviceInformation(source, reinterpret_cast<char*>(converted));
    D_004A33E4 = 9;
    int device = converted[0];
    D_004A33DC = device;
    D_004A33D8->func_002C67E8(device);
    D_004A33D4 = 1;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002660A0__FPCv);
#ifdef SKIP_ASM
int func_002660A0(const void* source)
{
    char text[16];
    int result = SFIOGetDeviceInformation(source, text);
    D_004A33D4 = 3;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002660C8__FPCcT0PCvi);
#ifdef SKIP_ASM
void func_002660C8(const char* first, const char* second, const void* source, int size)
{
    char converted[0x10];
    char name[0x50];
    SFIOGetDeviceInformation(source, converted);
    sprintf(name, D_004A33E8, first, second);
    D_004A33D8->func_002C6968(name, size);
    D_004A33D4 = 4;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266148__Fv);
#ifdef SKIP_ASM
void func_00266148()
{
    D_004A33D8->func_002C6A08();
    D_004A33D4 = 8;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266170__FPCciPCv);
#ifdef SKIP_ASM
void func_00266170(const char* first, int size, const void* source)
{
    char converted[0x10];
    char name[0x50];
    SFIOGetDeviceInformation(source, converted);
    strcpy(name, first);
    D_004A33D8->func_002C6C50(name, size);
    D_004A33D4 = 0xB;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002661D8__FPCcT0PCv);
#ifdef SKIP_ASM
void func_002661D8(const char* first, const char* second, const void* source)
{
    char converted[0x10];
    char name[0x50];
    SFIOGetDeviceInformation(source, converted);
    sprintf(name, D_004A33E8, first, second);
    D_004A33D8->func_002C6CE0(name);
    D_004A33D4 = 0xC;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266240__FPCcPCv);
#ifdef SKIP_ASM
void func_00266240(const char* first, const void* source)
{
    char converted[0x10];
    char name[0x50];
    SFIOGetDeviceInformation(source, converted);
    strcpy(name, first);
    D_004A33D8->func_002C6CE0(name);
    D_004A33D4 = 0xD;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266298__FPvPci);
#ifdef SKIP_ASM
void func_00266298(void* unused, char* data, int size)
{
    D_004A33D8->func_002C6B50(data, size);
    D_004A33D4 = 6;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002662C0__FPvPci);
#ifdef SKIP_ASM
void func_002662C0(void* unused, char* data, int size)
{
    D_004A33D8->func_002C6BD0(data, size);
    D_004A33D4 = 0xE;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002662E8__FPvii);
#ifdef SKIP_ASM
void func_002662E8(void* unused, int slot, int mode)
{
    int value = 0;
    if (mode != 0) {
        value = mode == 1;
    }
    D_004A33D8->func_002C6A60(slot, value);
    D_004A33D4 = 5;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266320__Fv);
#ifdef SKIP_ASM
void func_00266320()
{
    D_004A33D8->func_002C6AE0();
    D_004A33D4 = 7;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266348__Fv);
#ifdef SKIP_ASM
void func_00266348()
{
    D_004A33D4 = 0xF;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266358__FPiT0);
#ifdef SKIP_ASM
// Polls the request in D_004A33D4: status 1 while the card is busy, 2 when done. Writes the
// request's result to value (a size in bytes, a flag or the last libmc result) and returns
// func_00266578's code when the card reported an error, else 0.
int func_00266358(int* status, int* value)
{
    *value = 0;
    switch (D_004A33D4) {
    case 3:
    case 15:
    case 16:
        *status = 2;
        return 0;
    case 10:
        *status = 2;
        *value = 0x800;
        return 0;
    }
    if (D_004A33D8->IsBusy()) {
        *status = 1;
        return 0;
    }
    *status = 2;
    if (D_004A33D8->func_002C51D0(D_004A33D8->Device)) {
        return func_00266578(D_004A33D8->func_002C51D0(D_004A33D8->Device));
    }
    switch (D_004A33D4) {
    case 1:
        if (D_004A33E4 > 0) {
            *status = 1;
            D_004A33E4--;
            D_004A33D8->func_002C67E8(D_004A33DC);
            return 0;
        }
        D_004A33E0 = 1;
        break;
    case 2:
        if (D_004A33D8->Unknown0054 <= 0) {
            *value = 0;
            break;
        }
        for (int i = 0; i < D_004A33D8->Unknown0054; i++) {
            D_004A33D8->func_002C68C8(i, D_00537190);
            if (SFIOValidateFilename(D_00537190)) {
                *value = 1;
                return 0;
            }
        }
        *value = 0;
        break;
    case 5:
        *value = D_004A3940;
        break;
    case 6:
        *value = D_004A3940;
        break;
    case 14:
        *value = D_004A3940;
        break;
    case 9:
        *value = D_004A33D8->GetFreeSpace() << 10;
        break;
    case 0:
    case 3:
    case 4:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266550__FPc);
#ifdef SKIP_ASM
void func_00266550(char* dest)
{
    strcpy(dest, D_00537190);
    D_004A33D4 = 0x10;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266578__Fi);
#ifdef SKIP_ASM
// Maps a memory card error code to a result code, depending on the request in D_004A33D4. 3 when unknown.
// 88.39%: the states that default to 3 break out to the one shared return; see docs/problematic_functions.md.
int func_00266578(int error)
{
    switch (D_004A33D4) {
    case 1:
    case 3:
    case 10:
        break;
    case 2:
        switch (error) {
        case -4:
            return 4;
        case -2:
            return 9;
        }
        break;
    case 9:
        switch (error) {
        case -2:
            return 0x11;
        }
        break;
    case 4:
        switch (error) {
        case -7:
        case -5:
        case -3:
            return 0xD;
        case -4:
            return 4;
        case -2:
            return 9;
        }
        break;
    case 8:
        switch (error) {
        case -4:
            return 4;
        case -2:
            return 9;
        }
        return 0x11;
    case 5:
        switch (error) {
        case -8:
        case -5:
            return 0xD;
        case -4:
            return 4;
        case -3:
            return 0xE;
        case -2:
            return 9;
        }
        break;
    case 7:
        switch (error) {
        case -4:
            return 4;
        case -2:
            return 9;
        }
        break;
    case 6:
        switch (error) {
        case -4:
            return 4;
        case -5:
            return 0xD;
        case -2:
            return 9;
        }
        break;
    case 14:
        switch (error) {
        case -8:
        case -5:
            return 0xD;
        case -4:
            return 4;
        case -3:
            return 0xE;
        case -2:
            return 9;
        }
        break;
    case 11:
        switch (error) {
        case -3:
            return 0xE;
        case -4:
            return 8;
        case -2:
            return 9;
        }
        break;
    case 12:
    case 13:
        switch (error) {
        case -5:
            return 5;
        case -6:
            return 6;
        case -4:
            return 4;
        case -2:
            return 9;
        }
        break;
    }
    return 3;
}
#endif

INCLUDE_ASM("online/sharedloginman", TibExtMemAlloc);
#ifdef SKIP_ASM
// The library's allocator callback: 0x400 spare bytes; 0x20 asks for another kind of memory.
void* TibExtMemAlloc(void* context, int size, int alignment)
{
    int flags = alignment == 0x20 ? 0x23000000 : 0x20000000;
    return new ("TibExtMemAlloc", flags, 0) char[size + 0x400];
}
#endif

INCLUDE_ASM("online/sharedloginman", TibExtMemFree);
#ifdef SKIP_ASM
// The matching free callback.
void TibExtMemFree(void* context, char* memory, int size, int alignment)
{
    if (memory) {
        delete[] memory;
    }
}
#endif

INCLUDE_RODATA("online/sharedloginman", D_00481080);

