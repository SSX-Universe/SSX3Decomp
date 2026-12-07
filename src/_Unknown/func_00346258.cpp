#include "common.h"
#include "object/effectmodifier.h"

INCLUDE_ASM("_Unknown/func_00346258", update__13cHaloModifier);
#ifdef SKIP_ASM
// Turns the halo by Speed each update, starting again from 0 after a full turn either way.
void cHaloModifier::update()
{
    Angle += Speed;
    if (Angle >= 360.0f || Angle <= -360.0f) {
        Angle = 0.0f;
    }
}
#endif
