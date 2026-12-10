#include "common.h"
#include "util/bxps2memcard.h"
#include "realmem.h"
#include "bx/hashname.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include <string.h>
#include <stdio.h>
#include "util/bxustr.h"
#include "asyncfile.h"
#include "libmc.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3948[] = "/%s/%s";
char D_004A3950[] = "/%s";
char D_004A3958[] = "%s/%s";
char D_004A3960[] = "PS2D";
char D_004A3968[] = " ";
#endif

extern char D_004860A8[];
char* D_004459F0[4] = {D_004860A8, D_004860A8, D_004860A8, 0};
int D_00445A00[16] = {0x80, 0, 0, 0, 0, 0x80, 0, 0, 0, 0, 0x80, 0, 0x80, 0x80, 0x80, 0};
float D_00445A40[12] = {0.5f, 0.5f, 0.5f, 0.0f, 0.0f, -0.4f, -0.1f, 0.0f, -0.5f, -0.5f, 0.5f, 0.0f};
float D_00445A70[12] = {0.48f, 0.48f, 0.03f, 0.0f, 0.5f, 0.33f, 0.2f, 0.0f, 0.14f, 0.14f, 0.38f, 0.0f};
float D_00445AA0[4] = {0.5f, 0.5f, 0.5f, 0.0f};

