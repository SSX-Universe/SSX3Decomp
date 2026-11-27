#ifndef INSEQ_SCRIPTPLAYERCHANNELSPLINE_H
#define INSEQ_SCRIPTPLAYERCHANNELSPLINE_H

#include "common.h"
#include "scripter/scriptentity.h"

struct tInSeqSplineChannelHeader;
struct tInSeqSplineChannelKey;

// A channel whose value follows spline keys (PSP layout, 4 bytes further on here). Only what decompiled code
// uses is declared.
class cScriptPlayerChannelSpline : public cScriptPlayerChannel {
public:
    cScriptPlayerChannelSpline();
    virtual bool Play();

    /* 0x08 */ const char* mpData;
    /* 0x0C */ cScriptPlayerEntity* mpOwner;
    /* 0x10 */ tInSeqSplineChannelHeader* mpHeader;
    /* 0x14 */ tInSeqSplineChannelKey* mpCurrKey;
    /* 0x18 */ unsigned int mCurrKeyIndex;
    /* 0x1C */ float mCurrKeyValue;
    /* 0x20 */ const char* mpCurrKeyCustom;
    /* 0x24 */ tInSeqSplineChannelKey* mpNextKey;
};

#endif /* INSEQ_SCRIPTPLAYERCHANNELSPLINE_H */
