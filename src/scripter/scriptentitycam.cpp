#include "common.h"
#include "scripter/scriptentity.h"
#include "scripter/ssxscriptengine.h"
#include "scripter/scriptobjcammgr.h"

INCLUDE_ASM("scripter/scriptentitycam", __19cScriptEntityCamera);
#ifdef SKIP_ASM
cScriptEntityCamera::cScriptEntityCamera()
{
    mSubType = 9;
    mpCamManager = 0;
}
#endif

INCLUDE_ASM("scripter/scriptentitycam", OnInSeqLock__19cScriptEntityCameraP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// Takes the camera subtype from the script header for the entity's camera type.
void cScriptEntityCamera::OnInSeqLock(cScriptPlayerEntity* pEntity, int type)
{
    cScriptEntity::OnInSeqLock(pEntity, type);
    switch (pEntity->GetType()) {
    case 0:
        mSubType = GetSSXCameraManualHeader(pEntity)->subType;
        break;
    case 1:
        mSubType = GetSSXCameraTargetHeader(pEntity)->subType;
        break;
    case 2:
        mSubType = GetSSXCameraSubjectHeader(pEntity)->subType;
        break;
    case 3:
        mSubType = GetSSXCameraAlgorithmicHeader(pEntity)->subType;
        break;
    }
}
#endif

INCLUDE_ASM("scripter/scriptentitycam", OnInSeqRelease__19cScriptEntityCameraP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
void cScriptEntityCamera::OnInSeqRelease(cScriptPlayerEntity* pEntity, int type)
{
    cScriptEntity::OnInSeqRelease(pEntity, type);
    mSubType = 9;
}
#endif

INCLUDE_ASM("scripter/scriptentitycam", IsMatchingEntity__19cScriptEntityCameraP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// Lock types below 4 match when the sequence plays in this camera manager's view.
bool cScriptEntityCamera::IsMatchingEntity(cScriptPlayerEntity* pEntity, int type)
{
    if (type >= 4) {
        return false;
    } else {
        return ScriptEngine->GetScriptSetupInfo(pEntity->GetOwner())->viewIndex == mpCamManager->mViewIndex;
    }
}
#endif

