#include "common.h"
#include "util/bxps2memcard.h"
#include "realmem.h"
#include <string.h>
#include "util/bxustr.h"

INCLUDE_ASM("util/bxmemcard", __11cPS2MemCard);
#ifdef SKIP_ASM
cPS2MemCard::cPS2MemCard()
{
    Init();
}
#endif

INCLUDE_ASM("util/bxmemcard", _$_11cPS2MemCard);
#ifdef SKIP_ASM
cPS2MemCard::~cPS2MemCard()
{
    CleanUp();
    if (Unknown0030) {
        MEM_free(Unknown0030);
    }
}
#endif

INCLUDE_ASM("util/bxmemcard", Init__11cPS2MemCard);
#ifdef SKIP_ASM
// Resets the card state, names, device slots and file list.
void cPS2MemCard::Init()
{
    Unknown0008 = 0x1C;
    State = 0;
    Device = 0;
    Unknown0010 = 0;
    Unknown0040 = 0;
    Unknown004C = 0;
    gMcInfoType = 0;
    gMcInfoFree = 0;
    gLastMcSyncResult = 0;
    Unknown0018 = -1;
    DeleteSlot = -1;
    Unknown0038 = -1;
    MaxFiles = 6;
    Unknown0050 = 0;
    Unknown0054 = 0;
    TransferSize = 0;
    SaveDataSize = 0;
    TransferData = 0;
    Unknown0030 = 0;
    Unknown0034 = 0;
    ReadFailed = 0;
    WriteFailed = 0;
    gMcInfoFormat = 0;
    Unknown0028 = 0;
    Unknown14E0 = 0;
    Unknown14E8 = 0;
    Unknown14E4 = 0;
    Unknown003C = 0;
    MEM_fill(FileName, 0, 0x40);
    MEM_fill(FilePath, 0, 0x40);
    MEM_fill(Unknown0079, 0, 0x40);
    MEM_fill(DirName, 0, 0x40);
    for (int i = 0; i < 2; i++) {
        Devices[i].Unknown00 = 0;
        Devices[i].Unknown04 = 0;
        Devices[i].Result = 0;
        Devices[i].Formatted = 0;
        Devices[i].Changed = 0;
    }
    MEM_fill(Unknown0480, 0, 0x40);
    MEM_fill(Files, 0, sizeof(Files));
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    MEM_fill(ProductCode, 0, sizeof(ProductCode));
}
#endif

INCLUDE_ASM("util/bxmemcard", GetDir__11cPS2MemCardPCUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetDir(const unsigned short* dir)
{
    char name[0x3F0];
    strcpy(name, dir);
    GetDir(name);
}
#endif

INCLUDE_ASM("util/bxmemcard", GetDir__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::GetDir(const char* dir)
{
    strcpy(DirName, dir);
    SetState(5);
}
#endif
