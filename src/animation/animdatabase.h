#ifndef ANIMATION_ANIMDATABASE_H
#define ANIMATION_ANIMDATABASE_H

#include "common.h"

struct tAdfArchive;
struct tAdfAnimHeader;
struct tAdfAnimChunk;
struct tAdfTag;

// One loaded animation file (.adf). Names from the PSP build. Only the members used by decompiled code
// are declared.
class cAdfDataSource {
public:
    cAdfDataSource(void* data);
    void populateFromData(void* data);

    /* 0x00 */ void* Data;
    /* 0x04 */ tAdfArchive* Archive;
    /* 0x08 */ tAdfAnimHeader* Anims;
    /* 0x0C */ tAdfAnimChunk* Chunks;
    /* 0x10 */ tAdfTag* Tags;
    /* 0x14 */ unsigned char* ChannelData;
};

#endif /* ANIMATION_ANIMDATABASE_H */
