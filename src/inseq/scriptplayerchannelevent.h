#ifndef INSEQ_SCRIPTPLAYERCHANNELEVENT_H
#define INSEQ_SCRIPTPLAYERCHANNELEVENT_H

#include "common.h"
#include "scripter/scriptentity.h"

struct tInSeqEventChannelHeader;
struct tInSeqEventChannelKey;
struct tEventEntry;

// A channel whose keys fire events (PSP layout, 4 bytes further on here). Only what decompiled code uses is
// declared.
class cScriptPlayerChannelEvent : public cScriptPlayerChannel {
public:
    cScriptPlayerChannelEvent();
    virtual bool Play();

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
