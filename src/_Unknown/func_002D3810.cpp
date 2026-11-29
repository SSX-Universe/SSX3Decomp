#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("_Unknown/func_002D3810", IsAvailable__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsAvailable()
{
    return IsAvailable(Device);
}
#endif
