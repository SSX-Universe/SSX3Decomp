#include "common.h"
#include "fe/festateeventselect.h"

INCLUDE_ASM("_Unknown/func_00186778", onDestroyScreen__19cFEStateEventSelect);
#ifdef SKIP_ASM
void cFEStateEventSelect::onDestroyScreen()
{
    cUIState::onDestroyScreen();
    mMap.onDestroyScreen();
}
#endif
