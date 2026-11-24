#include "common.h"
#include "input/input.h"

INCLUDE_ASM("input/input", getValue__6cInput12eInputStates);
#ifdef SKIP_ASM
float cInput::getValue(eInputStates state)
{
    return Map->getValue(Pad, state);
}
#endif

