#ifndef INSEQ_SCRIPTPLAYERCHANNELOBJECT_H
#define INSEQ_SCRIPTPLAYERCHANNELOBJECT_H

#include "common.h"
#include "scripter/scriptentity.h"

// The start of an object channel's data (PSP layout). The keys follow.
struct tInSeqObjectChannelHeader {
    /* 0x0 */ unsigned short numKeys;
    /* 0x2 */ unsigned short numTracks;
    /* 0x4 */ char keyStart;
    /* 0x5 */ char dummyPad[3];
};

// One object key (PSP layout). keySize is the offset to the next key.
struct tInSeqObjectChannelKey {
    /* 0x00 */ unsigned short keySize;
    /* 0x02 */ unsigned short track;
    /* 0x04 */ unsigned short frameStart;
    /* 0x06 */ unsigned short frameEnd;
    /* 0x08 */ int objectID;
    /* 0x0C */ int objectFrameStart;
    /* 0x10 */ float playRate;
    /* 0x14 */ unsigned int blendInFrames;
    /* 0x18 */ char customDataStart; // present when the key is bigger than 0x18
    /* 0x19 */ char dummyPad[3];
};

// An active object, one per track. Size 0x24; the PSP nests all but the last two members in a tInSeqObject.
struct tObjectEntry {
    /* 0x00 */ int objectID;
    /* 0x04 */ int frameStart;
    /* 0x08 */ int frameEnd;
    /* 0x0C */ int track;
    /* 0x10 */ float objectFrameStart;
    /* 0x14 */ float playRate;
    /* 0x18 */ unsigned int blendInFrames;
    /* 0x1C */ void* pCustom;
    /* 0x20 */ tObjectEntry* pNext;
};

// A channel whose keys place objects that stay active for a span (PSP layout, 4 bytes further on here).
// Only what decompiled code uses is declared.
class cScriptPlayerChannelObject : public cScriptPlayerChannel {
public:
    cScriptPlayerChannelObject();
    virtual bool Play(const char* pScriptData, cScriptPlayerEntity* pOwner, int& events);
    virtual void Stop();
    virtual bool Update(float currFrameNum, float frameDelta, int& events);
    virtual ~cScriptPlayerChannelObject(); // slot 10, as in the event and block channels
    virtual void* GetValue();
    virtual void* GetCustom();
    virtual int GetType();
    virtual cScriptPlayerEntity* GetOwner();
    virtual bool IsPlaying();

    int GetNextKeyFrame();
    // Puts a key's object in its track's entry and adds the entry to the active list.
    tObjectEntry* AddActiveKey(tInSeqObjectChannelKey* pKey);
    void LoadNextScriptKey();

    /* 0x08 */ const char* mpData;
    /* 0x0C */ cScriptPlayerEntity* mpOwner;
    /* 0x10 */ tInSeqObjectChannelHeader* mpHeader;
    /* 0x14 */ tInSeqObjectChannelKey* mpNextKey;
    /* 0x18 */ int mNextKeyIndex;
    /* 0x1C */ tObjectEntry* mpObjectArray;
    /* 0x20 */ tObjectEntry* mpActiveObjectList;
    /* 0x24 */ int mNumActiveObjects;
};

#endif /* INSEQ_SCRIPTPLAYERCHANNELOBJECT_H */
