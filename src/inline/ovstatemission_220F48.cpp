// Out-of-line copies of the inlines in ovstatemission.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/ovstatelodge_220EB8.
// The func_ ones each build the next state with no engine and state 0 (unnamed; constructors with no arguments?).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ovstatemission.h"
#endif
#include "fe/ovstatemission.h"

INCLUDE_ASM("inline/ovstatemission_220F48", func_00220F48);

INCLUDE_ASM("inline/ovstatemission_220F48", __27cOVState_BIGCHALLENGE_STARTP9cUIEngine12tOVStateEnum);

INCLUDE_ASM("inline/ovstatemission_220F48", _$_27cOVState_BIGCHALLENGE_START);
#ifdef SKIP_ASM
cOVState_BIGCHALLENGE_START::~cOVState_BIGCHALLENGE_START() {}
#endif

INCLUDE_ASM("inline/ovstatemission_220F48", func_00221040);

INCLUDE_ASM("inline/ovstatemission_220F48", __26cOVState_BIGCHALLENGE_FAILP9cUIEngine12tOVStateEnum);

INCLUDE_ASM("inline/ovstatemission_220F48", _$_26cOVState_BIGCHALLENGE_FAIL);
#ifdef SKIP_ASM
cOVState_BIGCHALLENGE_FAIL::~cOVState_BIGCHALLENGE_FAIL()
{
}
#endif
