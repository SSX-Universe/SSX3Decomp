// Out-of-line copies of the inlines in uivector.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003A64F8.
#include "common.h"
#include "ui/uivector.h"

INCLUDE_ASM("inline/uivector_3A6540", getType__9cUIVector);
#ifdef SKIP_ASM
char cUIVector::getType()
{
    return 0x18;
}
#endif
