#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/clone", clone__CQ26online5Event);
#ifdef SKIP_ASM
online::Event* online::Event::clone() const
{
    return new ("NetEvent", 0x20000000, 0) Event(*this);
}
#endif
