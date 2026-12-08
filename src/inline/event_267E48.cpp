// Out-of-line copies of the inlines in event.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/event_267E18.
#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("inline/event_267E48", clone__CQ26online5Event);
#ifdef SKIP_ASM
online::Event* online::Event::clone() const
{
    return new ("NetEvent", 0x20000000, 0) Event(*this);
}
#endif
