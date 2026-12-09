#ifndef SCRIPTER_SCRIPTOBJRIDER_H
#define SCRIPTER_SCRIPTOBJRIDER_H
#pragma interface

#include "common.h"
#include "vector.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptobj.h"

struct tScriptAnimBankInfo;
struct tScriptSoundBankInfo;
class cRider;

// A rider driven by scripts. PSP debug layout; only what decompiled code uses is declared.
class cScriptObjRider : public cScriptEntity, public cScriptObject {
public:
    virtual void OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float time, int key); // empty in retail
    virtual void OnInSeqUpdate(cScriptPlayerEntity* pEntity, int type, float time, float deltaTime, int frame); // empty in retail
    // The anim or sound at a script index, and the number of the bank it comes from (PSP names).
    void ScriptAnimIDToGameAnimInfo(int scriptAnim, int& anim, int& bankNum);
    void ScriptSoundIDToGameSoundInfo(int scriptSound, int& sound, int& bankNum);
    // Whether the rider fits an actor role: 0 is anyone, 1 to 21 name one of the script's subject riders.
    bool IsSuitableRole(cRider* rider, int role, cScriptPlayerMain* player);
    // Slot 6 (+0x30) of the cScriptEntity vtable (PSP name); cRider overrides it.
    virtual cRider* GetAttachedRider() = 0;
    virtual bool IsMatchingEntity(cScriptPlayerEntity* pEntity, int type);
    cScriptObjRider();
    // Inline (~cRider inlines it); its out-of-line copy is inline/scriptobjrider_284AE8 (#pragma implementation).
    virtual ~cScriptObjRider() {}
    virtual void OnStartObjectUse(int playerId);
    // Out-of-line copies in inline/scriptobjrider_284AE8, in this order (PSP names).
    virtual int GetNumScriptEntities() { return 1; }
    virtual cScriptEntity* GetScriptEntity(int index) { return this; }
    t4Matrix* GetBaseTransform() { return &mBaseTransform; }
    float GetBaseRotX() { return mBaseRotX; }
    float GetBaseRotY() { return mBaseRotY; }
    float GetBaseRotZ() { return mBaseRotZ; }
    virtual void OnEndObjectUse(int playerId);

    /* 0x1C */ tScriptAnimBankInfo* mpAnimBankInfo;
    /* 0x20 */ tScriptSoundBankInfo* mpSoundBankInfo;
    /* 0x30 */ t4Matrix mBaseTransform;
    /* 0x70 */ float mBaseRotX;
    /* 0x74 */ float mBaseRotY;
    /* 0x78 */ float mBaseRotZ;
};


// Out-of-line copies in inline/scriptobjrider_284878 (#pragma implementation).

inline void cScriptObjRider::OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float time, int key)
{
}

inline void cScriptObjRider::OnInSeqUpdate(cScriptPlayerEntity* pEntity, int type, float time, float deltaTime, int frame)
{
}

#endif /* SCRIPTER_SCRIPTOBJRIDER_H */
