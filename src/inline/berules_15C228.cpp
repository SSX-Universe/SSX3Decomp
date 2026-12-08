// Out-of-line copies of the inlines in berules.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_0015C210.
#include "common.h"
#include "be/berules.h"
#include "realmem.h"

INCLUDE_ASM("inline/berules_15C228", reset__8cBERules);
#ifdef SKIP_ASM
void cBERules::reset()
{
    MEM_fill(&mRules, 0, sizeof(mRules));
}
#endif
