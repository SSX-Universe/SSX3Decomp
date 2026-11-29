#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("util/bxmemcard", __11cPS2MemCard);
#ifdef SKIP_ASM
cPS2MemCard::cPS2MemCard()
{
    Init();
}
#endif

INCLUDE_ASM("util/bxmemcard", _$_11cPS2MemCard);

INCLUDE_ASM("util/bxmemcard", Init__11cPS2MemCard);

