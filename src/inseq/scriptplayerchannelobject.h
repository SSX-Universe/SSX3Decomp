#ifndef INSEQ_SCRIPTPLAYERCHANNELOBJECT_H
#define INSEQ_SCRIPTPLAYERCHANNELOBJECT_H

#include "common.h"
#include "scripter/scriptentity.h"

struct tInSeqObjectChannelHeader;
struct tInSeqObjectChannelKey;
struct tObjectEntry;

// A channel whose keys place objects that stay active for a span (PSP layout, 4 bytes further on here).
// Only what decompiled code uses is declared.
class cScriptPlayerChannelObject : public cScriptPlayerChannel {
public:
    cScriptPlayerChannelObject();
    virtual bool Play(const char* pScriptData, cScriptPlayerEntity* pOwner, int& events);
    virtual void Stop();
    virtual ~cScriptPlayerChannelObject(); // slot 10, as in the event and block channels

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
