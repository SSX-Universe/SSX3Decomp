// Out-of-line copies of the inlines in aifwddiff.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow intersect/intersect_init.
#include "common.h"
#include "intersect/aifwddiff.h"

INCLUDE_ASM("inline/aifwddiff_340970", __10tAIFwdDiff);
#ifdef SKIP_ASM
// Only the vector arrays are constructed.
tAIFwdDiff::tAIFwdDiff()
{
}
#endif
