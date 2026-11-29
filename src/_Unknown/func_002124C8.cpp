#include "common.h"
#include "fe/ovstateautosave.h"
#include "ui/uiengine.h"

INCLUDE_ASM("_Unknown/func_002124C8", updateDone__17cOVState_AUTOSAVE);

#ifdef SKIP_ASM
void cOVState_AUTOSAVE::updateDone()
{
    if (!mIsDone) {
        getEngine()->getStateStack()->popToStateInclusive();
    }
    mIsDone = true;
}
#endif
