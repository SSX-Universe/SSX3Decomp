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

INCLUDE_ASM("scripter/scriptobjtransition", func_00282D30);

INCLUDE_ASM("scripter/scriptobjtransition", func_00282DA8);

INCLUDE_ASM("scripter/scriptobjtransition", func_00282DB0);

INCLUDE_RODATA("scripter/scriptobjtransition", D_00482060);

