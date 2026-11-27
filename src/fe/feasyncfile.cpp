#include "common.h"
#include "filesys.h"
#include "fe/feasyncfile.h"
#include "be/beintmission.h"
#include "be/be.h"
#include "render/graphicsman.h"
#include <string.h>
#include <stdio.h>
INCLUDE_ASM("fe/feasyncfile", __15cFEAsyncManager);
#ifdef SKIP_ASM
// Opens the map graphics big file when it exists.
cFEAsyncManager::cFEAsyncManager()
{
    if (BXFILE_exists("data/ui/mapgfx.big")) {
        FILESYS_addbigsync("data/ui/mapgfx.big", 0, 100, &mMapGfxBigFile);
    }
}
#endif

INCLUDE_ASM("fe/feasyncfile", _$_15cFEAsyncManager);
#ifdef SKIP_ASM
cFEAsyncManager::~cFEAsyncManager()
{
    if (BXFILE_exists("data/ui/mapgfx.big")) {
        FILESYS_delbigsync(mMapGfxBigFile, 100);
    }
}
#endif

INCLUDE_ASM("fe/feasyncfile", Init__15cFEAsyncManager);
#ifdef SKIP_ASM
void cFEAsyncManager::Init()
{
    for (int i = 0; i < 5; i++) {
        strcpy(fileList[i].fileName, "");
        fileList[i].dataPtr = 0;
        fileList[i].asyncFileHandle = -1;
        fileList[i].useAsync = true;
        fileList[i].fileSize = 0;
        fileList[i].texID = -1;
        fileList[i].fileStatus = 0;
        fileList[i].safeToDeleteTick = -1;
    }
}
#endif

INCLUDE_ASM("fe/feasyncfile", func_001A3698);

INCLUDE_ASM("fe/feasyncfile", Load3PeakPic__15cFEAsyncManagerib);
#ifdef SKIP_ASM
// Asks for the picture of the three peaks.
void cFEAsyncManager::Load3PeakPic(int fileNum, bool isAsync)
{
    sprintf(fileList[fileNum].fileName, "%s%s", D_004A19F0, ".ssh");
    fileList[fileNum].useAsync = isAsync;
    SetFileStatus(fileNum, 1);
}
#endif

INCLUDE_ASM("fe/feasyncfile", Load1PeakPic__15cFEAsyncManageriib);
#ifdef SKIP_ASM
// Asks for the picture of one peak.
void cFEAsyncManager::Load1PeakPic(int peak, int fileNum, bool isAsync)
{
    sprintf(fileList[fileNum].fileName, "%s%s", D_00441258[peak], ".ssh");
    fileList[fileNum].useAsync = isAsync;
    SetFileStatus(fileNum, 1);
}
#endif

INCLUDE_ASM("fe/feasyncfile", LoadLocationPic__15cFEAsyncManager13eBELocationIDib);
#ifdef SKIP_ASM
// Asks for the map picture of a location; a negative location does nothing.
void cFEAsyncManager::LoadLocationPic(eBELocationID location, int fileNum, bool isAsync)
{
    if (location >= 0) {
        cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
        sprintf(fileList[fileNum].fileName, "%s%s%s", "|", mission->getPictureFileName(location), ".ssh");
        fileList[fileNum].useAsync = isAsync;
        SetFileStatus(fileNum, 1);
    }
}
#endif

INCLUDE_ASM("fe/feasyncfile", UnloadFEAsyncFile__15cFEAsyncManageri);

INCLUDE_ASM("fe/feasyncfile", GetFileStatus__15cFEAsyncManageri);

INCLUDE_ASM("fe/feasyncfile", SetFileStatus__15cFEAsyncManagerii);
#ifdef SKIP_ASM
void cFEAsyncManager::SetFileStatus(int fileNum, int status)
{
    fileList[fileNum].fileStatus = status;
}
#endif

INCLUDE_ASM("fe/feasyncfile", Update__15cFEAsyncManager);

INCLUDE_ASM("fe/feasyncfile", GetFreeAsyncFile__15cFEAsyncManager);
#ifdef SKIP_ASM
// The first of the 5 async files that is idle, or -1.
int cFEAsyncManager::GetFreeAsyncFile()
{
    for (int i = 0; i < 5; i++) {
        if (GetFileStatus(i) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/feasyncfile", FlushFEAsyncTextures__15cFEAsyncManager);
#ifdef SKIP_ASM
// Frees every loaded picture and its texture.
void cFEAsyncManager::FlushFEAsyncTextures()
{
    for (int i = 0; i < 5; i++) {
        if (fileList[i].dataPtr) {
            cGraphicsMan::TheGraphicsMan->RemoveTexture(fileList[i].texID);
            delete[] static_cast<char*>(fileList[i].dataPtr);
            fileList[i].dataPtr = 0;
            fileList[i].safeToDeleteTick = 0;
            fileList[i].texID = -1;
        }
    }
}
#endif

INCLUDE_ASM("fe/feasyncfile", LoadDataFile__15cFEAsyncManageri);

