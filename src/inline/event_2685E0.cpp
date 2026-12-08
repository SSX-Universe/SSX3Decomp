// Out-of-line copies of the inlines in event.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/event_268588.
#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("inline/event_2685E0", clone__CQ26online9PingEvent);
#ifdef SKIP_ASM
online::Event* online::PingEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) PingEvent(Text, Unknown0C);
}
#endif
