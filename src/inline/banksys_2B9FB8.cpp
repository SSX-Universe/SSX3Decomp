// Out-of-line copies of the inlines in banksys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/bankmanager_2B9F88.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "banksys.h"
#endif
#include "sound/banksys.h"

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Bank__8cBankSysi);

INCLUDE_ASM("inline/banksys_2B9FB8", SFX_Patch__8cBankSysi);
