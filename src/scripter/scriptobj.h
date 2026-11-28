#ifndef SCRIPTER_SCRIPTOBJ_H
#define SCRIPTER_SCRIPTOBJ_H

#include "common.h"

class cScriptEntity;

// Only the members used by decompiled code are declared.
class cScriptObject {
public:
    cScriptObject(int objType);
    virtual ~cScriptObject();
    virtual void PauseObjScript();
    virtual void ResumeObjScript();
    virtual void OnStartObjectUse(int playerId);
    virtual void OnEndObjectUse(int playerId);
    virtual int GetNumScriptEntities();
    virtual cScriptEntity* GetScriptEntity(int index);
    void InitScriptObject();
    void DeInitScriptObject();
    bool IsInUse() const { return mInUse > 0; }
    int GetObjectID() { return mObjID; }
    int GetObjectType() const { return mObjType; }

    /* 0x0 */ int mObjType;
    /* 0x4 */ int mObjID;
    /* 0x8 */ int mInUse;
    // vtable pointer at 0xC
};

#endif /* SCRIPTER_SCRIPTOBJ_H */
