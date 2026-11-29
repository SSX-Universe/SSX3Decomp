#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("_Unknown/func_002D3930", CardChanged__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::CardChanged()
{
    return func_002C53C8(Device);
}
#endif
