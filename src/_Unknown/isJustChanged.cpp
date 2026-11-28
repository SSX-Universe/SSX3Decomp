#include "common.h"
#include "animation/animsequencer.h"

INCLUDE_ASM("_Unknown/isJustChanged", isJustChanged__Q213cAnimSequence11tEventFlagsi);
#ifdef SKIP_ASM
bool cAnimSequence::tEventFlags::isJustChanged(int event)
{
    unsigned long mask = 1UL << event;
    return (IsJustChanged & mask) != 0;
}
#endif
