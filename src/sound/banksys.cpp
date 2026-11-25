#include "common.h"
#include "sound/banksys.h"

INCLUDE_ASM("sound/banksys", SFX_Bank__8cBankSysi);
#ifdef SKIP_ASM
// Sets the bank for the current play-options level.
void cBankSys::SFX_Bank(int bank)
{
    mBank[mInst] = bank;
}
#endif

INCLUDE_ASM("sound/banksys", SFX_Patch__8cBankSysi);
#ifdef SKIP_ASM
// Sets the patch for the current play-options level.
void cBankSys::SFX_Patch(int patch)
{
    mPatch[mInst] = patch;
}
#endif

