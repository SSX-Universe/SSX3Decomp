// Out-of-line copies of the inlines in ovstatepause.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00221CE0.
#include "common.h"
#include "fe/ovstatepause.h"

INCLUDE_ASM("inline/ovstatepause_221D58", _$_27cOVState_PAUSE_ONLINE_ERROR);
#ifdef SKIP_ASM
cOVState_PAUSE_ONLINE_ERROR::~cOVState_PAUSE_ONLINE_ERROR()
{
}
#endif
