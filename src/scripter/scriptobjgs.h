#ifndef SCRIPTER_SCRIPTOBJGS_H
#define SCRIPTER_SCRIPTOBJGS_H

#pragma interface

#include "common.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptobj.h"

// The script object for the game state (object type 4). Size 0x1C, same as the PSP build. Only what
// decompiled code uses is declared; the virtuals follow the retail vtables 0x004822E0 (entity part) and
// 0x00482318 (object part).
class cScriptObjGS : public cScriptEntity, public cScriptObject {
public:
    cScriptObjGS();
    // Inline: the engine destructor expands it (linkonce in the July 17 build).
    virtual ~cScriptObjGS() {}
    virtual bool IsMatchingEntity(cScriptPlayerEntity* pEntity, int type);
    virtual void OnEndObjectUse(int playerID);
    // PSP names; the out-of-line copies follow the destructor in scripter/scriptobjgs.
    virtual int GetNumScriptEntities() { return 1; }
    virtual cScriptEntity* GetScriptEntity(int index) { return this; }
    // Probably virtual; its slot isn't confirmed.
    void OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float currFrame, int eventBits);
};

#endif /* SCRIPTER_SCRIPTOBJGS_H */
