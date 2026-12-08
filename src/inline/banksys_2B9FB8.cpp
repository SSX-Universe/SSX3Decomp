// Out-of-line copies of the inlines in banksys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/bankmanager_2B9F88.
#include "common.h"
#include "sound/banksys.h"

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Bank__8cBankSysi);
#ifdef SKIP_ASM
// Sets the bank for the current play-options level.
void cBankSys::SFX_Bank(int bank)
{
    mBank[mInst] = bank;
}
#endif

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Patch__8cBankSysi);
#ifdef SKIP_ASM
// Sets the patch for the current play-options level.
void cBankSys::SFX_Patch(int patch)
{
    mPatch[mInst] = patch;
}
#endif
