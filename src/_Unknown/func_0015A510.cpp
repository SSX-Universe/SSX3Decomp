#include "common.h"
#include "be/beintreward.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_0015A510", clear__13cBEUserAwards);
#ifdef SKIP_ASM
void cBEUserAwards::clear()
{
    MEM_fill(this, 0, 0x174);
    iCharBoltID = -1;
}
#endif
