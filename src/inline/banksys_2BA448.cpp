// Out-of-line copies of the inlines in banksys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002BA208.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "banksys.h"
#endif
#include "sound/banksys.h"

// cBankSys::SFX_Begin(int bank, int patch) (task 9483).
INCLUDE_ASM("inline/banksys_2BA448", func_002BA448);
