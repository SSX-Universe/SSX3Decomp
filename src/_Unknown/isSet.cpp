#include "common.h"
#include "animation/animsequencer.h"

INCLUDE_ASM("_Unknown/isSet", isSet__Q213cAnimSequence11tEventFlagsi);
#ifdef SKIP_ASM
bool cAnimSequence::tEventFlags::isSet(int event)
{
    unsigned long mask = 1ul << event;
    return (IsSet & mask) != 0;
}
#endif
