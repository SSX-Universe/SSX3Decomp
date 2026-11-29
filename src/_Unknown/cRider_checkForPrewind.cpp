#include "common.h"
#include "visualfx/cheatfx.h"
#include "ai/riderhandler.h"

INCLUDE_ASM("_Unknown/cRider_checkForPrewind", checkForPrewind__6cRiderbT1);
#ifdef SKIP_ASM
// Switches to the prewind control. Forced calls also tell the cheat effects.
bool cRider::checkForPrewind(bool pressed, bool force)
{
    if (force) {
        reinterpret_cast<cCheatFX*>(RiderHandler->CheatFX)->setCheatInput(1);
    }
    if ((JumpHeldSec == 0.0f && pressed) || force) {
        if (getControlState() == CS_BoardPress) {
            RiderHandler->cBoardPressControl::forceExit();
        }
        setControlState(CS_Prewind);
        return true;
    }
    JumpHeldSec = 1.0f;
    return false;
}
#endif
