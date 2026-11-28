#include "common.h"
#include "fe/ovstateautosave.h"

INCLUDE_ASM("_Unknown/cOVState_AUTOSAVE_ctor", __17cOVState_AUTOSAVEP9cUIEnginei);
#ifdef SKIP_ASM
cOVState_AUTOSAVE::cOVState_AUTOSAVE(cUIEngine* engine, int parentScreen) : cFEMemCard(engine, 0)
{
    setHashName(0x25); // retail stores the number, not a hash
    mAutoSaveOn = true;
    mSlot = 0;
    mLastProcessState = false;
    mParentScreen = parentScreen;
}
#endif
