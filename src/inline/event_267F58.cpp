// Out-of-line copies of the inlines in event.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/event_267F28.
#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("inline/event_267F58", clone__CQ26online15BuddyErrorEvent);
#ifdef SKIP_ASM
online::Event* online::BuddyErrorEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) ErrorEvent(Error);
}
#endif
