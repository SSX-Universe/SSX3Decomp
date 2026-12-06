#include "common.h"
#include "bx/bxvector.h"

// A received message (July 17 name). Only the name is needed here.
class cPrivateMessage;

// BuddyMan's message list (see its mMessages for the allocator type).
INCLUDE_ASM("_Unknown/func_00267128", _M_insert_aux__t6vector2ZPC15cPrivateMessageZt11BXAllocator1ZP15cPrivateMessagePPC15cPrivateMessageRCPC15cPrivateMessage);
#ifdef SKIP_ASM
template void vector<const cPrivateMessage*, BXAllocator<cPrivateMessage*> >::_M_insert_aux(const cPrivateMessage**, const cPrivateMessage* const&);
#endif
