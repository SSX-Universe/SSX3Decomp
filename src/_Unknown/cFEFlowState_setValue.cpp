#include "common.h"
#include "fe/feflowstate.h"

INCLUDE_ASM("_Unknown/cFEFlowState_setValue", setValue__12cFEFlowStatecc);
#ifdef SKIP_ASM
void cFEFlowState::setValue(char state, char value)
{
    mpValues[state] = value;
}
#endif
