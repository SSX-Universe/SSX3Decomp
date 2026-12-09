#include "common.h"
#include "util/bxps2memcard.h"
#include "realmem.h"
#include "bx/hashname.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include <string.h>
#include <stdio.h>
#include "util/bxustr.h"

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
        strcpy(text, Files[slot].Title);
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

