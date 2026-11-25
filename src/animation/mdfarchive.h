#ifndef ANIMATION_MDFARCHIVE_H
#define ANIMATION_MDFARCHIVE_H

#include "common.h"

// One model's header in an MDF archive, followed in memory by its unpacked data. Size 0x60 on the PS2 (the
// PSP's tMsfModelHeader is 0x50). Only the members used by decompiled code are declared.
struct tMdfModelHeader {
    /* 0x00 */ char mName[16];
    /* 0x10 */ int mDataOffset;
    /* 0x14 */ int mDataSize;
    /* 0x18 */ char Unknown18[0x48];
};

struct tMdfArchive;

// A loaded MDF model archive: model headers plus packed model data. Same layout as the PSP build.
class cMdfArchive {
public:
    tMdfModelHeader* getModelPartByIndex(int index) const;

    /* 0x0 */ void* Archive;
    /* 0x4 */ const tMdfArchive* ArchiveHeader;
    /* 0x8 */ const tMdfModelHeader* ModelHeaders;
    /* 0xC */ const char* Data;
};

#endif /* ANIMATION_MDFARCHIVE_H */
