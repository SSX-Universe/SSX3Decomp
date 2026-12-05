#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/func_003A5AE0", setParentState__8cUIStateP8cUIState);
#ifdef SKIP_ASM
void cUIState::setParentState(cUIState* parentState)
{
    mpParentState = parentState;
}
#endif
