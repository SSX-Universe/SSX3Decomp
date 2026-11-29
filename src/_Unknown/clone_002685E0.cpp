#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/clone_002685E0", clone__CQ26online9PingEvent);

#ifdef SKIP_ASM
online::Event* online::PingEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) PingEvent(Text, Unknown0C);
}
#endif
