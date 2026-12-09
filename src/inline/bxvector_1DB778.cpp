#include "common.h"
#include "bx/bxvector.h"
#include "bx/bxstring.h"
#include "online/lobbyman.h"

INCLUDE_ASM("inline/bxvector_1DB778", _M_insert_aux__t6vector2ZP9cBXStringZt11BXAllocator1ZP9cBXStringPP9cBXStringRCP9cBXString);
#ifdef SKIP_ASM
template void vector<cBXString*, BXAllocator<cBXString*> >::_M_insert_aux(cBXString**, cBXString* const&);
#endif

INCLUDE_ASM("inline/bxvector_1DB778", _M_insert_aux__t6vector2ZPC15cPrivateMessageZt11BXAllocator1ZP9cBXStringPPC15cPrivateMessageRCPC15cPrivateMessage);
#ifdef SKIP_ASM
template void vector<const cPrivateMessage*, BXAllocator<cBXString*> >::_M_insert_aux(const cPrivateMessage**, const cPrivateMessage* const&);
#endif
