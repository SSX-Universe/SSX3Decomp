#ifndef SCRIPTER_SCRIPTENTITY_H
#define SCRIPTER_SCRIPTENTITY_H

#include "common.h"

class cScriptPlayerEntity;

// Derives from cInSeqCommEntity (0x0) in the PSP build. Size 0xC.
class cScriptEntity {
public:
    bool IsPlaying();

    /* 0x0 */ char Unknown0[0x4];
    /* 0x4 */ int mDBID;
    /* 0x8 */ cScriptPlayerEntity* mpEntity;
};

#endif /* SCRIPTER_SCRIPTENTITY_H */
