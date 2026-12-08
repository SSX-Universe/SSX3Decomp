// Out-of-line copies of the inlines in event.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/event_2682A8.
#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("inline/event_268308", clone__CQ26online15AcctLockedEvent);
#ifdef SKIP_ASM
online::Event* online::AcctLockedEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) AcctLockedEvent(Unknown0C, Unknown10);
}
#endif
