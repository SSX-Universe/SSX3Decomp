#include "common.h"
#include "input/input.h"

INCLUDE_ASM("_Unknown/func_00320C48", getState__6cInput12eInputStates);
#ifdef SKIP_ASM
int cInput::getState(eInputStates state)
{
    return Map->getState(Pad, state);
}
#endif
