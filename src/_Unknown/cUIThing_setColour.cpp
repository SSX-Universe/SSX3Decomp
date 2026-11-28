#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_setColour", setColour__8cUIThingRC5tARGB);
#ifdef SKIP_ASM
void cUIThing::setColour(const tARGB& colour)
{
    mColour = colour;
}
#endif
