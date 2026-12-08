#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/func_003A5828", setAllCtrlBits__8cUIStatec);
#ifdef SKIP_ASM
void cUIState::setAllCtrlBits(char bits)
{
    mCtrlBits = bits;
}
#endif
