#ifndef INSEQ_SCRIPTPLAYERCHANNELBLOCK_H
#define INSEQ_SCRIPTPLAYERCHANNELBLOCK_H

#include "common.h"
#include "scripter/scriptentity.h"

// In front of a block channel's keys (PSP layout). Size 0x8.
struct tInSeqBlockChannelHeader {
    /* 0x0 */ unsigned short numKeys;
    /* 0x2 */ unsigned short numTracks;
    /* 0x4 */ char keyStart;
    /* 0x5 */ char dummyPad[3];
};

// One key of a block channel; the next key starts keySize bytes on (PSP layout). Size 0x14.
struct tInSeqBlockChannelKey {
    /* 0x00 */ unsigned short keySize;
    /* 0x02 */ unsigned short track;
    /* 0x04 */ unsigned short frameStart;
    /* 0x06 */ unsigned short frameEnd;
    /* 0x08 */ int enumVal;
    /* 0x0C */ unsigned int numOverlapFrames;
    /* 0x10 */ char customDataStart;
    /* 0x11 */ char dummyPad[3];
};

// Layouts from the PSP build.
struct tInSeqBlock {
    /* 0x00 */ int value;
    /* 0x04 */ int track;
    /* 0x08 */ int scriptStartFrame;
    /* 0x0C */ int scriptEndFrame;
    /* 0x10 */ unsigned int overlapInFrames;
};

struct tBlockEntry {
    /* 0x00 */ tInSeqBlock data;
    /* 0x14 */ void* pCustom;
    /* 0x18 */ tBlockEntry* pNext;
};

// A channel whose keys are blocks that stay active for a span (PSP layout, 4 bytes further on here).
// Only what decompiled code uses is declared.
class cScriptPlayerChannelBlock : public cScriptPlayerChannel {
public:
    cScriptPlayerChannelBlock();
    void LoadNextScriptKey();
    virtual bool Play(const char* pScriptData, cScriptPlayerEntity* pOwner, int& events);
    virtual void Stop();
    virtual bool Update(float currFrameNum, float frameDelta, int& events);
    virtual ~cScriptPlayerChannelBlock();
    virtual void* GetValue();
    virtual void* GetCustom();
    virtual int GetType();
    virtual cScriptPlayerEntity* GetOwner();
    virtual bool IsPlaying();
    int GetNextKeyFrame();
    tBlockEntry* AddActiveKey(tInSeqBlockChannelKey* pKey);

    /* 0x08 */ const char* mpData;
    /* 0x0C */ cScriptPlayerEntity* mpOwner;
    /* 0x10 */ tInSeqBlockChannelHeader* mpHeader;
    /* 0x14 */ tInSeqBlockChannelKey* mpNextKey;
    /* 0x18 */ int mNextKeyIndex;
    /* 0x1C */ tInSeqBlock* mpDataArray;
    /* 0x20 */ tBlockEntry* mpBlockArray;
    /* 0x24 */ tBlockEntry* mpActiveBlockList;
    /* 0x28 */ int mNumActiveBlocks;
};

#endif /* INSEQ_SCRIPTPLAYERCHANNELBLOCK_H */
