#include "common.h"
#include "fe/festateeventselect.h"

INCLUDE_ASM("_Unknown/func_00186748", onGainFocus__19cFEStateEventSelectP8cUIState);
#ifdef SKIP_ASM
void cFEStateEventSelect::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
    mMap.onGainFocus();
}
#endif
