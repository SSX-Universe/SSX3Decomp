#include "common.h"
#include "animation/animsequencer.h"

INCLUDE_ASM("_Unknown/clear", clear__Q213cAnimSequence11tEventFlagsi);
#ifdef SKIP_ASM
// Clears the event, noting in IsJustChanged that it was set.
void cAnimSequence::tEventFlags::clear(int event)
{
    unsigned long mask = 1UL << event;
    IsJustChanged |= mask & IsSet;
    IsSet &= ~mask;
}
#endif
