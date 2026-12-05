#include "common.h"
#include "sound/banksys.h"

INCLUDE_ASM("_Unknown/func_002B9FB8", SFX_Bank__8cBankSysi);
#ifdef SKIP_ASM
// Sets the bank for the current play-options level.
void cBankSys::SFX_Bank(int bank)
{
    mBank[mInst] = bank;
}
#endif
