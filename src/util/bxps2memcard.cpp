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

int gMcInfoType = 0;
int gMcInfoFree = 0;
int gLastMcSyncResult = 0;
int gMcInfoFormat = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3948[] = "/%s/%s";
char D_004A3950[] = "/%s";
char D_004A3958[] = "%s/%s";
char D_004A3960[] = "PS2D";
char D_004A3968[] = " ";
#endif

#ifdef SKIP_ASM
char* kMemCardIconFiles[4] = {"ssx1.ico", "ssx1.ico", "ssx1.ico", 0};
#else
// The asm build has the file name in this unit's .rodata block (the INCLUDE_RODATA line D_004860A8 below); a
// literal here would put it in .rodata a second time.
extern char D_004860A8[];
char* kMemCardIconFiles[4] = {D_004860A8, D_004860A8, D_004860A8, 0};
#endif
int kMemCardIconBgColour[16] = {0x80, 0, 0, 0, 0, 0x80, 0, 0, 0, 0, 0x80, 0, 0x80, 0x80, 0x80, 0};
float kMemCardIconLightDir[12] = {0.5f, 0.5f, 0.5f, 0.0f, 0.0f, -0.4f, -0.1f, 0.0f, -0.5f, -0.5f, 0.5f, 0.0f};
float kMemCardIconLightColour[12] = {0.48f, 0.48f, 0.03f, 0.0f, 0.5f, 0.33f, 0.2f, 0.0f, 0.14f, 0.14f, 0.38f, 0.0f};
float kMemCardIconAmbient[4] = {0.5f, 0.5f, 0.5f, 0.0f};

INCLUDE_ASM("util/bxps2memcard", __11cPS2MemCard);
#ifdef SKIP_ASM
cPS2MemCard::cPS2MemCard()
{
    Init();
}
#endif

