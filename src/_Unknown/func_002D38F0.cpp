#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("_Unknown/func_002D38F0", IsFormatted__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFormatted()
{
    return IsFormatted(Device);
}
#endif
