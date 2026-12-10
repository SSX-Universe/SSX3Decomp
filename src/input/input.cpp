#include "common.h"
#include "input/inputmap.h"
#include "input/input.h"

INCLUDE_ASM("input/input", getValue__6cInput12eInputStates);
#ifdef SKIP_ASM
float cInput::getValue(eInputStates state)
{
    return Map->getValue(Pad, state);
}
#endif

INCLUDE_ASM("input/input", getValue__6cInputi16eButtonModifiersffffffff);
#ifdef SKIP_ASM
float cInput::getValue(int state, eButtonModifiers modifier, float c1, float c2, float c3, float c4, float c5,
                            float c6, float c7, float c8)
{
    return Map->getValue(Pad, state, modifier, c1, c2, c3, c4, c5, c6, c7, c8);
}
#endif

INCLUDE_ASM("input/input", getState__6cInput12eInputStates);
#ifdef SKIP_ASM
bool cInput::getState(eInputStates state)
{
    return Map->getState(Pad, state);
}
#endif

INCLUDE_ASM("input/input", getState__6cInputi16eButtonModifiersffffffff);
#ifdef SKIP_ASM
// The map's getState for this pad (unnamed).
bool cInput::getState(int state, eButtonModifiers modifier, float c1, float c2, float c3, float c4, float c5,
                           float c6, float c7, float c8)
{
    return Map->getState(Pad, state, modifier, c1, c2, c3, c4, c5, c6, c7, c8);
}
#endif
