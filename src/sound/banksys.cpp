#include "common.h"
#include "bx/memman.h"
#include "sound/banksys.h"

// The one bank system (set by its constructor).
extern cBankSys* D_004A3664;

INCLUDE_ASM("sound/banksys", __8cBankSysii14eSOUNDDEF_MODE);

#ifdef SKIP_ASM
cBankSys::cBankSys(int maxBanks, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode)
{
    D_004A3664 = this;
    mBank = new ("mBank", 0, 0) int[4];
    mPatch = new ("mPath", 0, 0) int[4];
}
#endif

// The one bank system (set by its constructor, cleared here).
extern cBankSys* D_004A3664;

INCLUDE_ASM("sound/banksys", _$_8cBankSys);
#ifdef SKIP_ASM
cBankSys::~cBankSys()
{
    delete[] mBank;
    delete[] mPatch;
    D_004A3664 = 0;
}
#endif

INCLUDE_ASM("sound/banksys", Play2DCallback__8cBankSysP16cMonitorInstance);
