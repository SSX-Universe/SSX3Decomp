#include "common.h"
#include "scripter/scriptentity.h"

INCLUDE_ASM("scripter/scriptentitycam", __19cScriptEntityCamera);
#ifdef SKIP_ASM
cScriptEntityCamera::cScriptEntityCamera()
{
    mSubType = 9;
    mpCamManager = 0;
}
#endif

INCLUDE_ASM("scripter/scriptentitycam", OnInSeqLock__19cScriptEntityCameraP19cScriptPlayerEntityi);

INCLUDE_ASM("scripter/scriptentitycam", OnInSeqRelease__19cScriptEntityCameraP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
void cScriptEntityCamera::OnInSeqRelease(cScriptPlayerEntity* pEntity, int type)
{
    cScriptEntity::OnInSeqRelease(pEntity, type);
    mSubType = 9;
}
#endif

