// Out-of-line copies of the inlines in event.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/event_268460.
#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("inline/event_2684C0", clone__CQ26online15FindPlayerEvent);
#ifdef SKIP_ASM
online::Event* online::FindPlayerEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) FindPlayerEvent(Unknown08, Unknown0C, Unknown10, Unknown14, Unknown18);
}
#endif
