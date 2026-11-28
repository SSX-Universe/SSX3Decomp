#include "common.h"
#include "fe/ovstates.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES_handleNext", handleNext__17cOVState_TOPTIMESP8cUIThing);
#ifdef SKIP_ASM
// Acts on the chosen button's misc data, once.
void cOVState_TOPTIMES::handleNext(cUIThing* thing)
{
    if (!mIsNextScreenPending) {
        switch (thing->getMiscData()) {
        case 0:
            mIsNextScreenPending = true;
            cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
            break;
        case 1:
            mIsNextScreenPending = true;
            cOVStateManager::triggerOverlay(static_cast<tOVStateEnum>(0x13)); // value unnamed on the PS2
            break;
        }
    }
}
#endif
