// Out-of-line copies of the inlines in event.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/event_267E98.
#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("inline/event_267EC8", clone__CQ26online10ErrorEvent);
#ifdef SKIP_ASM
online::Event* online::ErrorEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) ErrorEvent(Error);
}
#endif