INCLUDE_ASM("util/bxps2memcard", func_002C4210__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts listing the save directory (up to 6 entries).
void cPS2MemCard::func_002C4210()
{
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    D_004A3940 = func_0040A688(Device, 0, DirName, 0, 6, DirEntries);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(6);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C4290__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C4290(int slot)
{
    DeleteSlot = slot;
    func_002C48C0(0x22);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C42B0__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts looking up the save file of the slot being deleted.
void cPS2MemCard::func_002C42B0()
{
    Unknown003C = 0;
    strcpy(FileName, Files[DeleteSlot].Name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    D_004A3940 = func_0040A688(Device, 0, FilePath, 0, 1, Unknown0480);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(0x23);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", Format__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::Format()
{
    func_002C48C0(0x11);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C4388__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts formatting the card.
void cPS2MemCard::func_002C4388()
{
    D_004A3940 = func_0040A998(Device, 0);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(0x12);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", DeleteFileSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::DeleteFileSlot(int slot)
{
    DeleteSlot = slot;
    func_002C48C0(0x13);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDataSize__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetDataSize()
{
    return FileSize;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetDataSize__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SetDataSize(int size)
{
    SaveDataSize = size;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C4410__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C4410()
{
    Unknown003C = 0;
    strcpy(FileName, Files[DeleteSlot].Name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    func_002C48C0(0x36);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CheckDevice__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::CheckDevice(int device)
{
    Device = device;
    if (!IsBusy()) {
        Unknown0010 = device;
        func_002C48C0(3);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearCardChanged__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearCardChanged()
{
    Devices[Device].Changed = 0;
    if (Devices[Device].Result == -1) {
        Devices[Device].Result = 0;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", CreateFileSlot__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::CreateFileSlot(const char* name)
{
    strcpy(FileName, name);
    sprintf(FilePath, "/%s", FileName);
    func_002C48C0(0x14);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CreateFileSlot__11cPS2MemCardPCUs);
#ifdef SKIP_ASM
void cPS2MemCard::CreateFileSlot(const unsigned short* name)
{
    strcpy(FileName, name);
    sprintf(FilePath, "/%s", FileName);
    func_002C48C0(0x14);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotWrite__11cPS2MemCardPCUsPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotWrite(const unsigned short* name, char* data, int size)
{
    strcpy(FileName, name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    TransferData = data;
    TransferSize = size;
    func_002C48C0(0x15);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotWrite__11cPS2MemCardPCcPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotWrite(const char* name, char* data, int size)
{
    strcpy(FileName, name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    TransferData = data;
    TransferSize = size;
    func_002C48C0(0x15);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotWrite__11cPS2MemCardiPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotWrite(int slot, char* data, int size)
{
    char name[0x40];
    func_002C54D0(slot, name);
    StartFileSlotWrite(static_cast<const char*>(name), data, size);
}
#endif

INCLUDE_ASM("util/bxps2memcard", WriteData__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::WriteData(char* data, int size)
{
    TransferData = data;
    TransferSize = size;
    func_002C48C0(0x17);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsWriteWaiting__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::IsWriteWaiting()
{
    return State == 0x34;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetWriteFailed__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetWriteFailed()
{
    WriteFailed = 1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetWriteClose__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetWriteClose()
{
    func_002C48C0(0x18);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C4788__11cPS2MemCardPCcPci);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C4788(const char* name, char* data, int size)
{
    strcpy(FileName, name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    TransferData = data;
    TransferSize = size;
    func_002C48C0(0x1B);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotRead__11cPS2MemCardiPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotRead(int slot, char* data, int size)
{
    char name[0x40];
    func_002C54D0(slot, name);
    func_002C4788(name, data, size);
}
#endif

INCLUDE_ASM("util/bxps2memcard", ReadData__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::ReadData(char* data, int size)
{
    TransferData = data;
    TransferSize = size;
    func_002C48C0(0x1D);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsReadWaiting__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::IsReadWaiting()
{
    return State == 0x35;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetReadFailed__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetReadFailed()
{
    ReadFailed = 1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetReadClose__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetReadClose()
{
    func_002C48C0(0x1E);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C48C0__11cPS2MemCardi);
#ifdef SKIP_ASM
void func_002C2210(void*, unsigned short* dest, const char* src); // ASCII to Shift-JIS

// The icon.sys file image (0x3C4 bytes).
struct tUnknownIconSys {
    char Magic[4];
    unsigned short Unknown004;
    unsigned short LineFeed;
    unsigned int Unknown008;
    unsigned int Transparency;
    int Background[4][4];
    float LightDirection[3][4];
    float LightColor[3][4];
    float Ambient[4];
    unsigned short Title[34];
    char ListIcon[64];
    char CopyIcon[64];
    char DeleteIcon[64];
    char Unknown1C4[512];
};
extern tUnknownIconSys D_005376F8;

// Which of the three icon files a state works on.
static inline int func_unknownIconIndex(int state, int copyState, int deleteState)
{
    return state == copyState ? 1 : (state == deleteState ? 2 : 0);
}

// Enters a state of the card state machine and starts its libmc call (cPS2MemCard_enterState in DevvyDont's
// decomp; name kept func_). A call that fails at once moves to state 1 (or 0x10 while listing the files).
void cPS2MemCard::func_002C48C0(int state)
{
    State = state;
    switch (state) {
    case 1: {
        Devices[Device].Result = D_004A3940;
        if (Unknown0030 != 0) {
            MEM_free(Unknown0030);
            Unknown0030 = 0;
        }
        if (Unknown0018 >= 0) {
            int result = func_00409E70(Unknown0018);
            D_004A3940 = result;
            if (result >= 0) {
                func_002C48C0(2);
            }
            Unknown0018 = -1;
        }
        TransferData = 0;
        DeleteSlot = -1;
        TransferSize = 0;
        break;
    }
    case 3:
        func_002C50E0();
        break;
    case 36: {
        WriteFailed = 0;
        int result = func_00409E38(Device, 0, FilePath);
        D_004A3940 = result;
        if (result < 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 37: {
        char* path = Unknown0079;
        sprintf(path, "%s/%s", FilePath, "icon.sys");
        int result = func_00409D10(Device, 0, path, 0x203);
        D_004A3940 = result;
        Unknown0018 = -1;
        if (result < 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 38: {
        char* title = TitleString;
        MEM_fill(&D_005376F8, 0, 0x3C4);
        memcpy(&D_005376F8, "PS2D", 5);
        func_002C2210(this, D_005376F8.Title, title);
        if (Unknown0008 > 0) {
            D_005376F8.LineFeed = Unknown0008;
        } else {
            D_005376F8.LineFeed = strlen(title) * 2;
        }
        D_005376F8.Transparency = 0x60;
        MEM_copy(D_005376F8.Background, D_00445A00, 0x40);
        MEM_copy(D_005376F8.LightDirection, D_00445A40, 0x30);
        MEM_copy(D_005376F8.LightColor, D_00445A70, 0x30);
        MEM_copy(D_005376F8.Ambient, D_00445AA0, 0x10);
        strcpy(D_005376F8.ListIcon, D_004459F0[0]);
        strcpy(D_005376F8.CopyIcon, D_004459F0[1]);
        strcpy(D_005376F8.DeleteIcon, D_004459F0[2]);
        int result = func_0040A1A8(Unknown0018, &D_005376F8, 0x3C4);
        D_004A3940 = result;
        if (result < 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 39: {
        int result = func_00409E70(Unknown0018);
        D_004A3940 = result;
        if (result < 0) {
            Unknown0018 = -1;
            func_002C48C0(1);
        } else {
            Unknown0018 = -1;
        }
        break;
    }
    case 40:
    case 44:
    case 48: {
        char path[64];
        if (Unknown0030 != 0) {
            MEM_free(Unknown0030);
            Unknown0030 = 0;
        }
        int icon = func_unknownIconIndex(State, 44, 48);
        sprintf(path, "%s/%s", ProductCode, D_004459F0[icon]);
        Unknown0038 = (int)ASYNCFILE_load(path, 0x100);
        break;
    }
    case 41:
    case 45:
    case 49: {
        int icon = func_unknownIconIndex(State, 45, 49);
        char* path = Unknown0079;
        sprintf(path, "/%s/%s", FileName, D_004459F0[icon]);
        int result = func_00409D10(Device, 0, path, 0x203);
        D_004A3940 = result;
        if (result < 0) {
            Unknown0018 = -1;
            func_002C48C0(1);
        } else {
            Unknown0018 = -1;
        }
        break;
    }
    case 42:
    case 46:
    case 50: {
        int result = func_0040A1A8(Unknown0018, Unknown0030, Unknown0034);
        D_004A3940 = result;
        if (result < 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 43:
    case 47:
    case 51: {
        if (Unknown0030 != 0) {
            MEM_free(Unknown0030);
            Unknown0030 = 0;
        }
        int result = func_00409E70(Unknown0018);
        D_004A3940 = result;
        if (result < 0) {
            Unknown0018 = -1;
            func_002C48C0(1);
        } else {
            Unknown0018 = -1;
        }
        break;
    }
    case 22: {
        int result = func_00409D10(Device, 0, FilePath, 0x203);
        D_004A3940 = result;
        if (result < 0) {
            Unknown0018 = -1;
            func_002C48C0(1);
        } else {
            Unknown0018 = -1;
        }
        break;
    }
    case 23: {
        int result = func_0040A1A8(Unknown0018, TransferData, TransferSize);
        D_004A3940 = result;
        TransferData = 0;
        TransferSize = 0;
        if (result < 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 24:
        if (Unknown0018 >= 0) {
            int result = func_00409E70(Unknown0018);
            D_004A3940 = result;
            if (result < 0) {
                Unknown0018 = -1;
                func_002C48C0(1);
            } else {
                Unknown0018 = -1;
            }
        } else {
            func_002C48C0(25);
        }
        break;
    case 28: {
        ReadFailed = 0;
        int result = func_00409D10(Device, 0, FilePath, 1);
        D_004A3940 = result;
        Unknown0018 = -1;
        if (result != 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 29: {
        int result = func_0040A090(Unknown0018, TransferData, TransferSize);
        D_004A3940 = result;
        if (result != 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 30:
        if (Unknown0018 >= 0) {
            int result = func_00409E70(Unknown0018);
            D_004A3940 = result;
            if (result < 0) {
                Unknown0018 = -1;
                func_002C48C0(1);
            } else {
                Unknown0018 = -1;
            }
        } else {
            func_002C48C0(31);
        }
        break;
    case 54: {
        Devices[Device].Result = 0;
        int result = func_0040AA68(Device, 0, FilePath);
        D_004A3940 = result;
        if (result < 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 55:
    case 56:
    case 57: {
        int icon = func_unknownIconIndex(State, 56, 57);
        char* path = Unknown0079;
        sprintf(path, "/%s/%s", FileName, D_004459F0[icon]);
        int result = func_0040AA68(Device, 0, path);
        D_004A3940 = result;
        if (result < 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 58: {
        char* path = Unknown0079;
        sprintf(path, "/%s/%s", FileName, "icon.sys");
        int result = func_0040AA68(Device, 0, path);
        D_004A3940 = result;
        if (result < 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 59: {
        int result = func_0040AA68(Device, 0, FileName);
        D_004A3940 = result;
        if (result < 0) {
            func_002C48C0(1);
        }
        break;
    }
    case 7:
        for (Unknown0028 = 0; Unknown0028 < MaxFiles; Unknown0028++) {
            if (HasFileName(Unknown0028)) {
                sprintf(Unknown0079, "/%s/%s", Files[Unknown0028].Name, "icon.sys");
                func_002C48C0(8);
                break;
            }
        }
        break;
    case 8: {
        int result = func_00409D10(Device, 0, Unknown0079, 1);
        D_004A3940 = result;
        if (result < 0) {
            Unknown0018 = -1;
            func_002C5570(Unknown0028);
            func_002C48C0(16);
        } else {
            Unknown0018 = -1;
        }
        break;
    }
    case 10: {
        int result = func_0040A090(Unknown0018, &D_005376F8, 0x3C4);
        D_004A3940 = result;
        if (result < 0) {
            func_002C5570(Unknown0028);
            func_002C48C0(15);
        }
        break;
    }
    case 9: {
        int result = func_00409E70(Unknown0018);
        D_004A3940 = result;
        if (result < 0) {
            func_002C48C0(16);
        } else {
            Unknown0018 = -1;
        }
        break;
    }
    case 11: {
        char* path = FilePath;
        Unknown003C = 0;
        char* entry = Unknown0480;
        char* name = Files[Unknown0028].Name;
        sprintf(path, "/%s/%s", name, name);
        MEM_fill(entry, 0, 0x40);
        int result = func_0040A688(Device, 0, path, 0, 1, (tUnknownMemCardDirEntry*)entry);
        D_004A3940 = result;
        if (result < 0) {
            func_002C48C0(16);
        }
        break;
    }
    case 12:
    case 13:
    case 14: {
        int icon = func_unknownIconIndex(State, 13, 14);
        char* path = Unknown0079;
        char* entry = Unknown0480;
        sprintf(path, "/%s/%s", Files[Unknown0028].Name, D_004459F0[icon]);
        MEM_fill(entry, 0, 0x40);
        int result = func_0040A688(Device, 0, path, 0, 1, (tUnknownMemCardDirEntry*)entry);
        D_004A3940 = result;
        if (result < 0) {
            func_002C48C0(16);
        }
        break;
    }
    case 15: {
        int result = func_00409E70(Unknown0018);
        D_004A3940 = result;
        if (result < 0) {
            Unknown0018 = -1;
            func_002C48C0(16);
        } else {
            Unknown0018 = -1;
        }
        break;
    }
    case 2:
    case 4:
    case 6:
    case 16:
    case 18:
    case 21:
    case 25:
    case 27:
    case 31:
    case 35:
    case 52:
    case 53:
    case 61:
    case 64:
    case 66:
    case 68:
    case 70:
    case 72:
    case 74:
    case 76:
    case 78:
        break;
    default:
        if (Unknown0040 == 0) {
            func_002C50E0();
        }
        break;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C50E0__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts asking the card for its type, free space and format state.
int cPS2MemCard::func_002C50E0()
{
    D_004A3938 = 0;
    TransferSize = 0;
    D_004A3944 = 0;
    D_004A393C = 0;
    Unknown0040 = func_0040A498(Device, 0, &D_004A3938, &D_004A393C, &D_004A3944) == 0;
    Unknown004C = 5;
    return Unknown0040;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsBusy__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsBusy()
{
    if (State != 0 || Unknown0040 != 0) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", DidFormatFail__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::DidFormatFail()
{
    switch (Devices[Device].Result) {
    case -10002:
    case -10001:
    case -10:
    case -9:
    case -8:
    case -3:
    case -1:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C51D0__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::func_002C51D0(int device)
{
    switch (Devices[device].Result) {
    case -7 ... 0:
    case -10002:
    case -10001:
        return Devices[device].Result;
    case -10 ... -8:
    default:
        return -10;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", DidErrorOccur__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::DidErrorOccur()
{
    return func_002C51D0(Device) != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C5250__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C5250()
{
    Devices[Device].Unknown00 = 0;
    Devices[Device].Unknown04 = 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C5278__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C5278()
{
    Unknown0050 = 0;
    Unknown0054 = 0;
    MEM_fill(Unknown0480, 0, 0x40);
    MEM_fill(Files, 0, sizeof(Files));
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    func_002C52D8();
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C52D8__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C52D8()
{
    MEM_fill(Unknown0480, 0, 0x40);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsInvalid__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsInvalid(int device)
{
    return Devices[device].Result == -10002;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C5320__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::func_002C5320(int device)
{
    return Devices[device].Unknown04;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFreeSpace__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetFreeSpace()
{
    return func_002C5320(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsAvailable__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsAvailable(int device)
{
    switch (Devices[device].Result) {
    case -10001:
    case -7:
    case -5 ... 0:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFormatted__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFormatted(int device)
{
    return Devices[device].Formatted != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C53C8__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::func_002C53C8(int device)
{
    return Devices[device].Changed != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C53E0__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C53E0(int device, unsigned short* text)
{
    if (!Devices[device].Formatted) {
        strcpy(text, " ");
        return;
    }
    switch (Devices[device].Result) {
    case -2:
        strcpy(text, " ");
        break;
    case 0: {
        int freeSpace = func_002C5320(device) >? 0; // g++ max operator; an if or fMax does not match
        sprintf(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFreePS2")), freeSpace);
        break;
    }
    default:
        strcpy(text, " ");
        break;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C54D0__11cPS2MemCardiPc);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C54D0(int slot, char* name)
{
    strcpy(name, Files[slot].Name);
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetTitleString__11cPS2MemCardPCUs);
#ifdef SKIP_ASM
void cPS2MemCard::SetTitleString(const unsigned short* title)
{
    strcpy(TitleString, title);
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetTitleString__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SetTitleString(int) {}
#endif

INCLUDE_ASM("util/bxps2memcard", HasFileName__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::HasFileName(int slot)
{
    return strlen(Files[slot].Name) != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetBrokenFile__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SetBrokenFile(int slot)
{
    Files[slot].Broken = 1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C5570__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C5570(int slot)
{
    Files[slot].Unknown04 = 1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFileSlotBroken__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFileSlotBroken(int slot)
{
    if (Files[slot].Unknown04 != 0 || Files[slot].Broken != 0) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFileSlotDisabled__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFileSlotDisabled(int slot)
{
    return Files[slot].Disabled != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", Update__11cPS2MemCard);
#ifdef SKIP_ASM
extern const int D_00487450[]; // the expected sizes of the save's three files, by state 12, 13 and 14
extern short D_005377B8[];     // the title in the icon.sys just read (Shift-JIS)
// Converts a Shift-JIS string to ASCII (in _Unknown/func_002C2268; the first argument is unused).
void func_002C2268(void* self, char* dst, const short* src);

// Runs the card state machine once a frame. A finished sceMcGetInfo stores the card's type, free space, format and
// result in its device record. A state that waits on a libmc call polls sceMcSync, then moves on (or to the error
// state 1 on a failure); the request states start their libmc calls. Also checks the files of a directory scan,
// fetches the icon files, and clears the device and directory data after an error.
void cPS2MemCard::Update()
{
    if (Devices[Device].Formatted == 0) {
        Unknown0050 = 0;
        Unknown0054 = 0;
        MEM_fill(Files, 0, sizeof(Files));
    }
    int one = 1;
    Unknown003C = one;
    if (Unknown0040 != 0) {
        int cmd;
        D_004A3940 = 0;
        cmd = 0;
        if (func_0040A360(1, &cmd, &D_004A3940) == 0) {
            return;
        }
        if (D_004A3940 == -1) {
            goto changed;
        }
        if (D_004A3940 == -2) {
        changed:
            Devices[Unknown0010].Changed = one;
        }
        int result = D_004A3940;
        if (static_cast<unsigned int>(result + 19) < 9 || static_cast<unsigned int>(result + 49) < 10
            || static_cast<unsigned int>(result + 59) < 10 || static_cast<unsigned int>(result + 79) < 10) {
            D_004A3940 = -10;
        }
        if (!func_002C63E8(D_004A3940)) {
            if (D_004A3938 != 2) {
                D_004A3940 = -10002;
            } else if (D_004A3944 == 0) {
                D_004A3940 = -2;
            }
        }
        Unknown0040 = 0;
        Devices[Unknown0010].Result = D_004A3940;
        Devices[Unknown0010].Unknown00 = D_004A3938;
        Devices[Unknown0010].Unknown04 = D_004A393C;
        Devices[Unknown0010].Formatted = D_004A3944;
    }
    switch (State) {
    case 2: case 6: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 18: case 22: case 23: case 24: case 28: case 29: case 30: case 35: case 36: case 37:
    case 38: case 39: case 41: case 42: case 43: case 45: case 46: case 47: case 49: case 50:
    case 51: case 54: case 55: case 56: case 57: case 58: case 59: case 61: case 64: case 66:
    case 68: case 70: case 72: case 74: case 76: case 78: {
        Unknown003C = false;
        D_004A3940 = 0;
        if (func_0040A360(1, 0, &D_004A3940) == 0) {
            return;
        }
        Unknown003C = true;
        if (D_004A3940 == -1) {
            Devices[Device].Changed = 1;
        }
        int result = D_004A3940;
        if (result < 0) {
            int state = State;
            if (state != 36 && static_cast<unsigned int>(state - 54) >= 6) {
                if (static_cast<unsigned int>(state - 8) < 8 && result != -1 && !func_002C63E8(result)) {
                    SetBrokenFile(Unknown0028);
                    func_002C48C0(0x10);
                    return;
                }
            } else if (result == -4) {
                D_004A3940 = 0;
            }
            if (D_004A3940 < 0) {
                if (State == 35 || State == 7) {
                    func_002C52D8();
                }
                if (State == 19) {
                    DeleteSlot = -1;
                }
                func_002C48C0(1);
                return;
            }
        }
        Devices[Device].Result = 0;
        break;
    }
    }
    if (ReadFailed != 0) {
        ReadFailed = 0;
        func_002C48C0(0x1E);
        return;
    }
    if (WriteFailed != 0) {
        WriteFailed = 0;
        func_002C48C0(0x18);
        return;
    }
    switch (State) {
    case 0:
    case 1:
    case 78:
        break;
    case 2:
        D_004A3940 = 0;
        if (func_0040A360(1, 0, &D_004A3940) == 0) {
            return;
        }
        if (D_004A3940 == -1) {
            Devices[Device].Changed = 1;
        }
        break;
    case 3:
        func_002C48C0(4);
        break;
    case 5:
        if (!DidErrorOccur()) {
            func_002C4210();
            return;
        }
        break;
    case 34:
        if (!DidErrorOccur()) {
            func_002C42B0();
            return;
        }
        break;
    case 6: {
        int i;
        Unknown0050 = MaxFiles;
        MEM_fill(Files, 0, sizeof(Files));
        for (i = 0; i < MaxFiles; i++) {
            unsigned char digit = i + '1';
            int j;
            for (j = 0; j < Unknown0050; j++) {
                int length = strlen(DirEntries[j].Name);
                if (length != 0 && static_cast<unsigned char>(DirEntries[j].Name[length - 1]) == digit) {
                    strcpy(Files[i].Name, DirEntries[j].Name);
                    break;
                }
            }
        }
        D_004A3940 = 0;
        func_002C48C0(7);
        return;
    }
    case 8:
        Unknown0018 = D_004A3940;
        func_002C48C0(10);
        return;
    case 10:
        func_002C2268(this, Files[Unknown0028].Title, D_005377B8);
        func_002C48C0(9);
        return;
    case 9:
        func_002C48C0(11);
        return;
    case 11:
        if (FileSize != SaveDataSize) {
            SetBrokenFile(Unknown0028);
            func_002C48C0(0x10);
        }
        memcpy(&Files[Unknown0028].Unknown6E, &Unknown0480[8], 8);
        func_002C48C0(12);
        return;
    case 12:
    case 13:
    case 14: {
        int file;
        if (State != 13) {
            file = State == 14 ? 2 : 0;
        } else {
            file = 1;
        }
        if (FileSize != D_00487450[file]) {
            func_002C5570(Unknown0028);
            func_002C48C0(0x10);
            return;
        }
    }
        goto next;
    case 15:
    case 16:
    next:
        while (++Unknown0028 < MaxFiles) {
            if (HasFileName(Unknown0028)) {
                goto found;
            }
        }
    case 7:
        func_002C6280();
        break;
    case 35:
        if (D_004A3940 != 1) {
            func_002C52D8();
        }
        D_004A3940 = 0;
        break;
    case 17:
        if (Devices[Device].Formatted != 0) {
            break;
        }
        func_002C4388();
        return;
    case 19:
        if (DidErrorOccur()) {
            break;
        }
        func_002C4410();
        return;
    case 40:
    case 44:
    case 48:
        if (ASYNCFILE_getstatus(Unknown0038) != 1) {
            return;
        }
        Unknown0030 = 0;
        Unknown0034 = 0;
        ASYNCFILE_release(Unknown0038, &Unknown0030, &Unknown0034);
        func_002C48C0(State + 1);
        return;
    case 22:
    case 28:
    case 37:
    case 41:
    case 45:
    case 49:
        Unknown0018 = D_004A3940;
        func_002C48C0(State + 1);
        return;
    case 20:
        if (DidErrorOccur()) {
            break;
        }
        func_002C48C0(36);
        return;
    case 27:
        if (DidErrorOccur()) {
            break;
        }
        func_002C48C0(0x1C);
        return;
    case 55:
    case 56:
        func_002C48C0(58);
        return;
    case 36:
    case 38:
    case 39:
    case 42:
    case 46:
    case 50:
    case 54:
    case 57:
    case 58:
        func_002C48C0(State + 1);
        return;
    case 21:
        if (DidErrorOccur()) {
            break;
        }
        func_002C48C0(22);
        return;
    case 23:
        func_002C48C0(52);
        return;
    case 29:
        if (D_004A3940 != TransferSize) {
            D_004A3940 = -10001;
            func_002C48C0(1);
            return;
        }
        func_002C48C0(53);
        return;
    case 25:
        Unknown003C = false;
        Files[DeleteSlot].Unknown04 = 0;
        Files[DeleteSlot].Broken = 0;
        Files[DeleteSlot].Disabled = 0;
        strcpy(Files[DeleteSlot].Name, FileName);
        strcpy(Files[DeleteSlot].Title, TitleString);
        break;
    case 60:
        if (DidErrorOccur()) {
            break;
        }
        func_002C6848();
        return;
    case 61:
        Unknown0054 = D_004A3940;
        break;
    case 63:
        if (DidErrorOccur()) {
            break;
        }
        func_002C69A0();
        return;
    case 73:
        if (DidErrorOccur() || Unknown0018 < 0) {
            break;
        }
        func_002C6A28();
        return;
    case 65:
        if (DidErrorOccur() || Unknown0018 < 0) {
            break;
        }
        func_002C6A88();
        return;
    case 71:
        if (DidErrorOccur() || Unknown0018 < 0) {
            break;
        }
        func_002C6B00();
        return;
    case 67:
        if (DidErrorOccur() || Unknown0018 < 0) {
            break;
        }
        func_002C6B78();
        return;
    case 69:
        if (DidErrorOccur() || Unknown0018 < 0) {
            break;
        }
        func_002C6BF8();
        return;
    case 75:
        if (DidErrorOccur()) {
            break;
        }
        func_002C6C88();
        return;
    case 77:
        if (DidErrorOccur()) {
            break;
        }
        func_002C6D18();
        return;
    case 64: {
        int result = D_004A3940;
        State = 0;
        Unknown0018 = result;
        break;
    }
    case 74:
        State = 0;
        Unknown0018 = -1;
        break;
    found:
        sprintf(Unknown0079, "/%s/%s", Files[Unknown0028].Name, "icon.sys");
        func_002C48C0(8);
        return;
    case 52:
    case 53:
        return;
    case 66:
    case 68:
    case 70:
    case 72:
        State = 0;
        break;
    }
    if (func_002C51D0(Device) == -10 || func_002C51D0(Device) == -1) {
        func_002C5250();
    }
    if (func_002C51D0(Device) == -10 || func_002C51D0(Device) == -2) {
        func_002C5278();
    }
    if (State != 0) {
        func_002C48C0(0);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetTitleString__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
// The title a file slot shows: its name, or why it can't be used.
void cPS2MemCard::GetTitleString(int slot, unsigned short* title)
{
    unsigned short text[0x40];
    if (!IsAvailable()) {
        strcpy(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMEmpty")));
    } else if (!IsFormatted()) {
        strcpy(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMUnavailable")));
    } else if (Files[slot].Broken != 0 || Files[slot].Unknown04 != 0) {
        strcpy(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFileCorruptPS2")));
    } else if (Files[slot].Disabled != 0) {
        strcpy(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMNoFreeSpace")));
    } else if (!HasFileName(slot)) {
        strcpy(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMEmpty")));
    } else {
        strcpy(text, Files[slot].Title + 6);
    }
    text[0x20] = 0;
    strcpy(title, text);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6280__11cPS2MemCard);
#ifdef SKIP_ASM
// Disables the empty slots that the free space can't hold.
void cPS2MemCard::func_002C6280()
{
    int freeSpace = GetFreeSpace();
    int needed = SpaceRequired(SaveDataSize);
    for (int i = 0; i < MaxFiles; i++) {
        Files[i].Disabled = 0;
        if (!HasFileName(i)) {
            if (freeSpace >= needed) {
                freeSpace -= needed;
            } else {
                Files[i].Disabled = 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", CleanUp__11cPS2MemCard);
#ifdef SKIP_ASM
// Waits for a running card operation, then forgets both devices and the file list.
void cPS2MemCard::CleanUp()
{
    if (Unknown0040) {
        D_004A3940 = 0;
        func_0040A360(0, 0, &D_004A3940);
        if (D_004A3940 == -1) {
            Devices[Device].Changed = 1;
        }
    }
    Unknown0040 = 0;
    Device = 0;
    Devices[0].Unknown00 = 0;
    Devices[0].Unknown04 = 0;
    Devices[0].Result = 0;
    Devices[0].Formatted = 0;
    Unknown003C = 0;
    func_002C5278();
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C63E8__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::func_002C63E8(int result)
{
    return result >= -9999 && result <= -10;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDeviceName__11cPS2MemCardiPUsi);
#ifdef SKIP_ASM
// Writes the localised "memory card in slot N" name; only for slots 0 and 1.
void cPS2MemCard::GetDeviceName(int device, unsigned short* name, int size)
{
    unsigned short format[8];
    strcpy(format, "%d");
    unsigned short number[8];
    sprintf(number, format, device + 1);
    if (device < 2) {
        if (device >= 0) {
            sprintf(name, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMMemDevicePS2")), number);
        }
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFileDate__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetFileDate(int slot, unsigned short* date)
{
    strcpy(date, " ");
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFileTime__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetFileTime(int slot, unsigned short* time)
{
    strcpy(time, " ");
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetLastSavedFile__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetLastSavedFile()
{
    int last = -1;
    if (!IsFormatted()) {
        return -1;
    }

    for (int i = 0; i < 6; i++) {
        if (Files[i].Broken != 0) {
            continue;
        }
        if (Files[i].Unknown04 != 0) {
            continue;
        }
        if (!HasFileName(i)) {
            continue;
        }
        if (Files[i].Disabled != 0) {
            continue;
        }
        if (last != -1) {
            // Retail adds the older file's seconds to both totals.
            unsigned char lastMonth = Files[last].Month;
            unsigned int time = Files[i].Hour * 3600 + Files[i].Minute * 60 + Files[last].Second;
            unsigned int lastTime = Files[last].Hour * 3600 + Files[last].Minute * 60 + Files[last].Second;
            unsigned short year = Files[i].Year;
            unsigned char day = Files[i].Day;
            unsigned short lastYear = Files[last].Year;
            unsigned char month = Files[i].Month;
            unsigned char lastDay = Files[last].Day;
            if (year < lastYear) {
                continue;
            }
            if (lastYear < year) {
                last = i;
                continue;
            }
            if (month < lastMonth) {
                continue;
            }
            if (lastMonth < month) {
                last = i;
                continue;
            }
            if (day < lastDay) {
                continue;
            }
            if (lastDay < day) {
                last = i;
                continue;
            }
            if (time < lastTime) {
                continue;
            }
            if (lastTime < time) {
                last = i;
            }
        } else {
            last = i;
        }
    }
    return last;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetFileSlotInfo__11cPS2MemCardPCci);
#ifdef SKIP_ASM
void cPS2MemCard::SetFileSlotInfo(const char* name, int unknown)
{
    if (unknown == 0) {
        strcpy(ProductCode, name);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", FileExistsError__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::FileExistsError()
{
    return Devices[Device].Result == -11;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsEncodingCorrect__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsEncodingCorrect(int device)
{
    return true;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsEncodingCorrect__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsEncodingCorrect()
{
    return true;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsRemovable__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsRemovable(int device)
{
    return true;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsRemovable__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsRemovable()
{
    return IsRemovable(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetBlockSize__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetBlockSize()
{
    return 0x4000;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetTotalSpace__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetTotalSpace()
{
    return -1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SpaceRequired__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::SpaceRequired(int size)
{
    return (size + 0x3FF) / 1024 + 0x4D;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SpaceRequired__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::SpaceRequired()
{
    return SpaceRequired(SaveDataSize);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsDamaged__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsDamaged(int device)
{
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsDamaged__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsDamaged()
{
    return IsDamaged(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFreeDirEntries__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetFreeDirEntries()
{
    return -1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C67E8__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C67E8(int device)
{
    Device = device;
    Unknown0010 = device;
    func_002C48C0(3);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6810__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C6810(const char* dir)
{
    Unknown0054 = 0;
    strcpy(DirName, dir);
    func_002C48C0(0x3C);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6848__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts listing the save directory (up to 64 entries).
void cPS2MemCard::func_002C6848()
{
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    D_004A3940 = func_0040A688(Device, 0, DirName, 0, 0x40, DirEntries);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(0x3D);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C68C8__11cPS2MemCardiPc);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C68C8(int index, char* name)
{
    strcpy(name, DirEntries[index].Name);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetNumFiles__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetNumFiles()
{
    int count = 0;
    for (int i = 0; i < MaxFiles; i++) {
        if (strlen(Files[i].Name) != 0) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6968__11cPS2MemCardPCci);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C6968(const char* path, int mode)
{
    Unknown14E0 = mode;
    strcpy(FilePath, path);
    func_002C48C0(0x3F);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C69A0__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts opening the file.
void cPS2MemCard::func_002C69A0()
{
    Unknown0018 = -1;
    D_004A3940 = func_00409D10(Device, 0, FilePath, Unknown14E0);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(0x40);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6A08__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C6A08()
{
    func_002C48C0(0x49);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6A28__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts closing the file.
void cPS2MemCard::func_002C6A28()
{
    D_004A3940 = func_00409E70(Unknown0018);
    func_002C48C0(0x4A);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6A60__11cPS2MemCardii);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C6A60(int unknown1, int unknown2)
{
    Unknown14E4 = unknown1;
    Unknown14E8 = unknown2;
    func_002C48C0(0x41);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6A88__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts seeking in the file.
void cPS2MemCard::func_002C6A88()
{
    D_004A3940 = func_00409F28(Unknown0018, Unknown14E4, Unknown14E8);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(0x42);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6AE0__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C6AE0()
{
    func_002C48C0(0x47);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6B00__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts flushing the file.
void cPS2MemCard::func_002C6B00()
{
    D_004A3940 = func_0040AB80(Unknown0018);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(0x48);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6B50__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C6B50(char* data, int size)
{
    TransferData = data;
    SaveDataSize = size;
    func_002C48C0(0x43);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6B78__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts reading the file.
void cPS2MemCard::func_002C6B78()
{
    D_004A3940 = func_0040A090(Unknown0018, TransferData, SaveDataSize);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(0x44);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6BD0__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C6BD0(char* data, int size)
{
    TransferData = data;
    SaveDataSize = size;
    func_002C48C0(0x45);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6BF8__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts writing the file.
void cPS2MemCard::func_002C6BF8()
{
    D_004A3940 = func_0040A1A8(Unknown0018, TransferData, SaveDataSize);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(0x46);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6C50__11cPS2MemCardPCci);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C6C50(const char* path, int size)
{
    TransferSize = size;
    strcpy(FilePath, path);
    func_002C48C0(0x4B);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6C88__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts making the directory.
void cPS2MemCard::func_002C6C88()
{
    D_004A3940 = func_00409E38(Device, 0, FilePath);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(0x4C);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6CE0__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::func_002C6CE0(const char* path)
{
    strcpy(FilePath, path);
    func_002C48C0(0x4D);
}
#endif

INCLUDE_ASM("util/bxps2memcard", func_002C6D18__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts deleting the file.
void cPS2MemCard::func_002C6D18()
{
    D_004A3940 = func_0040AA68(Device, 0, FilePath);
    if (D_004A3940 < 0) {
        func_002C48C0(1);
    } else {
        func_002C48C0(0x4E);
    }
}
#endif

