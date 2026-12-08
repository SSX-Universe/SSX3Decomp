// Out-of-line copies of the inlines in ovstatemap.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/ovstates_221138.
// The func_ ones each build the next state with no engine and state 0 (unnamed; constructors with no arguments?).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ovstatemap.h"
#endif
#include "fe/ovstatemap.h"

INCLUDE_ASM("inline/ovstatemap_2211C8", func_002211C8);

INCLUDE_ASM("inline/ovstatemap_2211C8", __18cOVState_TRANSPORTP9cUIEngine12tOVStateEnum);

INCLUDE_ASM("inline/ovstatemap_2211C8", _$_18cOVState_TRANSPORT);
#ifdef SKIP_ASM
cOVState_TRANSPORT::~cOVState_TRANSPORT()
{
}
#endif
