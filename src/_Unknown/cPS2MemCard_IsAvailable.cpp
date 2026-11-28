#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("_Unknown/cPS2MemCard_IsAvailable", IsInvalid__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsInvalid()
{
    return IsInvalid(Device);
}
#endif
