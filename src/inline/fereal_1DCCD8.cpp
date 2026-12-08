// Out-of-line copies of the inlines in fereal.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DCCC8.
#include "common.h"
#include "fe/fereal.h"

INCLUDE_ASM("inline/fereal_1DCCD8", getConnMan__7cRealFE);
#ifdef SKIP_ASM
tUnknownConnMan* cRealFE::getConnMan()
{
    return &ConnMan;
}
#endif

INCLUDE_ASM("inline/fereal_1DCCD8", getGameConnMan__7cRealFE);
#ifdef SKIP_ASM
cGameConnMan* cRealFE::getGameConnMan()
{
    return &GameConnMan;
}
#endif
