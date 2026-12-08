// Out-of-line copies of the inlines in festatelodge.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00220AD0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festatelodge.h"
#endif
#include "fe/festatelodge.h"

// The default constructor (never called).
INCLUDE_ASM("inline/festatelodge_220D38", __13cFEStateLodge);

INCLUDE_ASM("inline/festatelodge_220D38", _$_13cFEStateLodge);
#ifdef SKIP_ASM
cFEStateLodge::~cFEStateLodge()
{
}
#endif
