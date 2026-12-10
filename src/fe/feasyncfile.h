#ifndef FE_FEASYNCFILE_H
#define FE_FEASYNCFILE_H

#include "common.h"
#include "be/belibrary.h"

// The path prefix of the map pictures (unnamed small data; points at "|map_mtn").
extern const char* gMap_3PeakFilename;
// The path prefixes of the three single-peak pictures.
extern const char* gMap_1PeakFilenames[];

struct tFEAsyncFile {
    /* 0x000 */ char fileName[256];
    /* 0x100 */ void* dataPtr;
    /* 0x104 */ int asyncFileHandle;
    /* 0x108 */ bool useAsync;
    /* 0x10C */ int fileSize;
    /* 0x110 */ int texID;
    /* 0x114 */ int fileStatus;
    /* 0x118 */ int safeToDeleteTick;
};
class cFEAsyncManager {
public:
    ~cFEAsyncManager();
    /* 0x000 */ tFEAsyncFile fileList[5];
    /* 0x58c */ int mMapGfxBigFile;

    cFEAsyncManager();
    void Init();
    void UnloadAll();
    void Update();
    void UnloadFEAsyncFile(int fileNum);
    int GetFileStatus(int fileNum);
    int GetFreeAsyncFile();
    void SetFileStatus(int fileNum, int status);
    void LoadDataFile(int fileNum);
    void Load3PeakPic(int fileNum, bool isAsync);
    void Load1PeakPic(int peak, int fileNum, bool isAsync);
    void LoadLocationPic(eBELocationID location, int fileNum, bool isAsync);
    void FlushFEAsyncTextures();
};

#endif
