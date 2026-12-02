#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00267FE8", clone__CQ26online13NetErrorEvent);
#ifdef SKIP_ASM
online::Event* online::NetErrorEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) NetErrorEvent(Error);
}
#endif
