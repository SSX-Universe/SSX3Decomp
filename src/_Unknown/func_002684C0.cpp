#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002684C0", clone__CQ26online15FindPlayerEvent);
#ifdef SKIP_ASM
online::Event* online::FindPlayerEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) FindPlayerEvent(Unknown08, Unknown0C, Unknown10, Unknown14, Unknown18);
}
#endif
