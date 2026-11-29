#ifndef SCRIPTER_SCRIPTOBJRIDER_H
#define SCRIPTER_SCRIPTOBJRIDER_H

#include "common.h"
#include "vector.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptobj.h"

struct tScriptAnimBankInfo;
struct tScriptSoundBankInfo;

// A rider driven by scripts. PSP debug layout; only what decompiled code uses is declared.
class cScriptObjRider : public cScriptEntity, public cScriptObject {
public:
    void ScriptAnimIDToGameAnimInfo(int scriptAnim, int& anim, int& flags); // PSP name
    cScriptObjRider();
    virtual ~cScriptObjRider();
    virtual void OnEndObjectUse(int playerId);

    /* 0x1C */ tScriptAnimBankInfo* mpAnimBankInfo;
    /* 0x20 */ tScriptSoundBankInfo* mpSoundBankInfo;
    /* 0x30 */ t4Matrix mBaseTransform;
    /* 0x70 */ float mBaseRotX;
    /* 0x74 */ float mBaseRotY;
    /* 0x78 */ float mBaseRotZ;
};

#endif /* SCRIPTER_SCRIPTOBJRIDER_H */
