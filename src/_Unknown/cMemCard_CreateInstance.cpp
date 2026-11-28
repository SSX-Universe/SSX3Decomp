#include "common.h"
#include "bx/memman.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("_Unknown/cMemCard_CreateInstance", CreateInstance__8cMemCard);
#ifdef SKIP_ASM
cMemCard* cMemCard::CreateInstance()
{
    return new ("cPS2MemCard", 0x100, 0) cPS2MemCard;
}
#endif
