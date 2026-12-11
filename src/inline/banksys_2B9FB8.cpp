// Out-of-line copies of the inlines in banksys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/bankmanager_2B9F88.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "banksys.h"
#endif
#include "sound/banksys.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Bank__8cBankSysi);

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Patch__8cBankSysi);

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Begin__8cBankSys);
#ifdef SKIP_ASM
// Opens a level of play options for a sound (devvy: cBankSys::SFX_Begin; no source name for the overload).
void cBankSys::SFX_Begin()
{
    OPTS_Open();
}
#endif

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Begin__8cBankSysi);
#ifdef SKIP_ASM
// Opens a level of play options and sets its bank (devvy: cBankSys::SFX_Begin1).
void cBankSys::SFX_Begin(int bank)
{
    OPTS_Open();
    mBank[mInst] = bank;
}
#endif
