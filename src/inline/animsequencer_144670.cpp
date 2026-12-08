// Out-of-line copies of the inlines in animsequencer.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/rideranim_144630.
#include "common.h"
#include "animation/animsequencer.h"

INCLUDE_ASM("inline/animsequencer_144670", clear__Q213cAnimSequence11tEventFlagsi);
#ifdef SKIP_ASM
// Clears the event, noting in IsJustChanged that it was set.
void cAnimSequence::tEventFlags::clear(int event)
{
    unsigned long mask = 1UL << event;
    IsJustChanged |= mask & IsSet;
    IsSet &= ~mask;
}
#endif

INCLUDE_ASM("inline/animsequencer_144670", isSet__Q213cAnimSequence11tEventFlagsi);
#ifdef SKIP_ASM
bool cAnimSequence::tEventFlags::isSet(int event)
{
    unsigned long mask = 1ul << event;
    return (IsSet & mask) != 0;
}
#endif

INCLUDE_ASM("inline/animsequencer_144670", isJustChanged__Q213cAnimSequence11tEventFlagsi);
#ifdef SKIP_ASM
bool cAnimSequence::tEventFlags::isJustChanged(int event)
{
    unsigned long mask = 1UL << event;
    return (IsJustChanged & mask) != 0;
}
#endif
