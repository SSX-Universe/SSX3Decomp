#ifndef INSEQ_SCRIPTPLAYERCHANNELEVENT_H
#define INSEQ_SCRIPTPLAYERCHANNELEVENT_H

#include "common.h"
#include "scripter/scriptentity.h"

// Layouts from the PSP build.
struct tInSeqEventChannelHeader {
    /* 0x0 */ unsigned short numKeys;
    /* 0x2 */ unsigned short maxSimultaneousEvents;
    /* 0x4 */ char keyStart;
    /* 0x5 */ char dummyPad[3];
};

struct tInSeqEventChannelKey {
    /* 0x0 */ unsigned short keySize;
    /* 0x2 */ unsigned short frameNum;
    /* 0x4 */ int enumVal;
    /* 0x8 */ char customDataStart; // only present when keySize is over 8
    /* 0x9 */ char dummyPad[3];
};

struct tEventEntry {
    /* 0x0 */ int eventID;
    /* 0x4 */ void* pCustom;
};

// A channel whose keys fire events (PSP layout, 4 bytes further on here). Only what decompiled code uses is
// declared.
class cScriptPlayerChannelEvent : public cScriptPlayerChannel {
public:
    cScriptPlayerChannelEvent();
    virtual bool Play(const char* pScriptData, cScriptPlayerEntity* pOwner, int& events);
    virtual void Stop();
    virtual ~cScriptPlayerChannelEvent();
    virtual void* GetValue();
    virtual void* GetCustom();
    virtual int GetType();
    virtual cScriptPlayerEntity* GetOwner();
    virtual bool IsPlaying();
    // Fires the keys reached by currFrame; returns whether keys are left.
    bool Update(float currFrameNum, float frameDelta, int& events);
    int GetNextKeyFrame();
    tEventEntry* AddActiveKey(tInSeqEventChannelKey* pKey);
    void LoadNextScriptKey();

    /* 0x08 */ const char* mpData;
    /* 0x0C */ cScriptPlayerEntity* mpOwner;
    /* 0x10 */ tInSeqEventChannelHeader* mpHeader;
    /* 0x14 */ tInSeqEventChannelKey* mpNextKey;
    /* 0x18 */ int mNextKeyIndex;
    /* 0x1C */ tEventEntry* mpEventArray;
    /* 0x20 */ int mNumActiveEvents;
    /* 0x24 */ float mEventFrame;
};

#endif /* INSEQ_SCRIPTPLAYERCHANNELEVENT_H */
