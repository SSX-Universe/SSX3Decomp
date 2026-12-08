// Out-of-line copies of the inlines in festatelegal.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DE990.
#include "common.h"
#include "fe/festatelegal.h"

INCLUDE_ASM("inline/festatelegal_1DE9C8", _$_13cFEStateLegal);
#ifdef SKIP_ASM
cFEStateLegal::~cFEStateLegal()
{
}
#endif

INCLUDE_ASM("inline/festatelegal_1DE9C8", onGainTransition__13cFEStateLegalb);
#ifdef SKIP_ASM
bool cFEStateLegal::onGainTransition(bool gained)
{
    return true;
}
#endif
