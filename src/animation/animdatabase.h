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

// A tagged frame of an animation (PSP layout). Size 0x4.
struct tAdfTag {
    /* 0x0 */ unsigned short mTagFrame;
    /* 0x2 */ unsigned short mTagID;
};

// One loaded animation file (.adf). Names from the PSP build. Only the members used by decompiled code
// are declared.
class cAdfDataSource {
public:
    cAdfDataSource(void* data);
    ~cAdfDataSource();
    // Loads a packed .adf file and reads it.
    cAdfDataSource(const char* fileName);
    void populateFromData(void* data);
    // The animation's length in seconds (30 frames a second).
    float getLength(int anim) const { return (Anims[anim].mNumAnimFrames - 1) * (1.0f / 30.0f); }

    int getNumAnims() const { return Archive->NumAnims; }
    unsigned int getHashName(int anim) const { return Anims[anim].mHashName; }
    int getNumTags(int anim) const { return Anims[anim].mNumTags; }
    // The time of one of the animation's tags in seconds.
    float getTagTime(int anim, int tag) const
    {
        return Tags[Anims[anim].mTagIndex + tag].mTagFrame * (1.0f / 30.0f);
    }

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
    cAdfDataSource* getSource(unsigned char sourceID) const { return DataSources[sourceID]; }
    void removeSource(unsigned char sourceID)
    {
        DataSources[sourceID] = 0;
        purgeChanCache();
    }
    void purgeChanCache();

    int getNumTags(tAnimID anim) const { return DataSources[anim.SourceID]->getNumTags(anim.AnimID); }
    float getTagTime(tAnimID anim, int tag) const
    {
        return DataSources[anim.SourceID]->getTagTime(anim.AnimID, tag);
    }

    /* 0x000 */ cAdfDataSource* DataSources[255];

    static cAnimDataBase* TheAnimDataBase;
};

#endif /* ANIMATION_ANIMDATABASE_H */
