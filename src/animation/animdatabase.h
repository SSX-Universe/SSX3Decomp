#ifndef ANIMATION_ANIMDATABASE_H
#define ANIMATION_ANIMDATABASE_H

#include "common.h"

// Header of a loaded .adf file; the animation headers follow it, and the other sections are found
// through the byte offsets below.
struct tAdfArchive {
    /* 0x00 */ char Header;
    /* 0x01 */ unsigned char Cookie;
    /* 0x02 */ short NumAnims;
    /* 0x04 */ unsigned int AnimChunkOffset;
    /* 0x08 */ unsigned int TagOffset;
    /* 0x0C */ unsigned int ChannelOffset;
}; // size 0x10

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
