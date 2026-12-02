#include "common.h"
#include "fe/festateeventselect.h"

INCLUDE_ASM("_Unknown/func_00186978", onInputBegin__19cFEStateEventSelectP8cUIInput);
#ifdef SKIP_ASM
// Hands the input to the world map template embedded in the state.
bool cFEStateEventSelect::onInputBegin(cUIInput* input)
{
    return mMap.onInputBegin(input);
}
#endif
