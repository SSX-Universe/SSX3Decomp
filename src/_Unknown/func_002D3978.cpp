#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("_Unknown/func_002D3978", GetMaxDevices__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetMaxDevices()
{
    return 2;
}
#endif
