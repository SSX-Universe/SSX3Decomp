#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/func_003A5AE8", getParentState__8cUIState);
#ifdef SKIP_ASM
cUIState* cUIState::getParentState()
{
    return mpParentState;
}
#endif
