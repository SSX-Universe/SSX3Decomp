#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("_Unknown/cPS2MemCard_GetStatus", GetStatus__11cPS2MemCardPUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetStatus(unsigned short* text)
{
    func_002C53E0(Device, text);
}
#endif
