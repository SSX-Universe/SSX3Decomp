// Out-of-line copies of the inlines in beintscore.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_0015C7B0.
#include "common.h"
#include "be/beintscore.h"

INCLUDE_ASM("inline/beintscore_15C7C0", setScoreActive__17cBEScoreInterfaceb);
#ifdef SKIP_ASM
void cBEScoreInterface::setScoreActive(bool value)
{
    instance->bIsActive = value;
}
#endif
