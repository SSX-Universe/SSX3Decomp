#include "common.h"
#include "filesys.h"
#include "asyncfile.h"
#include "shape.h"
#include "bx/memman.h"
#include "fe/feasyncfile.h"
#include "be/beintmission.h"
#include "be/be.h"
#include "render/graphicsman.h"
#include <string.h>
#include <stdio.h>
// This unit's .data: the peak map pictures, by peak, and the whole mountain's.
#ifdef SKIP_ASM
const char* gMap_1PeakFilenames[] = { "|map_peakA", "|map_peakB", "|map_peakC" };

const char* gMap_3PeakFilename = "|map_mtn";
#else
// The asm build has the strings in the INCLUDE_RODATA lines below.
extern char D_004613D8[]; // "|map_peakA"
extern char D_004613E8[]; // "|map_peakB"
extern char D_004613F8[]; // "|map_peakC", then "|map_mtn"
const char* gMap_1PeakFilenames[] = { D_004613D8, D_004613E8, D_004613F8 };

const char* gMap_3PeakFilename = D_004613F8 + 0x10;
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A19F8[] = "%s%s";
char D_004A1A00[] = ".ssh";
char D_004A1A08[] = "%s%s%s";
char D_004A1A10[] = "|";
char D_004A1A18[] = "map";
#endif

INCLUDE_RODATA("fe/feasyncfile", D_004613D8);

INCLUDE_RODATA("fe/feasyncfile", D_004613E8);

INCLUDE_RODATA("fe/feasyncfile", D_004613F8);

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

INCLUDE_ASM("fe/feasyncfile", UnloadAll__15cFEAsyncManager);
#ifdef SKIP_ASM
void cFEAsyncManager::UnloadAll()
{
    for (int i = 0; i < 5; i++) {
        UnloadFEAsyncFile(i);
    }
}
#endif

INCLUDE_ASM("fe/feasyncfile", Load3PeakPic__15cFEAsyncManagerib);
#ifdef SKIP_ASM
// Asks for the picture of the three peaks.
void cFEAsyncManager::Load3PeakPic(int pos, bool useAsync)
{
    sprintf(fileList[pos].fileName, "%s%s", gMap_3PeakFilename, ".ssh");
    fileList[pos].useAsync = useAsync;
    SetFileStatus(pos, 1);
}
#endif

INCLUDE_ASM("fe/feasyncfile", Load1PeakPic__15cFEAsyncManageriib);
#ifdef SKIP_ASM
// Asks for the picture of one peak.
void cFEAsyncManager::Load1PeakPic(int peak, int pos, bool useAsync)
{
    sprintf(fileList[pos].fileName, "%s%s", gMap_1PeakFilenames[peak], ".ssh");
    fileList[pos].useAsync = useAsync;
    SetFileStatus(pos, 1);
}
#endif

INCLUDE_ASM("fe/feasyncfile", LoadLocationPic__15cFEAsyncManager13eBELocationIDib);
#ifdef SKIP_ASM
// Asks for the map picture of a location; a negative location does nothing.
void cFEAsyncManager::LoadLocationPic(eBELocationID locID, int pos, bool useAsync)
{
    if (locID >= 0) {
        cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
        sprintf(fileList[pos].fileName, "%s%s%s", "|", mission->getPictureFileName(locID), ".ssh");
        fileList[pos].useAsync = useAsync;
        SetFileStatus(pos, 1);
    }
}
#endif

