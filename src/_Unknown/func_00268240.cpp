#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00268240", clone__CQ26online17AcctTooYoungEvent);
#ifdef SKIP_ASM
online::Event* online::AcctTooYoungEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) AcctTooYoungEvent(Unknown0C);
}
#endif
