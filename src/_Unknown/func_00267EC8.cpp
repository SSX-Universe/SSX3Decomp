#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00267EC8", clone__CQ26online10ErrorEvent);
#ifdef SKIP_ASM
online::Event* online::ErrorEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) ErrorEvent(Error);
}
#endif
