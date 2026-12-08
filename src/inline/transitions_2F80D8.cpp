// Out-of-line copies of the inlines in transitions.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/transitions_2F8060.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "transitions.h"
#endif
#include "visualfx/transitions.h"

INCLUDE_ASM("inline/transitions_2F80D8", _$_10cWipe_TObj);
#ifdef SKIP_ASM
cWipe_TObj::~cWipe_TObj()
{
}
#endif

INCLUDE_ASM("inline/transitions_2F80D8", _$_12cCircle_TObj);
#ifdef SKIP_ASM
cCircle_TObj::~cCircle_TObj()
{
}
#endif
