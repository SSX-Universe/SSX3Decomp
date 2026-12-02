#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00267F58", clone__CQ26online15BuddyErrorEvent);
#ifdef SKIP_ASM
online::Event* online::BuddyErrorEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) ErrorEvent(Error);
}
#endif
