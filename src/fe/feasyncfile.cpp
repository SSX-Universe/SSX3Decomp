#include "common.h"
#include "fe/feasyncfile.h"
INCLUDE_ASM("fe/feasyncfile", __15cFEAsyncManager);

INCLUDE_ASM("fe/feasyncfile", _$_15cFEAsyncManager);

INCLUDE_ASM("fe/feasyncfile", Init__15cFEAsyncManager);

INCLUDE_ASM("fe/feasyncfile", func_001A3698);

INCLUDE_ASM("fe/feasyncfile", cFEAsyncManager_Load3PeakPic);

INCLUDE_ASM("fe/feasyncfile", cFEAsyncManager_Load1PeakPic);

INCLUDE_ASM("fe/feasyncfile", LoadLocationPic__15cFEAsyncManager13eBELocationIDib);

INCLUDE_ASM("fe/feasyncfile", cFEAsyncManager_UnloadFEAsyncFile);

INCLUDE_ASM("fe/feasyncfile", cFEAsyncManager_GetFileStatus);

INCLUDE_ASM("fe/feasyncfile", SetFileStatus__15cFEAsyncManagerii);
#ifdef SKIP_ASM
void cFEAsyncManager::SetFileStatus(int fileNum, int status)
{
    // Direct memory access to match PS2 assembly exactly
    int* target = (int*)((char*)this + (fileNum * 0x11C) + 0x114);
    *target = status;
}
#endif

INCLUDE_ASM("fe/feasyncfile", Update__15cFEAsyncManager);

INCLUDE_ASM("fe/feasyncfile", GetFreeAsyncFile__15cFEAsyncManager);

INCLUDE_ASM("fe/feasyncfile", func_001A3C50);

INCLUDE_ASM("fe/feasyncfile", cFEAsyncManager_LoadDataFile);

