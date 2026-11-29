#include "common.h"
#include "bx/memman.h"
#include "sound/banksys.h"

// The one bank system (set by its constructor).
extern cBankSys* D_004A3664;

INCLUDE_ASM("_Unknown/cBankSys_ctor", __8cBankSysii14eSOUNDDEF_MODE);

#ifdef SKIP_ASM
cBankSys::cBankSys(int maxBanks, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode)
{
    D_004A3664 = this;
    mBank = new ("mBank", 0, 0) int[4];
    mPatch = new ("mPath", 0, 0) int[4];
}
#endif
