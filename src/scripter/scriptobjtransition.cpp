#include "common.h"
#include "scripter/scriptobjtransition.h"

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
    mInfo.transitionColour = 0;
}
#endif

INCLUDE_ASM("scripter/scriptobjtransition", Update__20cScriptObjTransitionf);
#ifdef SKIP_ASM
// Advances the running transition (dt is in 60ths of a second) and clears it once it has played out.
void cScriptObjTransition::Update(float dt)
{
    if (mPlayerID >= 0) {
        mInfo.currTime += dt * (1.0f / 60.0f);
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
void cScriptObjTransition::SetTransition(int playerID, eScriptTransition transition, float inTime, float holdTime,
                                         float outTime, float currTime)
{
    SetTransition(playerID, transition, mInfo.transitionColour, inTime, holdTime, outTime, currTime);
}
#endif

INCLUDE_RODATA("scripter/scriptobjtransition", D_00482060);

INCLUDE_ASM("scripter/scriptobjtransition", SetTransition__20cScriptObjTransitioni17eScriptTransitioniffff);

INCLUDE_ASM("scripter/scriptobjtransition", IsInUseByPlayer__20cScriptObjTransitioni);
#ifdef SKIP_ASM
bool cScriptObjTransition::IsInUseByPlayer(int playerID)
{
    return mPlayerID == playerID;
}
#endif

