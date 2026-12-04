#include "common.h"
#include "bx/bxvector.h"

// A received challenge (July 17 name; allocation tag "cChallenger", 0x40 bytes). Only the name is needed here.
class cChallenger;

INCLUDE_ASM("_Unknown/func_002672C8", _M_insert_aux__t6vector2ZPC11cChallengerZt11BXAllocator1ZP11cChallengerPPC11cChallengerRCPC11cChallenger);
#ifdef SKIP_ASM
template void vector<const cChallenger*, BXAllocator<cChallenger*> >::_M_insert_aux(const cChallenger**, const cChallenger* const&);
#endif
