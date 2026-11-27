#ifndef ANIMATION_ANIMDATABASE_H
#define ANIMATION_ANIMDATABASE_H

#include "common.h"
#include "animation/animsequencer.h"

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

// One animation's header (PSP layout). Size 0x14.
struct tAdfAnimHeader {
    /* 0x00 */ unsigned int mHashName;
    /* 0x04 */ unsigned int mAnimChunkIndex;
    /* 0x08 */ unsigned short mNumParts;
    /* 0x0A */ unsigned short mNumChunksPerPart;
    /* 0x0C */ unsigned short mNumAnimFrames;
    /* 0x0E */ unsigned short mNumFramesPerChunk;
    /* 0x10 */ unsigned short mTagIndex;
    /* 0x12 */ unsigned short mNumTags;
};

struct tAdfAnimChunk;
struct tAdfTag;

// One loaded animation file (.adf). Names from the PSP build. Only the members used by decompiled code
// are declared.
class cAdfDataSource {
public:
    cAdfDataSource(void* data);
    // Loads a packed .adf file and reads it.
    cAdfDataSource(const char* fileName);
    void populateFromData(void* data);
    // The animation's length in seconds (30 frames a second).
    float getLength(int anim) const { return (Anims[anim].mNumAnimFrames - 1) * (1.0f / 30.0f); }

    /* 0x00 */ void* Data;
    /* 0x04 */ tAdfArchive* Archive;
    /* 0x08 */ tAdfAnimHeader* Anims;
    /* 0x0C */ tAdfAnimChunk* Chunks;
    /* 0x10 */ tAdfTag* Tags;
    /* 0x14 */ unsigned char* ChannelData;
};

// Every loaded animation file. Only the members used by decompiled code are declared.
class cAnimDataBase {
public:
    float getLength(tAnimID anim) const { return DataSources[anim.SourceID]->getLength(anim.AnimID); }
    void addSource(unsigned char sourceID, cAdfDataSource* source) { DataSources[sourceID] = source; }
    static cAnimDataBase* getAnimDataBase() { return TheAnimDataBase; }

    /* 0x000 */ cAdfDataSource* DataSources[255];

    static cAnimDataBase* TheAnimDataBase;
};

#endif /* ANIMATION_ANIMDATABASE_H */
