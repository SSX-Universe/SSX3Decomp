// Out-of-line copies of the templates in bxvector.h (see docs/decomp_workflow.md, "Inline copies").
// BuddyMan's message list (see its mMessages for the allocator type).
#include "common.h"
#include "bx/bxvector.h"

// A received message (July 17 name). Only the name is needed here.
class cPrivateMessage;

INCLUDE_ASM("inline/bxvector_267128", _M_insert_aux__t6vector2ZPC15cPrivateMessageZt11BXAllocator1ZP15cPrivateMessagePPC15cPrivateMessageRCPC15cPrivateMessage);
#ifdef SKIP_ASM
template void vector<const cPrivateMessage*, BXAllocator<cPrivateMessage*> >::_M_insert_aux(const cPrivateMessage**, const cPrivateMessage* const&);
#endif

// A received challenge (July 17 name; allocation tag "cChallenger", 0x40 bytes). Only the name is needed here.
class cChallenger;

INCLUDE_ASM("inline/bxvector_267128", _M_insert_aux__t6vector2ZPC11cChallengerZt11BXAllocator1ZP11cChallengerPPC11cChallengerRCPC11cChallenger);
#ifdef SKIP_ASM
template void vector<const cChallenger*, BXAllocator<cChallenger*> >::_M_insert_aux(const cChallenger**, const cChallenger* const&);
#endif
