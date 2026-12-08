// Out-of-line copies of the inlines in worldinttypes.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00340A08.
#include "common.h"
#include "intersect/worldinttypes.h"

INCLUDE_ASM("inline/worldinttypes_340A10", GetIdealParam__C10cWorldLine);
#ifdef SKIP_ASM
float cWorldLine::GetIdealParam() const
{
    return idealParam;
}
#endif
