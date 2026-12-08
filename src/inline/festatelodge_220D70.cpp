// Out-of-line copies of the inlines in festatelodge.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00220D38.
#include "common.h"
#include "fe/festatelodge.h"

INCLUDE_ASM("inline/festatelodge_220D70", _$_13cFEStateLodge);
#ifdef SKIP_ASM
cFEStateLodge::~cFEStateLodge()
{
}
#endif
