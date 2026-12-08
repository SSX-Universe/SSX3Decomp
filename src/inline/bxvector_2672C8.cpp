// Out-of-line copies of the inlines in bxvector.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00267128.
#include "common.h"
#include "bx/bxvector.h"
// A received challenge (July 17 name; allocation tag "cChallenger", 0x40 bytes). Only the name is needed here.
class cChallenger;

INCLUDE_ASM("inline/bxvector_2672C8", _M_insert_aux__t6vector2ZPC11cChallengerZt11BXAllocator1ZP11cChallengerPPC11cChallengerRCPC11cChallenger);
#ifdef SKIP_ASM
template void vector<const cChallenger*, BXAllocator<cChallenger*> >::_M_insert_aux(const cChallenger**, const cChallenger* const&);
#endif
