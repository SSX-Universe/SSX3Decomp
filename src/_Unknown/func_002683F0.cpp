#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002683F0", clone__CQ26online17tUnknownDownEvent);
#ifdef SKIP_ASM
online::Event* online::tUnknownDownEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tUnknownDownEvent(Unknown0C);
}
#endif
