#include "common.h"
#include "sound/banksys.h"

INCLUDE_ASM("_Unknown/func_002B9FD8", SFX_Patch__8cBankSysi);
#ifdef SKIP_ASM
// Sets the patch for the current play-options level.
void cBankSys::SFX_Patch(int patch)
{
    mPatch[mInst] = patch;
}
#endif
