#include "common.h"
#include "input/input.h"

INCLUDE_ASM("input/input", getValue__6cInput12eInputStates);
#ifdef SKIP_ASM
float cInput::getValue(eInputStates state)
{
    return Map->getValue(Pad, state);
}
#endif

INCLUDE_ASM("input/input", func_00320C18);

INCLUDE_ASM("input/input", getState__6cInput12eInputStates);
#ifdef SKIP_ASM
int cInput::getState(eInputStates state)
{
    return Map->getState(Pad, state);
}
#endif
