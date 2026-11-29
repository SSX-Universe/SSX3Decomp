#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("util/bxmemcard", __11cPS2MemCard);
#ifdef SKIP_ASM
cPS2MemCard::cPS2MemCard()
{
    func_002C4050();
}
#endif

INCLUDE_ASM("util/bxmemcard", func_002C3FE0);

INCLUDE_ASM("util/bxmemcard", func_002C4050__11cPS2MemCard);

