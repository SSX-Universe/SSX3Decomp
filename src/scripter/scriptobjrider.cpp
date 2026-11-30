#include "common.h"
#include "scripter/scriptobjrider.h"

INCLUDE_ASM("scripter/scriptobjrider", __15cScriptObjRider);
#ifdef SKIP_ASM
cScriptObjRider::cScriptObjRider()
    : cScriptObject(3)
{
    mpAnimBankInfo = 0;
    mpSoundBankInfo = 0;
    mBaseTransform.setIdentity();
    mBaseRotX = 0.0f;
    mBaseRotY = 0.0f;
    mBaseRotZ = 0.0f;
}
#endif

INCLUDE_ASM("scripter/scriptobjrider", OnStartObjectUse__15cScriptObjRideri);

INCLUDE_ASM("scripter/scriptobjrider", OnEndObjectUse__15cScriptObjRideri);
#ifdef SKIP_ASM
void cScriptObjRider::OnEndObjectUse(int playerId)
{
    cScriptObject::OnEndObjectUse(playerId);
    mBaseTransform.setIdentity();
    mBaseRotX = 0.0f;
    mBaseRotY = 0.0f;
    mBaseRotZ = 0.0f;
    mpAnimBankInfo = 0;
    mpSoundBankInfo = 0;
}
#endif

INCLUDE_ASM("scripter/scriptobjrider", IsMatchingEntity__15cScriptObjRiderP19cScriptPlayerEntityi);

INCLUDE_ASM("scripter/scriptobjrider", ScriptAnimIDToGameAnimInfo__15cScriptObjRideriRiT2);

INCLUDE_ASM("scripter/scriptobjrider", func_00280548);

INCLUDE_ASM("scripter/scriptobjrider", IsSuitableRole__15cScriptObjRiderP6cRideriP17cScriptPlayerMain);

