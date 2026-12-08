// Out-of-line copies of the inlines in event.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/event_268210.
#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("inline/event_268240", clone__CQ26online17AcctTooYoungEvent);
#ifdef SKIP_ASM
online::Event* online::AcctTooYoungEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) AcctTooYoungEvent(Unknown0C);
}
#endif
