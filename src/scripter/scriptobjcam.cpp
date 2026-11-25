#include "common.h"
#include "scripter/scriptobjcam.h"

INCLUDE_ASM("scripter/scriptobjcam", __16cScriptObjCamerai);

INCLUDE_ASM("scripter/scriptobjcam", func_0027D680);

INCLUDE_ASM("scripter/scriptobjcam", func_0027D688);

INCLUDE_ASM("scripter/scriptobjcam", func_0027D788);

INCLUDE_ASM("scripter/scriptobjcam", func_0027D790);

INCLUDE_ASM("scripter/scriptobjcam", PauseObjScript__16cScriptObjCamera);
#ifdef SKIP_ASM
void cScriptObjCamera::PauseObjScript()
{
    mpCameraManager->PauseObjScript();
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", ResumeObjScript__16cScriptObjCamera);
#ifdef SKIP_ASM
void cScriptObjCamera::ResumeObjScript()
{
    mpCameraManager->ResumeObjScript();
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", OnStartObjectUse__16cScriptObjCamerai);

INCLUDE_ASM("scripter/scriptobjcam", OnEndObjectUse__16cScriptObjCamerai);

INCLUDE_ASM("scripter/scriptobjcam", CalculateBaseTransform__16cScriptObjCameraP19cScriptEntityCamera);

