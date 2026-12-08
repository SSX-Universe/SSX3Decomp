// Out-of-line copies of the inlines in uiprogress.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003A6180.
#include "common.h"
#include "ui/uiprogress.h"

INCLUDE_ASM("inline/uiprogress_3A6188", setNumValues__11cUIProgressi);
#ifdef SKIP_ASM
void cUIProgress::setNumValues(int numValues)
{
    mNumValues = numValues;
}
#endif
