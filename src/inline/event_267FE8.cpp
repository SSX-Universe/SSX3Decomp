// Out-of-line copies of the inlines in event.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/event_267FB8.
#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("inline/event_267FE8", clone__CQ26online13NetErrorEvent);
#ifdef SKIP_ASM
online::Event* online::NetErrorEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) NetErrorEvent(Error);
}
#endif
