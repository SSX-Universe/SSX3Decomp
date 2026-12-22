#include "common.h"
#include "util/bxps2memcard.h"
#include "main/memcard.h"
#include "online/sharedloginman.h"
#include "realmem.h"
#include "bx/memman.h"
#include <string.h>
#include <stdio.h>

tSLoginCallbacks gSharedLoginCallbacks = {
    SFIOFindCallback, SFIOFreeSpaceCallback, SFIOFreeEntryCallback, SFIOMountCallback, SFIOUnMountCallback, SFIOOpenCallback,
    SFIOCloseCallback, SFIOCreateCallback, SFIODeleteCallback, SFIODestroyCallback,
    SFIOReadCallback, SFIOWriteCallback, SFIOSeekCallback,
    SFIOFlushCallback, SFIOSetAttrCallback, SFIOProcessCallback, SFIOGetFileCallback, 0
};

unsigned char kSaveIconData[] = {
#include "online/sharedloginicon.inc"
};

cSharedLoginMan* SharedLoginMan = 0;
int gLoginMemCardRequest = 0;
cPS2MemCard* gpLoginMemCard = 0;
int MemCardDevice = 0;
int gSharedLoginDeviceFailed = 0;
int gSharedLoginRetries = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A33E8[] = "%s/%s";
#endif

#ifdef SKIP_ASM
tLoginConfig gSharedLoginConfig; // a gp-addressed common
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
    Error = 0;
    gSharedLoginConfig.Callbacks = &gSharedLoginCallbacks;
    gSharedLoginDeviceFailed = 0;
    MemCardDevice = 0;
    gSharedLoginRetries = 0;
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
        gpLoginMemCard->CheckDevice(MemCardDevice);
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
            login->resetLogin();
        }
        break;
    case 3:
    case 7:
    case 11:
    case 15:
        login->Error = SLoginProcess(&status);
        if (login->Error == 0) {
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
    Error = 0;
    gSharedLoginDeviceFailed = 0;
    MEM_fill(&AccountData, 0, sizeof(AccountData));
    int result = SLoginLoadStart(&AccountData); // unused; keeping it in a local gives retail's registers
    State = 3;
}
#endif