INCLUDE_ASM("util/bxps2memcard", _$_11cPS2MemCard);
#ifdef SKIP_ASM
cPS2MemCard::~cPS2MemCard()
{
    CleanUp();
    if (LoadBuffer) {
        MEM_free(LoadBuffer);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", Init__11cPS2MemCard);
#ifdef SKIP_ASM
// Resets the card state, names, device slots and file list.
void cPS2MemCard::Init()
{
    TitleLineFeed = 0x1C;
    State = 0;
    Device = 0;
    InfoDevice = 0;
    InfoPending = 0;
    Unknown004C = 0;
    gMcInfoType = 0;
    gMcInfoFree = 0;
    gLastMcSyncResult = 0;
    mFileDescriptor = -1;
    DeleteSlot = -1;
    mIconFileHandle = -1;
    MaxFiles = 6;
    mNumDirTable = 0;
    NumDirFound = 0;
    TransferSize = 0;
    SaveDataSize = 0;
    TransferData = 0;
    LoadBuffer = 0;
    LoadSize = 0;
    ReadFailed = 0;
    WriteFailed = 0;
    gMcInfoFormat = 0;
    FileSlot = 0;
    OpenMode = 0;
    SeekOrigin = 0;
    SeekOffset = 0;
    Unknown003C = 0;
    MEM_fill(FileName, 0, sizeof(FileName));
    MEM_fill(FilePath, 0, sizeof(FilePath));
    MEM_fill(IconPath, 0, sizeof(IconPath));
    MEM_fill(DirName, 0, sizeof(DirName));
    for (int i = 0; i < 2; i++) {
        Devices[i].Unknown00 = 0;
        Devices[i].FreeSpace = 0;
        Devices[i].Result = 0;
        Devices[i].Formatted = 0;
        Devices[i].Changed = 0;
    }
    MEM_fill(Unknown0480, 0, 0x40);
    MEM_fill(Files, 0, sizeof(Files));
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    MEM_fill(mSourceIconPath, 0, sizeof(mSourceIconPath));
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDir__11cPS2MemCardPCUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetDir(const unsigned short* dir)
{
    char name[0x3F0];
    strcpy(name, dir);
    GetDir(name);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDir__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::GetDir(const char* dir)
{
    strcpy(DirName, dir);
    SetState(5);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartGetSaveDir__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts listing the save directory (up to 6 entries).
void cPS2MemCard::StartGetSaveDir()
{
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    gLastMcSyncResult = func_0040A688(Device, 0, DirName, 0, 6, DirEntries);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(6);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", RequestDeleteSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::RequestDeleteSlot(int slot)
{
    DeleteSlot = slot;
    SetState(0x22);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartDeleteLookup__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts looking up the save file of the slot being deleted.
void cPS2MemCard::StartDeleteLookup()
{
    Unknown003C = 0;
    strcpy(FileName, Files[DeleteSlot].Name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    gLastMcSyncResult = func_0040A688(Device, 0, FilePath, 0, 1, Unknown0480);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x23);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", Format__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::Format()
{
    SetState(0x11);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFormat__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts formatting the card.
void cPS2MemCard::StartFormat()
{
    gLastMcSyncResult = func_0040A998(Device, 0);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x12);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", DeleteFileSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::DeleteFileSlot(int slot)
{
    DeleteSlot = slot;
    SetState(0x13);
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

INCLUDE_ASM("util/bxps2memcard", StartDeleteIcon__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartDeleteIcon()
{
    Unknown003C = 0;
    strcpy(FileName, Files[DeleteSlot].Name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    SetState(0x36);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CheckDevice__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::CheckDevice(int device)
{
    Device = device;
    if (!IsBusy()) {
        InfoDevice = device;
        SetState(3);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearCardChanged__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearCardChanged()
{
    Devices[Device].Changed = 0;
    if (Devices[Device].Result == sceMcResChangedCard) {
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
    SetState(0x14);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CreateFileSlot__11cPS2MemCardPCUs);
#ifdef SKIP_ASM
void cPS2MemCard::CreateFileSlot(const unsigned short* name)
{
    strcpy(FileName, name);
    sprintf(FilePath, "/%s", FileName);
    SetState(0x14);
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
    SetState(0x15);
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
    SetState(0x15);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotWrite__11cPS2MemCardiPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotWrite(int slot, char* data, int size)
{
    char name[0x40];
    GetFileSlotName(slot, name);
    StartFileSlotWrite(static_cast<const char*>(name), data, size);
}
#endif

INCLUDE_ASM("util/bxps2memcard", WriteData__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::WriteData(char* data, int size)
{
    TransferData = data;
    TransferSize = size;
    SetState(0x17);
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
    SetState(0x18);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotRead__11cPS2MemCardPCcPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotRead(const char* name, char* data, int size)
{
    strcpy(FileName, name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    TransferData = data;
    TransferSize = size;
    SetState(0x1B);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotRead__11cPS2MemCardiPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotRead(int slot, char* data, int size)
{
    char name[0x40];
    GetFileSlotName(slot, name);
    StartFileSlotRead(name, data, size);
}
#endif

INCLUDE_ASM("util/bxps2memcard", ReadData__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::ReadData(char* data, int size)
{
    TransferData = data;
    TransferSize = size;
    SetState(0x1D);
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
    SetState(0x1E);
}
#endif

INCLUDE_RODATA("util/bxps2memcard", D_00485FF0);

INCLUDE_RODATA("util/bxps2memcard", D_00486030);

INCLUDE_RODATA("util/bxps2memcard", D_00486088);

INCLUDE_RODATA("util/bxps2memcard", D_00486098);

INCLUDE_RODATA("util/bxps2memcard", D_004860A8);

INCLUDE_ASM("util/bxps2memcard", SetState__11cPS2MemCardi);
#ifdef SKIP_ASM
void AsciiToShiftJIS(void*, unsigned short* dest, const char* src); // ASCII to Shift-JIS

// The icon.sys file image (0x3C4 bytes).
struct sceMcIconSys {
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
sceMcIconSys gMemCardIconSys;

// Which of the three icon files a state works on.
static inline int func_unknownIconIndex(int state, int copyState, int deleteState)
{
    return state == copyState ? 1 : (state == deleteState ? 2 : 0);
}

// Enters a state of the card state machine and starts its libmc call (cPS2MemCard_enterState in DevvyDont's
// decomp; name kept func_). A call that fails at once moves to state 1 (or 0x10 while listing the files).
void cPS2MemCard::SetState(int state)
{
    State = state;
    switch (state) {
    case 1: {
        Devices[Device].Result = gLastMcSyncResult;
        if (LoadBuffer != 0) {
            MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        if (mFileDescriptor >= 0) {
            int result = func_00409E70(mFileDescriptor);
            gLastMcSyncResult = result;
            if (result >= 0) {
                SetState(2);
            }
            mFileDescriptor = -1;
        }
        TransferData = 0;
        DeleteSlot = -1;
        TransferSize = 0;
        break;
    }
    case 3:
        StartGetInfo();
        break;
    case 36: {
        WriteFailed = 0;
        int result = func_00409E38(Device, 0, FilePath);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 37: {
        char* path = IconPath;
        sprintf(path, "%s/%s", FilePath, "icon.sys");
        int result = func_00409D10(Device, 0, path, 0x203);
        gLastMcSyncResult = result;
        mFileDescriptor = -1;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 38: {
        char* title = TitleString;
        MEM_fill(&gMemCardIconSys, 0, sizeof(gMemCardIconSys));
        memcpy(&gMemCardIconSys, "PS2D", 5);
        AsciiToShiftJIS(this, gMemCardIconSys.Title, title);
        if (TitleLineFeed > 0) {
            gMemCardIconSys.LineFeed = TitleLineFeed;
        } else {
            gMemCardIconSys.LineFeed = strlen(title) * 2;
        }
        gMemCardIconSys.Transparency = 0x60;
        MEM_copy(gMemCardIconSys.Background, kMemCardIconBgColour, sizeof(gMemCardIconSys.Background));
        MEM_copy(gMemCardIconSys.LightDirection, kMemCardIconLightDir, sizeof(gMemCardIconSys.LightDirection));
        MEM_copy(gMemCardIconSys.LightColor, kMemCardIconLightColour, sizeof(gMemCardIconSys.LightColor));
        MEM_copy(gMemCardIconSys.Ambient, kMemCardIconAmbient, sizeof(gMemCardIconSys.Ambient));
        strcpy(gMemCardIconSys.ListIcon, kMemCardIconFiles[0]);
        strcpy(gMemCardIconSys.CopyIcon, kMemCardIconFiles[1]);
        strcpy(gMemCardIconSys.DeleteIcon, kMemCardIconFiles[2]);
        int result = func_0040A1A8(mFileDescriptor, &gMemCardIconSys, 0x3C4);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 39: {
        int result = func_00409E70(mFileDescriptor);
        gLastMcSyncResult = result;
        if (result < 0) {
            mFileDescriptor = -1;
            SetState(1);
        } else {
            mFileDescriptor = -1;
        }
        break;
    }
    case 40:
    case 44:
    case 48: {
        char path[64];
        if (LoadBuffer != 0) {
            MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        int icon = func_unknownIconIndex(State, 44, 48);
        sprintf(path, "%s/%s", mSourceIconPath, kMemCardIconFiles[icon]);
        mIconFileHandle = (int)ASYNCFILE_load(path, 0x100);
        break;
    }
    case 41:
    case 45:
    case 49: {
        int icon = func_unknownIconIndex(State, 45, 49);
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, kMemCardIconFiles[icon]);
        int result = func_00409D10(Device, 0, path, 0x203);
        gLastMcSyncResult = result;
        if (result < 0) {
            mFileDescriptor = -1;
            SetState(1);
        } else {
            mFileDescriptor = -1;
        }
        break;
    }
    case 42:
    case 46:
    case 50: {
        int result = func_0040A1A8(mFileDescriptor, LoadBuffer, LoadSize);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 43:
    case 47:
    case 51: {
        if (LoadBuffer != 0) {
            MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        int result = func_00409E70(mFileDescriptor);
        gLastMcSyncResult = result;
        if (result < 0) {
            mFileDescriptor = -1;
            SetState(1);
        } else {
            mFileDescriptor = -1;
        }
        break;
    }
    case 22: {
        int result = func_00409D10(Device, 0, FilePath, 0x203);
        gLastMcSyncResult = result;
        if (result < 0) {
            mFileDescriptor = -1;
            SetState(1);
        } else {
            mFileDescriptor = -1;
        }
        break;
    }
    case 23: {
        int result = func_0040A1A8(mFileDescriptor, TransferData, TransferSize);
        gLastMcSyncResult = result;
        TransferData = 0;
        TransferSize = 0;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 24:
        if (mFileDescriptor >= 0) {
            int result = func_00409E70(mFileDescriptor);
            gLastMcSyncResult = result;
            if (result < 0) {
                mFileDescriptor = -1;
                SetState(1);
            } else {
                mFileDescriptor = -1;
            }
        } else {
            SetState(25);
        }
        break;
    case 28: {
        ReadFailed = 0;
        int result = func_00409D10(Device, 0, FilePath, 1);
        gLastMcSyncResult = result;
        mFileDescriptor = -1;
        if (result != 0) {
            SetState(1);
        }
        break;
    }
    case 29: {
        int result = func_0040A090(mFileDescriptor, TransferData, TransferSize);
        gLastMcSyncResult = result;
        if (result != 0) {
            SetState(1);
        }
        break;
    }
    case 30:
        if (mFileDescriptor >= 0) {
            int result = func_00409E70(mFileDescriptor);
            gLastMcSyncResult = result;
            if (result < 0) {
                mFileDescriptor = -1;
                SetState(1);
            } else {
                mFileDescriptor = -1;
            }
        } else {
            SetState(31);
        }
        break;
    case 54: {
        Devices[Device].Result = 0;
        int result = func_0040AA68(Device, 0, FilePath);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 55:
    case 56:
    case 57: {
        int icon = func_unknownIconIndex(State, 56, 57);
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, kMemCardIconFiles[icon]);
        int result = func_0040AA68(Device, 0, path);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 58: {
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, "icon.sys");
        int result = func_0040AA68(Device, 0, path);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 59: {
        int result = func_0040AA68(Device, 0, FileName);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 7:
        for (FileSlot = 0; FileSlot < MaxFiles; FileSlot++) {
            if (HasFileName(FileSlot)) {
                sprintf(IconPath, "/%s/%s", Files[FileSlot].Name, "icon.sys");
                SetState(8);
                break;
            }
        }
        break;
    case 8: {
        int result = func_00409D10(Device, 0, IconPath, 1);
        gLastMcSyncResult = result;
        if (result < 0) {
            mFileDescriptor = -1;
            SetBadFile(FileSlot);
            SetState(16);
        } else {
            mFileDescriptor = -1;
        }
        break;
    }
    case 10: {
        int result = func_0040A090(mFileDescriptor, &gMemCardIconSys, 0x3C4);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetBadFile(FileSlot);
            SetState(15);
        }
        break;
    }
    case 9: {
        int result = func_00409E70(mFileDescriptor);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(16);
        } else {
            mFileDescriptor = -1;
        }
        break;
    }
    case 11: {
        char* path = FilePath;
        Unknown003C = 0;
        char* entry = Unknown0480;
        char* name = Files[FileSlot].Name;
        sprintf(path, "/%s/%s", name, name);
        MEM_fill(entry, 0, 0x40);
        int result = func_0040A688(Device, 0, path, 0, 1, (sceMcTblGetDir*)entry);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(16);
        }
        break;
    }
    case 12:
    case 13:
    case 14: {
        int icon = func_unknownIconIndex(State, 13, 14);
        char* path = IconPath;
        char* entry = Unknown0480;
        sprintf(path, "/%s/%s", Files[FileSlot].Name, kMemCardIconFiles[icon]);
        MEM_fill(entry, 0, 0x40);
        int result = func_0040A688(Device, 0, path, 0, 1, (sceMcTblGetDir*)entry);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(16);
        }
        break;
    }
    case 15: {
        int result = func_00409E70(mFileDescriptor);
        gLastMcSyncResult = result;
        if (result < 0) {
            mFileDescriptor = -1;
            SetState(16);
        } else {
            mFileDescriptor = -1;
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
        if (InfoPending == 0) {
            StartGetInfo();
        }
        break;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartGetInfo__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts asking the card for its type, free space and format state.
int cPS2MemCard::StartGetInfo()
{
    gMcInfoType = 0;
    TransferSize = 0;
    gMcInfoFormat = 0;
    gMcInfoFree = 0;
    InfoPending = func_0040A498(Device, 0, &gMcInfoType, &gMcInfoFree, &gMcInfoFormat) == 0;
    Unknown004C = 5;
    return InfoPending;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsBusy__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsBusy()
{
    if (State != 0 || InfoPending != 0) {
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

INCLUDE_ASM("util/bxps2memcard", GetResult__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::GetResult(int device)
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
    return GetResult(Device) != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearDeviceInfo__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearDeviceInfo()
{
    Devices[Device].Unknown00 = 0;
    Devices[Device].FreeSpace = 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearFiles__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearFiles()
{
    mNumDirTable = 0;
    NumDirFound = 0;
    MEM_fill(Unknown0480, 0, 0x40);
    MEM_fill(Files, 0, sizeof(Files));
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    ClearDirEntry();
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearDirEntry__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearDirEntry()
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

INCLUDE_ASM("util/bxps2memcard", GetFreeSpace__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::GetFreeSpace(int device)
{
    return Devices[device].FreeSpace;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFreeSpace__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetFreeSpace()
{
    return GetFreeSpace(Device);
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

INCLUDE_ASM("util/bxps2memcard", CardChanged__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::CardChanged(int device)
{
    return Devices[device].Changed != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetStatus__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetStatus(int device, unsigned short* text)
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
        int freeSpace = GetFreeSpace(device) >? 0; // g++ max operator; an if or fMax does not match
        sprintf(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFreePS2")), freeSpace);
        break;
    }
    default:
        strcpy(text, " ");
        break;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFileSlotName__11cPS2MemCardiPc);
#ifdef SKIP_ASM
void cPS2MemCard::GetFileSlotName(int slot, char* name)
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

INCLUDE_ASM("util/bxps2memcard", SetBadFile__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SetBadFile(int slot)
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

INCLUDE_RODATA("util/bxps2memcard", D_004861F8);

INCLUDE_ASM("util/bxps2memcard", Update__11cPS2MemCard);
#ifdef SKIP_ASM
// descriptive name: the expected sizes of the save's three files, by state 12, 13 and 14. Retail has it at
// 0x00487450, in a stretch of .rodata the yaml doesn't give to a unit yet.
const int kSaveFileSizes[3] = {0x11DB8, 0, 0};
// Converts a Shift-JIS string to ASCII (in util/bxmemcard; the first argument is unused).
void ShiftJISToAscii(void* self, char* dst, const short* src);

// Runs the card state machine once a frame. A finished sceMcGetInfo stores the card's type, free space, format and
// result in its device record. A state that waits on a libmc call polls sceMcSync, then moves on (or to the error
// state 1 on a failure); the request states start their libmc calls. Also checks the files of a directory scan,
// fetches the icon files, and clears the device and directory data after an error.
void cPS2MemCard::Update()
{
    if (Devices[Device].Formatted == 0) {
        mNumDirTable = 0;
        NumDirFound = 0;
        MEM_fill(Files, 0, sizeof(Files));
    }
    int one = 1;
    Unknown003C = one;
    if (InfoPending != 0) {
        int cmd;
        gLastMcSyncResult = 0;
        cmd = 0;
        if (func_0040A360(1, &cmd, &gLastMcSyncResult) == 0) {
            return;
        }
        if (gLastMcSyncResult == sceMcResChangedCard) {
            Devices[InfoDevice].Changed = one;
        } else if (gLastMcSyncResult == sceMcResNoFormat) {
            Devices[InfoDevice].Changed = one;
        }
        int result = gLastMcSyncResult;
        if (static_cast<unsigned int>(result + 19) < 9 || static_cast<unsigned int>(result + 49) < 10
            || static_cast<unsigned int>(result + 59) < 10 || static_cast<unsigned int>(result + 79) < 10) {
            gLastMcSyncResult = -10;
        }
        if (!IsSystemError(gLastMcSyncResult)) {
            if (gMcInfoType != sceMcTypePS2) {
                gLastMcSyncResult = -10002;
            } else if (gMcInfoFormat == 0) {
                gLastMcSyncResult = sceMcResNoFormat;
            }
        }
        InfoPending = 0;
        Devices[InfoDevice].Result = gLastMcSyncResult;
        Devices[InfoDevice].Unknown00 = gMcInfoType;
        Devices[InfoDevice].FreeSpace = gMcInfoFree;
        Devices[InfoDevice].Formatted = gMcInfoFormat;
    }
    switch (State) {
    case 2: case 6: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 18: case 22: case 23: case 24: case 28: case 29: case 30: case 35: case 36: case 37:
    case 38: case 39: case 41: case 42: case 43: case 45: case 46: case 47: case 49: case 50:
    case 51: case 54: case 55: case 56: case 57: case 58: case 59: case 61: case 64: case 66:
    case 68: case 70: case 72: case 74: case 76: case 78: {
        Unknown003C = false;
        gLastMcSyncResult = 0;
        if (func_0040A360(1, 0, &gLastMcSyncResult) == 0) {
            return;
        }
        Unknown003C = true;
        if (gLastMcSyncResult == sceMcResChangedCard) {
            Devices[Device].Changed = 1;
        }
        int result = gLastMcSyncResult;
        if (result < 0) {
            int state = State;
            if (state != 36 && static_cast<unsigned int>(state - 54) >= 6) {
                if (static_cast<unsigned int>(state - 8) < 8 && result != sceMcResChangedCard && !IsSystemError(result)) {
                    SetBrokenFile(FileSlot);
                    SetState(0x10);
                    return;
                }
            } else if (result == sceMcResNoEntry) {
                gLastMcSyncResult = 0;
            }
            if (gLastMcSyncResult < 0) {
                if (State == 35 || State == 7) {
                    ClearDirEntry();
                }
                if (State == 19) {
                    DeleteSlot = -1;
                }
                SetState(1);
                return;
            }
        }
        Devices[Device].Result = 0;
        break;
    }
    }
    if (ReadFailed != 0) {
        ReadFailed = 0;
        SetState(0x1E);
        return;
    }
    if (WriteFailed != 0) {
        WriteFailed = 0;
        SetState(0x18);
        return;
    }
    switch (State) {
    case 0:
    case 1:
    case 78:
        break;
    case 2:
        gLastMcSyncResult = 0;
        if (func_0040A360(1, 0, &gLastMcSyncResult) == 0) {
            return;
        }
        if (gLastMcSyncResult == sceMcResChangedCard) {
            Devices[Device].Changed = 1;
        }
        break;
    case 3:
        SetState(4);
        break;
    case 5:
        if (!DidErrorOccur()) {
            StartGetSaveDir();
            return;
        }
        break;
    case 34:
        if (!DidErrorOccur()) {
            StartDeleteLookup();
            return;
        }
        break;
    case 6: {
        int i;
        mNumDirTable = MaxFiles;
        MEM_fill(Files, 0, sizeof(Files));
        for (i = 0; i < MaxFiles; i++) {
            unsigned char digit = i + '1';
            int j;
            for (j = 0; j < mNumDirTable; j++) {
                int length = strlen(DirEntries[j].EntryName);
                if (length != 0 && static_cast<unsigned char>(DirEntries[j].EntryName[length - 1]) == digit) {
                    strcpy(Files[i].Name, DirEntries[j].EntryName);
                    break;
                }
            }
        }
        gLastMcSyncResult = 0;
        SetState(7);
        return;
    }
    case 8:
        mFileDescriptor = gLastMcSyncResult;
        SetState(10);
        return;
    case 10:
        ShiftJISToAscii(this, Files[FileSlot].Title, reinterpret_cast<short*>(gMemCardIconSys.Title));
        SetState(9);
        return;
    case 9:
        SetState(11);
        return;
    case 11:
        if (FileSize != SaveDataSize) {
            SetBrokenFile(FileSlot);
            SetState(0x10);
        }
        memcpy(&Files[FileSlot].Resv2, &Unknown0480[8], 8);
        SetState(12);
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
        if (FileSize != kSaveFileSizes[file]) {
            SetBadFile(FileSlot);
            SetState(0x10);
            return;
        }
    }
        // fall through: the next file
    case 15:
    case 16:
        while (++FileSlot < MaxFiles) {
            if (HasFileName(FileSlot)) {
                sprintf(IconPath, "/%s/%s", Files[FileSlot].Name, "icon.sys");
                SetState(8);
                return;
            }
        }
    case 7:
        DisableFullSlots();
        break;
    case 35:
        if (gLastMcSyncResult != 1) {
            ClearDirEntry();
        }
        gLastMcSyncResult = 0;
        break;
    case 17:
        if (Devices[Device].Formatted != 0) {
            break;
        }
        StartFormat();
        return;
    case 19:
        if (DidErrorOccur()) {
            break;
        }
        StartDeleteIcon();
        return;
    case 40:
    case 44:
    case 48:
        if (ASYNCFILE_getstatus(mIconFileHandle) != 1) {
            return;
        }
        LoadBuffer = 0;
        LoadSize = 0;
        ASYNCFILE_release(mIconFileHandle, &LoadBuffer, &LoadSize);
        SetState(State + 1);
        return;
    case 22:
    case 28:
    case 37:
    case 41:
    case 45:
    case 49:
        mFileDescriptor = gLastMcSyncResult;
        SetState(State + 1);
        return;
    case 20:
        if (DidErrorOccur()) {
            break;
        }
        SetState(36);
        return;
    case 27:
        if (DidErrorOccur()) {
            break;
        }
        SetState(0x1C);
        return;
    case 55:
    case 56:
        SetState(58);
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
        SetState(State + 1);
        return;
    case 21:
        if (DidErrorOccur()) {
            break;
        }
        SetState(22);
        return;
    case 23:
        SetState(52);
        return;
    case 29:
        if (gLastMcSyncResult != TransferSize) {
            gLastMcSyncResult = -10001;
            SetState(1);
            return;
        }
        SetState(53);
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
        StartGetDir();
        return;
    case 61:
        NumDirFound = gLastMcSyncResult;
        break;
    case 63:
        if (DidErrorOccur()) {
            break;
        }
        StartOpen();
        return;
    case 73:
        if (DidErrorOccur() || mFileDescriptor < 0) {
            break;
        }
        StartClose();
        return;
    case 65:
        if (DidErrorOccur() || mFileDescriptor < 0) {
            break;
        }
        StartSeek();
        return;
    case 71:
        if (DidErrorOccur() || mFileDescriptor < 0) {
            break;
        }
        StartFlush();
        return;
    case 67:
        if (DidErrorOccur() || mFileDescriptor < 0) {
            break;
        }
        StartRead();
        return;
    case 69:
        if (DidErrorOccur() || mFileDescriptor < 0) {
            break;
        }
        StartWrite();
        return;
    case 75:
        if (DidErrorOccur()) {
            break;
        }
        StartMakeDir();
        return;
    case 77:
        if (DidErrorOccur()) {
            break;
        }
        StartDelete();
        return;
    case 64: {
        int result = gLastMcSyncResult;
        State = 0;
        mFileDescriptor = result;
        break;
    }
    case 74:
        State = 0;
        mFileDescriptor = -1;
        break;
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
    if (GetResult(Device) == -10 || GetResult(Device) == sceMcResChangedCard) {
        ClearDeviceInfo();
    }
    if (GetResult(Device) == -10 || GetResult(Device) == sceMcResNoFormat) {
        ClearFiles();
    }
    if (State != 0) {
        SetState(0);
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

INCLUDE_ASM("util/bxps2memcard", DisableFullSlots__11cPS2MemCard);
#ifdef SKIP_ASM
// Disables the empty slots that the free space can't hold.
void cPS2MemCard::DisableFullSlots()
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
    if (InfoPending) {
        gLastMcSyncResult = 0;
        func_0040A360(0, 0, &gLastMcSyncResult);
        if (gLastMcSyncResult == sceMcResChangedCard) {
            Devices[Device].Changed = 1;
        }
    }
    InfoPending = 0;
    Device = 0;
    Devices[0].Unknown00 = 0;
    Devices[0].FreeSpace = 0;
    Devices[0].Result = 0;
    Devices[0].Formatted = 0;
    Unknown003C = 0;
    ClearFiles();
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsSystemError__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsSystemError(int result)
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
        strcpy(mSourceIconPath, name);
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

INCLUDE_ASM("util/bxps2memcard", SelectDevice__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SelectDevice(int device)
{
    Device = device;
    InfoDevice = device;
    SetState(3);
}
#endif

INCLUDE_ASM("util/bxps2memcard", RequestGetDir__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::RequestGetDir(const char* dir)
{
    NumDirFound = 0;
    strcpy(DirName, dir);
    SetState(0x3C);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartGetDir__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts listing the save directory (up to 64 entries).
void cPS2MemCard::StartGetDir()
{
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    gLastMcSyncResult = func_0040A688(Device, 0, DirName, 0, 0x40, DirEntries);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x3D);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDirEntryName__11cPS2MemCardiPc);
#ifdef SKIP_ASM
void cPS2MemCard::GetDirEntryName(int index, char* name)
{
    strcpy(name, DirEntries[index].EntryName);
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

INCLUDE_ASM("util/bxps2memcard", OpenFile__11cPS2MemCardPCci);
#ifdef SKIP_ASM
void cPS2MemCard::OpenFile(const char* path, int mode)
{
    OpenMode = mode;
    strcpy(FilePath, path);
    SetState(0x3F);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartOpen__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts opening the file.
void cPS2MemCard::StartOpen()
{
    mFileDescriptor = -1;
    gLastMcSyncResult = func_00409D10(Device, 0, FilePath, OpenMode);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x40);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", CloseFile__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::CloseFile()
{
    SetState(0x49);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartClose__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts closing the file.
void cPS2MemCard::StartClose()
{
    gLastMcSyncResult = func_00409E70(mFileDescriptor);
    SetState(0x4A);
}
#endif

INCLUDE_ASM("util/bxps2memcard", SeekFile__11cPS2MemCardii);
#ifdef SKIP_ASM
void cPS2MemCard::SeekFile(int unknown1, int unknown2)
{
    SeekOffset = unknown1;
    SeekOrigin = unknown2;
    SetState(0x41);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartSeek__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts seeking in the file.
void cPS2MemCard::StartSeek()
{
    gLastMcSyncResult = func_00409F28(mFileDescriptor, SeekOffset, SeekOrigin);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x42);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", FlushFile__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::FlushFile()
{
    SetState(0x47);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFlush__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts flushing the file.
void cPS2MemCard::StartFlush()
{
    gLastMcSyncResult = func_0040AB80(mFileDescriptor);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x48);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", ReadFile__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::ReadFile(char* data, int size)
{
    TransferData = data;
    SaveDataSize = size;
    SetState(0x43);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartRead__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts reading the file.
void cPS2MemCard::StartRead()
{
    gLastMcSyncResult = func_0040A090(mFileDescriptor, TransferData, SaveDataSize);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x44);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", WriteFile__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::WriteFile(char* data, int size)
{
    TransferData = data;
    SaveDataSize = size;
    SetState(0x45);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartWrite__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts writing the file.
void cPS2MemCard::StartWrite()
{
    gLastMcSyncResult = func_0040A1A8(mFileDescriptor, TransferData, SaveDataSize);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x46);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", MakeDir__11cPS2MemCardPCci);
#ifdef SKIP_ASM
void cPS2MemCard::MakeDir(const char* path, int size)
{
    TransferSize = size;
    strcpy(FilePath, path);
    SetState(0x4B);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartMakeDir__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts making the directory.
void cPS2MemCard::StartMakeDir()
{
    gLastMcSyncResult = func_00409E38(Device, 0, FilePath);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x4C);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", DeleteFile__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::DeleteFile(const char* path)
{
    strcpy(FilePath, path);
    SetState(0x4D);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartDelete__11cPS2MemCard);
#ifdef SKIP_ASM
// Starts deleting the file.
void cPS2MemCard::StartDelete()
{
    gLastMcSyncResult = func_0040AA68(Device, 0, FilePath);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x4E);
    }
}
#endif

INCLUDE_RODATA("util/bxps2memcard", D_00486490);

INCLUDE_RODATA("util/bxps2memcard", D_004864A0);

INCLUDE_RODATA("util/bxps2memcard", D_004864B8);

INCLUDE_RODATA("util/bxps2memcard", D_004864D0);

INCLUDE_RODATA("util/bxps2memcard", D_004864E8);