INCLUDE_ASM("fe/feasyncfile", UnloadFEAsyncFile__15cFEAsyncManageri);
#ifdef SKIP_ASM
// Drops a picture that is wanted, loading (releasing the read and its buffer) or loaded. A loaded one gets
// the tick 14 frames from now in safeToDeleteTick.
void cFEAsyncManager::UnloadFEAsyncFile(int fileNum)
{
    if (GetFileStatus(fileNum) == 1) {
        SetFileStatus(fileNum, 0);
    } else if (GetFileStatus(fileNum) == 2) {
        ASYNCFILE_release(fileList[fileNum].asyncFileHandle, 0, 0);
        delete[] static_cast<char*>(fileList[fileNum].dataPtr);
        fileList[fileNum].dataPtr = 0;
        SetFileStatus(fileNum, 0);
    } else if (GetFileStatus(fileNum) == 3) {
        fileList[fileNum].safeToDeleteTick = cGraphicsMan::TheGraphicsMan->getCurrentFrameCount() + 14;
        SetFileStatus(fileNum, 0);
    }
}
#endif

INCLUDE_ASM("fe/feasyncfile", GetFileStatus__15cFEAsyncManageri);
#ifdef SKIP_ASM
int cFEAsyncManager::GetFileStatus(int fileNum)
{
    return fileList[fileNum].fileStatus;
}
#endif

INCLUDE_ASM("fe/feasyncfile", SetFileStatus__15cFEAsyncManagerii);
#ifdef SKIP_ASM
void cFEAsyncManager::SetFileStatus(int fileNum, int status)
{
    fileList[fileNum].fileStatus = status;
}
#endif

INCLUDE_ASM("fe/feasyncfile", Update__15cFEAsyncManager);
#ifdef SKIP_ASM
// Frees dropped pictures once their tick has passed, starts wanted loads, and makes textures of finished ones.
void cFEAsyncManager::Update()
{
    for (int i = 0; i < 5; i++) {
        if (GetFileStatus(i) == 0 || GetFileStatus(i) == 1) {
            if (fileList[i].safeToDeleteTick < cGraphicsMan::TheGraphicsMan->getCurrentFrameCount()) {
                if (fileList[i].dataPtr) {
                    cGraphicsMan::TheGraphicsMan->RemoveTexture(fileList[i].texID);
                    delete[] static_cast<char*>(fileList[i].dataPtr);
                    fileList[i].dataPtr = 0;
                    fileList[i].safeToDeleteTick = 0;
                    fileList[i].texID = -1;
                }
            }
        }
        if (GetFileStatus(i) == 1) {
            if (fileList[i].safeToDeleteTick < cGraphicsMan::TheGraphicsMan->getCurrentFrameCount()) {
                LoadDataFile(i);
            }
        }
        if (GetFileStatus(i) == 2) {
            if (ASYNCFILE_getstatus(fileList[i].asyncFileHandle) == 1) {
                SetFileStatus(i, 3);
                ASYNCFILE_release(fileList[i].asyncFileHandle, 0, 0);
                fileList[i].texID = cGraphicsMan::TheGraphicsMan->AddTexture(
                    static_cast<SHAPE*>(INLINESHAPE_pointer(fileList[i].dataPtr, 0)), "map",
                    GM_TEXTYPE_DYNAMIC, false, -1);
            }
        }
    }
}
#endif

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
#ifdef SKIP_ASM
// Allocates a buffer for the picture and starts loading it, in the background if the file asked for that.
void cFEAsyncManager::LoadDataFile(int fileNum)
{
    fileList[fileNum].fileSize = 0x109A0;
    fileList[fileNum].dataPtr = new ("FE Async Texture", 0x25000000, 0) char[0x109A0];
    SetFileStatus(fileNum, 2);
    if (fileList[fileNum].useAsync) {
        SetFileStatus(fileNum, 2);
        fileList[fileNum].asyncFileHandle =
            ASYNCFILE_loadat(fileList[fileNum].fileName, fileList[fileNum].dataPtr, fileList[fileNum].fileSize);
    } else {
        FILE_loadatz(fileList[fileNum].fileName, fileList[fileNum].dataPtr, fileList[fileNum].fileSize);
        SetFileStatus(fileNum, 3);
    }
}
#endif

INCLUDE_RODATA("fe/feasyncfile", D_00461418);

INCLUDE_RODATA("fe/feasyncfile", D_00461430);

