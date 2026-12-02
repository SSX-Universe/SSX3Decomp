#include "common.h"
#include "fe/festateeventselect.h"

INCLUDE_ASM("_Unknown/func_00186998", onInputAlways__19cFEStateEventSelectP8cUIInput);
#ifdef SKIP_ASM
void cFEStateEventSelect::onInputAlways(cUIInput* input)
{
    mMap.onInputAlways(input);
    cUIState::onInputAlways(input);
}
#endif
