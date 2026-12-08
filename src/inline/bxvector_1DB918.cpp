// Out-of-line copies of the inlines in bxvector.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DB778.
#include "common.h"
#include "bx/bxvector.h"
#include "online/lobbyman.h"

INCLUDE_ASM("inline/bxvector_1DB918", _M_insert_aux__t6vector2ZPC15cPrivateMessageZt11BXAllocator1ZP9cBXStringPPC15cPrivateMessageRCPC15cPrivateMessage);
#ifdef SKIP_ASM
template void vector<const cPrivateMessage*, BXAllocator<cBXString*> >::_M_insert_aux(const cPrivateMessage**, const cPrivateMessage* const&);
#endif
