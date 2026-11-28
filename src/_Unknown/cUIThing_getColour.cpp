#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cUIThing_getColour", getColour__8cUIThingR5tARGB);
#ifdef SKIP_ASM
void cUIThing::getColour(tARGB& colour)
{
    colour = mColour;
}
#endif
