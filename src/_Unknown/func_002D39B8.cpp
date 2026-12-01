#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("_Unknown/func_002D39B8", GetLastError__11cPS2MemCard);

#ifdef SKIP_ASM
int cPS2MemCard::GetLastError()
{
    return func_002C51D0(Device);
}
#endif
