// Out-of-line copies of the inlines in ovstatepause.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00221BC8.
#include "common.h"
#include "fe/ovstatepause.h"

INCLUDE_ASM("inline/ovstatepause_221BF0", _$_22cOVState_PAUSE_OPTIONS);
#ifdef SKIP_ASM
cOVState_PAUSE_OPTIONS::~cOVState_PAUSE_OPTIONS()
{
}
#endif
