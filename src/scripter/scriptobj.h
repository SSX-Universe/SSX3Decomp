#ifndef SCRIPTER_SCRIPTOBJ_H
#define SCRIPTER_SCRIPTOBJ_H

#include "common.h"

// Only the members used by decompiled code are declared.
class cScriptObject {
public:
    void OnStartObjectUse(int playerId);
    void OnEndObjectUse(int playerId);

    /* 0x0 */ int mObjType;
    /* 0x4 */ int mObjID;
    /* 0x8 */ int mInUse;
};

#endif /* SCRIPTER_SCRIPTOBJ_H */
