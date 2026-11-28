#include "common.h"
#include "fe/feflowstate.h"

INCLUDE_ASM("_Unknown/cFEFlowState_getValue", getValue__12cFEFlowStatec);
#ifdef SKIP_ASM
char cFEFlowState::getValue(char state)
{
    return mpValues[state];
}
#endif
