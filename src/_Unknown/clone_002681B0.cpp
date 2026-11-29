#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/clone_002681B0", clone__CQ26online9NewsEvent);
#ifdef SKIP_ASM
online::Event* online::NewsEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) NewsEvent(Text);
}
#endif
