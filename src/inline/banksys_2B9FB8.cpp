// Out-of-line copies of the inlines in banksys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/bankmanager_2B9F88.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "banksys.h"
#endif
#include "sound/banksys.h"
#include "sound/sndplayopts.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Bank__8cBankSysi);

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Patch__8cBankSysi);

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Begin__8cBankSys);

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Begin__8cBankSysi);

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Begin__8cBankSysii);

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Play2D__8cBankSysii);

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Play2DVol__8cBankSysiii);
