#include "common.h"
#include "scripter/scriptobjtransition.h"
#include "scripter/scriptobjcammgr.h"

INCLUDE_ASM("scripter/scriptobjtransition", __20cScriptObjTransition);
#ifdef SKIP_ASM
cScriptObjTransition::cScriptObjTransition()
    : cScriptObject(2)
{
    mpCameraManager = 0;
    mPlayerID = -1;
    mInfo.currTime = 0.0f;
    mInfo.inTime = 0.0f;
    mInfo.holdTime = 0.0f;
    mInfo.outTime = 0.0f;
    mInfo.transition = keScriptTransition_Num;
    mInfo.transitionColour = keScriptTransitionColour_Black;
}
#endif

INCLUDE_ASM("scripter/scriptobjtransition", Update__20cScriptObjTransitionf);
#ifdef SKIP_ASM
// Advances the running transition (dt is in 60ths of a second) and clears it once it has played out.
void cScriptObjTransition::Update(float frameDelta)
{
    if (mPlayerID >= 0) {
        mInfo.currTime += frameDelta * (1.0f / 60.0f);
        if (mInfo.currTime >= mInfo.inTime + mInfo.holdTime + mInfo.outTime - 0.01f) {
            SetTransition(mPlayerID, keScriptTransition_Num, 0.0f, 0.0f, 0.0f, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjtransition", SetCameraManager__20cScriptObjTransitionP23cScriptObjCameraManager);
#ifdef SKIP_ASM
void cScriptObjTransition::SetCameraManager(cScriptObjCameraManager* pManager)
{
    mpCameraManager = pManager;
}
#endif

INCLUDE_ASM("scripter/scriptobjtransition", SetTransition__20cScriptObjTransitioni17eScriptTransitionffff);
#ifdef SKIP_ASM
void cScriptObjTransition::SetTransition(int playerID, eScriptTransition transition, float currFrame, float outFrames,
                                         float inFrames, float holdFrames)
{
    SetTransition(playerID, transition, mInfo.transitionColour, currFrame, outFrames, inFrames, holdFrames);
}
#endif

INCLUDE_RODATA("scripter/scriptobjtransition", _vt$20cScriptObjTransition);

INCLUDE_ASM("scripter/scriptobjtransition", SetTransition__20cScriptObjTransitioni17eScriptTransitioniffff);
#ifdef SKIP_ASM
// Ends the running transition, then starts the new one unless it has already played out.
void cScriptObjTransition::SetTransition(int playerID, eScriptTransition transition, int transitionColour,
                                         float currFrame, float outFrames, float inFrames, float holdFrames)
{
    if (mInfo.transition != keScriptTransition_Num) {
        OnEndObjectUse(mPlayerID);
    }
    if (transition == keScriptTransition_Num || inFrames + holdFrames + outFrames <= currFrame) {
        mInfo.currTime = 0.0f;
        mInfo.inTime = 0.0f;
        mInfo.holdTime = 0.0f;
        mInfo.outTime = 0.0f;
        mInfo.transition = keScriptTransition_Num;
        mPlayerID = -1;
    } else {
        mInfo.currTime = 0.0f;
        mInfo.inTime = inFrames * (1.0f / 60.0f);
        mInfo.holdTime = holdFrames * (1.0f / 60.0f);
        mInfo.outTime = outFrames * (1.0f / 60.0f);
        mInfo.transition = transition;
        mInfo.transitionColour = transitionColour;
        mPlayerID = playerID;
        OnStartObjectUse(mPlayerID);
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjtransition", IsInUseByPlayer__20cScriptObjTransitioni);
#ifdef SKIP_ASM
bool cScriptObjTransition::IsInUseByPlayer(int playerID)
{
    return mPlayerID == playerID;
}
#endif

INCLUDE_ASM("scripter/scriptobjtransition", PauseObjScript__20cScriptObjTransition);
#ifdef SKIP_ASM
void cScriptObjTransition::PauseObjScript()
{
    mpCameraManager->PauseObjScript();
}
#endif

INCLUDE_ASM("scripter/scriptobjtransition", ResumeObjScript__20cScriptObjTransition);
#ifdef SKIP_ASM
void cScriptObjTransition::ResumeObjScript()
{
    mpCameraManager->ResumeObjScript();
}
#endif

INCLUDE_RODATA("scripter/scriptobjtransition", _vt$16cScriptObjCamera);

INCLUDE_RODATA("scripter/scriptobjtransition", D_00482100);

INCLUDE_RODATA("scripter/scriptobjtransition", D_00482168);

INCLUDE_RODATA("scripter/scriptobjtransition", D_004821A0);

INCLUDE_RODATA("scripter/scriptobjtransition", D_004821B8);

INCLUDE_RODATA("scripter/scriptobjtransition", _vt$10cVidEngine);

INCLUDE_RODATA("scripter/scriptobjtransition", _vt$23cScriptSoundBankManager);

INCLUDE_RODATA("scripter/scriptobjtransition", D_00482260);

INCLUDE_RODATA("scripter/scriptobjtransition", D_00482298);

INCLUDE_RODATA("scripter/scriptobjtransition", D_004822E0);

INCLUDE_RODATA("scripter/scriptobjtransition", D_00482318);

INCLUDE_RODATA("scripter/scriptobjtransition", D_00482360);

INCLUDE_RODATA("scripter/scriptobjtransition", D_00482398);

INCLUDE_RODATA("scripter/scriptobjtransition", D_004823DC);

INCLUDE_RODATA("scripter/scriptobjtransition", _vt$19cScriptEntityCamera);