INCLUDE_ASM("online/sharedloginman", requestLoad__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::requestLoad()
{
    State = 2;
}
#endif

INCLUDE_ASM("online/sharedloginman", requestSave__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::requestSave()
{
    State = 6;
}
#endif

INCLUDE_ASM("online/sharedloginman", requestCreate__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::requestCreate()
{
    State = 0xA;
}
#endif

INCLUDE_ASM("online/sharedloginman", requestDelete__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::requestDelete()
{
    State = 0xE;
}
#endif

INCLUDE_ASM("online/sharedloginman", requestFormat__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::requestFormat()
{
    State = 0x12;
}
#endif

INCLUDE_ASM("online/sharedloginman", startSave__15cSharedLoginMan);
#ifdef SKIP_ASM
int cSharedLoginMan::startSave()
{
    Error = 0;
    gSharedLoginDeviceFailed = 0;
    int result = SLoginSaveStart(&AccountData);
    State = 7;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", startCreate__15cSharedLoginMan);
#ifdef SKIP_ASM
int cSharedLoginMan::startCreate()
{
    Error = 0;
    gSharedLoginDeviceFailed = 0;
    int result = SLoginCreateStart(kSaveIconData, &AccountData);
    State = 0xB;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", startDelete__15cSharedLoginMan);
#ifdef SKIP_ASM
int cSharedLoginMan::startDelete()
{
    Error = 0;
    gSharedLoginDeviceFailed = 0;
    int result = SLoginDeleteStart();
    State = 0xF;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", resetLogin__15cSharedLoginMan);
#ifdef SKIP_ASM
void cSharedLoginMan::resetLogin()
{
    Error = 0;
    gSharedLoginDeviceFailed = 0;
    State = 0x13;
}
#endif

INCLUDE_ASM("online/sharedloginman", setLoginName__FPCc);
#ifdef SKIP_ASM
void setLoginName(const char* string)
{
    MEM_fill(AccountData.strAccountName, 0, sizeof(AccountData.strAccountName));
    strcpy(AccountData.strAccountName, string);
}
#endif

INCLUDE_ASM("online/sharedloginman", setLoginPassword__FPCc);
#ifdef SKIP_ASM
void setLoginPassword(const char* string)
{
    MEM_fill(AccountData.strAccountPassword, 0, sizeof(AccountData.strAccountPassword));
    strcpy(AccountData.strAccountPassword, string);
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOFindCallback__FPCcPCv);
#ifdef SKIP_ASM
void SFIOFindCallback(const char* dir, const void* source)
{
    SFIODeviceInfoT DeviceInfo;
    SFIOGetDeviceInformation(source, &DeviceInfo);
    MEM_fill(D_00537190, 0, 0x40);
    gpLoginMemCard->RequestGetDir(dir);
    gLoginMemCardRequest = 2;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOFreeSpaceCallback__FPCv);
#ifdef SKIP_ASM
int SFIOFreeSpaceCallback(const void* source)
{
    SFIODeviceInfoT DeviceInfo;
    int result = SFIOGetDeviceInformation(source, &DeviceInfo);
    gLoginMemCardRequest = 9;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOFreeEntryCallback__FPCv);
#ifdef SKIP_ASM
int SFIOFreeEntryCallback(const void* source)
{
    SFIODeviceInfoT DeviceInfo;
    int result = SFIOGetDeviceInformation(source, &DeviceInfo);
    gLoginMemCardRequest = 0xA;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOMountCallback__FPCv);
#ifdef SKIP_ASM
void SFIOMountCallback(const void* source)
{
    SFIODeviceInfoT DeviceInfo;
    SFIOGetDeviceInformation(source, &DeviceInfo);
    gSharedLoginRetries = 9;
    int device = DeviceInfo.uPort;
    MemCardDevice = device;
    gpLoginMemCard->SelectDevice(device);
    gLoginMemCardRequest = 1;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOUnMountCallback__FPCv);
#ifdef SKIP_ASM
int SFIOUnMountCallback(const void* source)
{
    SFIODeviceInfoT DeviceInfo;
    int result = SFIOGetDeviceInformation(source, &DeviceInfo);
    gLoginMemCardRequest = 3;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOOpenCallback__FPCcT0PCvi);
#ifdef SKIP_ASM
void SFIOOpenCallback(const char* first, const char* second, const void* source, int size)
{
    SFIODeviceInfoT DeviceInfo;
    char name[0x50];
    SFIOGetDeviceInformation(source, &DeviceInfo);
    sprintf(name, D_004A33E8, first, second);
    gpLoginMemCard->OpenFile(name, size);
    gLoginMemCardRequest = 4;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOCloseCallback__Fv);
#ifdef SKIP_ASM
void SFIOCloseCallback()
{
    gpLoginMemCard->CloseFile();
    gLoginMemCardRequest = 8;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOCreateCallback__FPCciPCv);
#ifdef SKIP_ASM
void SFIOCreateCallback(const char* first, int size, const void* source)
{
    SFIODeviceInfoT DeviceInfo;
    char name[0x50];
    SFIOGetDeviceInformation(source, &DeviceInfo);
    strcpy(name, first);
    gpLoginMemCard->MakeDir(name, size);
    gLoginMemCardRequest = 0xB;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIODeleteCallback__FPCcT0PCv);
#ifdef SKIP_ASM
void SFIODeleteCallback(const char* first, const char* second, const void* source)
{
    SFIODeviceInfoT DeviceInfo;
    char name[0x50];
    SFIOGetDeviceInformation(source, &DeviceInfo);
    sprintf(name, D_004A33E8, first, second);
    gpLoginMemCard->DeleteFile(name);
    gLoginMemCardRequest = 0xC;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIODestroyCallback__FPCcPCv);
#ifdef SKIP_ASM
void SFIODestroyCallback(const char* first, const void* source)
{
    SFIODeviceInfoT DeviceInfo;
    char name[0x50];
    SFIOGetDeviceInformation(source, &DeviceInfo);
    strcpy(name, first);
    gpLoginMemCard->DeleteFile(name);
    gLoginMemCardRequest = 0xD;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOReadCallback__FPvPci);
#ifdef SKIP_ASM
void SFIOReadCallback(void* unused, char* data, int size)
{
    gpLoginMemCard->ReadFile(data, size);
    gLoginMemCardRequest = 6;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOWriteCallback__FPvPci);
#ifdef SKIP_ASM
void SFIOWriteCallback(void* unused, char* data, int size)
{
    gpLoginMemCard->WriteFile(data, size);
    gLoginMemCardRequest = 0xE;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOSeekCallback__FPvii);
#ifdef SKIP_ASM
void SFIOSeekCallback(void* unused, int slot, int mode)
{
    int value = 0;
    if (mode != 0) {
        value = mode == 1;
    }
    gpLoginMemCard->SeekFile(slot, value);
    gLoginMemCardRequest = 5;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOFlushCallback__Fv);
#ifdef SKIP_ASM
void SFIOFlushCallback()
{
    gpLoginMemCard->FlushFile();
    gLoginMemCardRequest = 7;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOSetAttrCallback__Fv);
#ifdef SKIP_ASM
void SFIOSetAttrCallback()
{
    gLoginMemCardRequest = 0xF;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOProcessCallback__FPiT0);
#ifdef SKIP_ASM
// Polls the request in gLoginMemCardRequest: status 1 while the card is busy, 2 when done. Writes the
// request's result to pResult (July 17 assert name) (a size in bytes, a flag or the last libmc result) and returns
// SFIOTranslateError's code when the card reported an error, else 0.
int SFIOProcessCallback(int* status, int* pResult)
{
    *pResult = 0;
    switch (gLoginMemCardRequest) {
    case 3:
    case 15:
    case 16:
        *status = 2;
        return 0;
    case 10:
        *status = 2;
        *pResult = 0x800;
        return 0;
    }
    if (gpLoginMemCard->IsBusy()) {
        *status = 1;
        return 0;
    }
    *status = 2;
    if (gpLoginMemCard->GetResult(gpLoginMemCard->Device)) {
        return SFIOTranslateError(gpLoginMemCard->GetResult(gpLoginMemCard->Device));
    }
    switch (gLoginMemCardRequest) {
    case 1:
        if (gSharedLoginRetries > 0) {
            *status = 1;
            gSharedLoginRetries--;
            gpLoginMemCard->SelectDevice(MemCardDevice);
            return 0;
        }
        gSharedLoginDeviceFailed = 1;
        break;
    case 2:
        if (gpLoginMemCard->NumDirFound <= 0) {
            *pResult = 0;
            break;
        }
        for (int i = 0; i < gpLoginMemCard->NumDirFound; i++) {
            gpLoginMemCard->GetDirEntryName(i, D_00537190);
            if (SFIOValidateFilename(D_00537190)) {
                *pResult = 1;
                return 0;
            }
        }
        *pResult = 0;
        break;
    case 5:
        *pResult = gLastMcSyncResult;
        break;
    case 6:
        *pResult = gLastMcSyncResult;
        break;
    case 14:
        *pResult = gLastMcSyncResult;
        break;
    case 9:
        *pResult = gpLoginMemCard->GetFreeSpace() << 10;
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

INCLUDE_ASM("online/sharedloginman", SFIOGetFileCallback__FPc);
#ifdef SKIP_ASM
void SFIOGetFileCallback(char* dest)
{
    strcpy(dest, D_00537190);
    gLoginMemCardRequest = 0x10;
}
#endif

INCLUDE_ASM("online/sharedloginman", SFIOTranslateError__Fi);
#ifdef SKIP_ASM
// Maps a memory card error code to a result code, depending on the request in gLoginMemCardRequest. 3 when unknown.
int SFIOTranslateError(int error)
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

