#include "common.h"
#include "sound/banksys.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("_Unknown/func_002BA208", func_002BA208__8cBankSysi);
#ifdef SKIP_ASM
// Opens a level of play options and sets its bank (devvy: cBankSys::SFX_Begin1).
void cBankSys::func_002BA208(int bank)
{
    OPTS_Open();
    mBank[mInst] = bank;
}
#endif
