#include "common.h"
#include "sound/banksys.h"

INCLUDE_ASM("sound/banksys", SFX_Bank__8cBankSysi);

INCLUDE_ASM("sound/banksys", SFX_Patch__8cBankSysi);
#ifdef SKIP_ASM
// Sets the patch for the current play-options level.
void cBankSys::SFX_Patch(int patch)
{
    mPatch[mInst] = patch;
}
#endif

