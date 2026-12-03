#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00268308", clone__CQ26online15AcctLockedEvent);
#ifdef SKIP_ASM
online::Event* online::AcctLockedEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) AcctLockedEvent(Unknown0C, Unknown10);
}
#endif
