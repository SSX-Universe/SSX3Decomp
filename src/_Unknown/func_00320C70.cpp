#include "common.h"
#include "input/input.h"
#include "input/inputmap.h"

INCLUDE_ASM("_Unknown/func_00320C70", func_00320C70__6cInputi16eButtonModifiersffffffff);
#ifdef SKIP_ASM
// The map's func_00321188 for this pad (unnamed).
bool cInput::func_00320C70(int state, eButtonModifiers modifier, float c1, float c2, float c3, float c4, float c5,
                           float c6, float c7, float c8)
{
    return Map->func_00321188(Pad, state, modifier, c1, c2, c3, c4, c5, c6, c7, c8);
}
#endif
