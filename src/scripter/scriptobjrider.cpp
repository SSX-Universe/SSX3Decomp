#include "common.h"
#include "scripter/scriptobjrider.h"

INCLUDE_ASM("scripter/scriptobjrider", __15cScriptObjRider);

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

