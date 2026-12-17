#ifndef SCRIPTER_SCRIPTOBJ_H
#define SCRIPTER_SCRIPTOBJ_H
#pragma interface

#include "common.h"

class cScriptEntity;

// Only the members used by decompiled code are declared.
class cScriptObject {
public:
    cScriptObject(int objType);
    virtual ~cScriptObject();
    virtual void PauseObjScript();
    virtual void ResumeObjScript();
    virtual void OnStartObjectUse(int playerID);
    virtual void OnEndObjectUse(int playerID);
    virtual int GetNumScriptEntities() = 0;
    virtual cScriptEntity* GetScriptEntity(int index) = 0;
    void InitScriptObject();
    void DeInitScriptObject();
    // Out-of-line copies in inline/scriptobj_2847C8, in this order (PSP names, not const there).
    int GetObjectType() { return mObjType; }
    int GetObjectID() { return mObjID; }
    bool IsInUse() { return mInUse > 0; }

    /* 0x0 */ int mObjType;
    /* 0x4 */ int mObjID;
    /* 0x8 */ int mInUse;
    // vtable pointer at 0xC
};

#endif /* SCRIPTER_SCRIPTOBJ_H */
