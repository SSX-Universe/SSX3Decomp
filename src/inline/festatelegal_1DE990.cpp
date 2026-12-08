// Out-of-line copies of the inlines in festatelegal.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/festatememcard_1DE940.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festatelegal.h"
#endif
#include "fe/festatelegal.h"

// The default constructor (never called).
INCLUDE_ASM("inline/festatelegal_1DE990", __13cFEStateLegal);

INCLUDE_ASM("inline/festatelegal_1DE990", _$_13cFEStateLegal);
#ifdef SKIP_ASM
cFEStateLegal::~cFEStateLegal()
{
}
#endif

INCLUDE_ASM("inline/festatelegal_1DE990", onGainTransition__13cFEStateLegalb);
#ifdef SKIP_ASM
bool cFEStateLegal::onGainTransition(bool gained)
{
    return true;
}
#endif
