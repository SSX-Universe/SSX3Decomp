// Out-of-line copies of the inlines in beintscore.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintbagt_15C6E8.
#include "common.h"
#include "be/beintscore.h"

INCLUDE_ASM("inline/beintscore_15C738", purgeInterface__17cBEScoreInterface);
#ifdef SKIP_ASM
void cBEScoreInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif
