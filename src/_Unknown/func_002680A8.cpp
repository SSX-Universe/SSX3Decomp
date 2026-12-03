#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002680A8", clone__CQ26online9ChatEvent);
#ifdef SKIP_ASM
online::Event* online::ChatEvent::clone() const
{
    return new ("ChatEvent", 0x20000000, 0) ChatEvent(Unknown08, Unknown0C);
}
#endif
