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
int gLoginMemCardRequest = 0;
cPS2MemCard* gpLoginMemCard = 0;
int D_004A33DC = 0;
int D_004A33E0 = 0;
int D_004A33E4 = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A33E8[] = "%s/%s";
#endif

INCLUDE_ASM("online/sharedloginman", createSharedLoginMan__Fv);
#ifdef SKIP_ASM
void createSharedLoginMan()
{
    SharedLoginMan = new (D_00480F30, 0x20000000, 0) cSharedLoginMan;
}
#endif

INCLUDE_ASM("online/sharedloginman", destroySharedLoginMan__Fv);
#ifdef SKIP_ASM
void destroySharedLoginMan()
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
    init();
}
#endif

INCLUDE_ASM("online/sharedloginman", _$_15cSharedLoginMan);
#ifdef SKIP_ASM
cSharedLoginMan::~cSharedLoginMan()
{
    shutdown();
}
#endif

INCLUDE_ASM("online/sharedloginman", init__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::init()
{
    State = 1;
    gLoginMemCardRequest = 0;
    Unknown4 = 0;
    gSharedLoginConfig.Unknown0 = &gSharedLoginCallbacks;
    D_004A33E0 = 0;
    D_004A33DC = 0;
    D_004A33E4 = 0;
    gSharedLoginConfig.Unknown4 = 0;
    SLoginInit(&gSharedLoginConfig);
    MEM_fill(D_00537190, 0, 0x40);
    gpLoginMemCard = static_cast<cPS2MemCard*>(cMemCard::CreateInstance());
}
#endif

INCLUDE_ASM("online/sharedloginman", shutdown__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::shutdown()
{
    State = 0;
    SLoginShutdown();
    cMemCard::DeleteInstance(gpLoginMemCard);
}
#endif

INCLUDE_ASM("online/sharedloginman", sharedLoginCheckDevice__FP15cSharedLoginMan);
#ifdef SKIP_ASM
void sharedLoginCheckDevice(cSharedLoginMan* login)
{
    if (!gpLoginMemCard->IsBusy()) {
        gpLoginMemCard->CheckDevice(D_004A33DC);
    }
}
#endif

INCLUDE_ASM("online/sharedloginman", sharedLoginGetFreeSpace__FP15cSharedLoginMan);
#ifdef SKIP_ASM
int sharedLoginGetFreeSpace(cSharedLoginMan* login)
{
    return gpLoginMemCard->GetFreeSpace();
}
#endif

INCLUDE_RODATA("online/sharedloginman", D_00480F30);

INCLUDE_ASM("online/sharedloginman", sharedLoginUpdate__FP15cSharedLoginMan);
#ifdef SKIP_ASM
void sharedLoginUpdate(cSharedLoginMan* login)
{
    gpLoginMemCard->Update();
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
        if (!gpLoginMemCard->IsBusy()) {
            login->startLoad();
        }
        break;
    case 6:
        if (!gpLoginMemCard->IsBusy()) {
            login->startSave();
        }
        break;
    case 10:
        if (!gpLoginMemCard->IsBusy()) {
            login->startCreate();
        }
        break;
    case 14:
        if (!gpLoginMemCard->IsBusy()) {
            login->startDelete();
        }
        break;
    case 18:
        if (!gpLoginMemCard->IsBusy()) {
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
        if (!gpLoginMemCard->IsBusy()) {
            gpLoginMemCard->CheckDevice(0);
        }
        break;
    case 19:
        if (!gpLoginMemCard->IsBusy()) {
            gpLoginMemCard->Format();
            login->State = 0x14;
        }
        break;
    case 20:
        if (!gpLoginMemCard->IsBusy()) {
            if (gLastMcSyncResult) {
                login->State = 0x16;
            } else {
                login->State = 0x15;
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("online/sharedloginman", sharedLoginIsUnformatted__FP15cSharedLoginMan);
#ifdef SKIP_ASM
// Whether the memory card is in but not formatted (the login manager isn't used).
int sharedLoginIsUnformatted(cSharedLoginMan* login)
{
    if (gpLoginMemCard->IsAvailable()) {
        return !gpLoginMemCard->IsFormatted();
    }
    return false;
}
#endif

INCLUDE_ASM("online/sharedloginman", sharedLoginClearCardChanged__FP15cSharedLoginMan);
#ifdef SKIP_ASM
void sharedLoginClearCardChanged(cSharedLoginMan* login)
{
    gpLoginMemCard->ClearCardChanged();
}
#endif

INCLUDE_ASM("online/sharedloginman", sharedLoginCardChanged__FP15cSharedLoginMan);
#ifdef SKIP_ASM
bool sharedLoginCardChanged(cSharedLoginMan* login)
{
    return gpLoginMemCard->CardChanged();
}
#endif

INCLUDE_ASM("online/sharedloginman", sharedLoginIsAvailable__FP15cSharedLoginMan);
#ifdef SKIP_ASM
bool sharedLoginIsAvailable(cSharedLoginMan* login)
{
    return !gpLoginMemCard->IsAvailable();
}
#endif

INCLUDE_ASM("online/sharedloginman", startLoad__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::startLoad()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    MEM_fill(gLoginWorkBuffer, 0, 0x24);
    int result = SLoginLoadStart(gLoginWorkBuffer); // unused; keeping it in a local gives retail's registers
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

INCLUDE_ASM("online/sharedloginman", startSave__15cSharedLoginMan);
#ifdef SKIP_ASM
int cSharedLoginMan::startSave()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    int result = SLoginSaveStart(gLoginWorkBuffer);
    State = 7;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", startCreate__15cSharedLoginMan);
#ifdef SKIP_ASM
int cSharedLoginMan::startCreate()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    int result = SLoginCreateStart(kSaveIconData, gLoginWorkBuffer);
    State = 0xB;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", startDelete__15cSharedLoginMan);
#ifdef SKIP_ASM
int cSharedLoginMan::startDelete()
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
    MEM_fill(gLoginWorkBuffer, 0, 0x11);
    strcpy(gLoginWorkBuffer, string);
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265F68__FPCc);
#ifdef SKIP_ASM
void func_00265F68(const char* string)
{
    MEM_fill(gLoginWorkString2, 0, 0x11);
    strcpy(gLoginWorkString2, string);
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265FB8__FPCcPCv);
#ifdef SKIP_ASM
void func_00265FB8(const char* dir, const void* source)
{
    char converted[0x10];
    SFIOGetDeviceInformation(source, converted);
    MEM_fill(D_00537190, 0, 0x40);
    gpLoginMemCard->RequestGetDir(dir);
    gLoginMemCardRequest = 2;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266010__FPCv);
#ifdef SKIP_ASM
int func_00266010(const void* source)
{
    char text[16];
    int result = SFIOGetDeviceInformation(source, text);
    gLoginMemCardRequest = 9;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266038__FPCv);
#ifdef SKIP_ASM
int func_00266038(const void* source)
{
    char text[16];
    int result = SFIOGetDeviceInformation(source, text);
    gLoginMemCardRequest = 0xA;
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
    gpLoginMemCard->SelectDevice(device);
    gLoginMemCardRequest = 1;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002660A0__FPCv);
#ifdef SKIP_ASM
int func_002660A0(const void* source)
{
    char text[16];
    int result = SFIOGetDeviceInformation(source, text);
    gLoginMemCardRequest = 3;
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
    gpLoginMemCard->OpenFile(name, size);
    gLoginMemCardRequest = 4;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266148__Fv);
#ifdef SKIP_ASM
void func_00266148()
{
    gpLoginMemCard->CloseFile();
    gLoginMemCardRequest = 8;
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
    gpLoginMemCard->MakeDir(name, size);
    gLoginMemCardRequest = 0xB;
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
    gpLoginMemCard->DeleteFile(name);
    gLoginMemCardRequest = 0xC;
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
    gpLoginMemCard->DeleteFile(name);
    gLoginMemCardRequest = 0xD;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266298__FPvPci);
#ifdef SKIP_ASM
void func_00266298(void* unused, char* data, int size)
{
    gpLoginMemCard->ReadFile(data, size);
    gLoginMemCardRequest = 6;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002662C0__FPvPci);
#ifdef SKIP_ASM
void func_002662C0(void* unused, char* data, int size)
{
    gpLoginMemCard->WriteFile(data, size);
    gLoginMemCardRequest = 0xE;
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
    gpLoginMemCard->SeekFile(slot, value);
    gLoginMemCardRequest = 5;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266320__Fv);
#ifdef SKIP_ASM
void func_00266320()
{
    gpLoginMemCard->FlushFile();
    gLoginMemCardRequest = 7;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266348__Fv);
#ifdef SKIP_ASM
void func_00266348()
{
    gLoginMemCardRequest = 0xF;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266358__FPiT0);
#ifdef SKIP_ASM
// Polls the request in gLoginMemCardRequest: status 1 while the card is busy, 2 when done. Writes the
// request's result to value (a size in bytes, a flag or the last libmc result) and returns
// func_00266578's code when the card reported an error, else 0.
int func_00266358(int* status, int* value)
{
    *value = 0;
    switch (gLoginMemCardRequest) {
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
    if (gpLoginMemCard->IsBusy()) {
        *status = 1;
        return 0;
    }
    *status = 2;
    if (gpLoginMemCard->GetResult(gpLoginMemCard->Device)) {
        return func_00266578(gpLoginMemCard->GetResult(gpLoginMemCard->Device));
    }
    switch (gLoginMemCardRequest) {
    case 1:
        if (D_004A33E4 > 0) {
            *status = 1;
            D_004A33E4--;
            gpLoginMemCard->SelectDevice(D_004A33DC);
            return 0;
        }
        D_004A33E0 = 1;
        break;
    case 2:
        if (gpLoginMemCard->Unknown0054 <= 0) {
            *value = 0;
            break;
        }
        for (int i = 0; i < gpLoginMemCard->Unknown0054; i++) {
            gpLoginMemCard->GetDirEntryName(i, D_00537190);
            if (SFIOValidateFilename(D_00537190)) {
                *value = 1;
                return 0;
            }
        }
        *value = 0;
        break;
    case 5:
        *value = gLastMcSyncResult;
        break;
    case 6:
        *value = gLastMcSyncResult;
        break;
    case 14:
        *value = gLastMcSyncResult;
        break;
    case 9:
        *value = gpLoginMemCard->GetFreeSpace() << 10;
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
    gLoginMemCardRequest = 0x10;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266578__Fi);
#ifdef SKIP_ASM
// Maps a memory card error code to a result code, depending on the request in gLoginMemCardRequest. 3 when unknown.
int func_00266578(int error)
{
    switch (gLoginMemCardRequest) {
    case 1:
        break;
    case 2:
        switch (error) {
        case -2: return 9;
        case -4: return 4;
        }
        break;
    case 9:
        switch (error) {
        case -2: return 0x11;
        }
        break;
    case 4:
        switch (error) {
        case -2: return 9;
        case -3: return 0xD;
        case -4: return 4;
        case -5: return 0xD;
        case -7: return 0xD;
        }
        break;
    case 8:
        switch (error) {
        case -2: return 9;
        case -4: return 4;
        }
        return 0x11;
    case 5:
        switch (error) {
        case -2: return 9;
        case -3: return 0xE;
        case -4: return 4;
        case -5: return 0xD;
        case -8: return 0xD;
        }
        break;
    case 7:
        switch (error) {
        case -2: return 9;
        case -4: return 4;
        }
        break;
    case 6:
        switch (error) {
        case -2: return 9;
        case -4: return 4;
        case -5: return 0xD;
        }
        break;
    case 14:
        switch (error) {
        case -2: return 9;
        case -3: return 0xE;
        case -4: return 4;
        case -5: return 0xD;
        case -8: return 0xD;
        }
        break;
    case 11:
        switch (error) {
        case -2: return 9;
        case -3: return 0xE;
        case -4: return 8;
        }
        break;
    case 12:
    case 13:
        switch (error) {
        case -2: return 9;
        case -4: return 4;
        case -5: return 5;
        case -6: return 6;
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

