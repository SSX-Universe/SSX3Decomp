#include "common.h"
#include "online/event.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002687C0", clone__CQ26online21tUnknownUserInfoEvent);
#ifdef SKIP_ASM
online::Event* online::tUnknownUserInfoEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0)
        tUnknownUserInfoEvent(Unknown008, Unknown028, Unknown048, Unknown148, Unknown14C, Unknown150);
}
#endif
