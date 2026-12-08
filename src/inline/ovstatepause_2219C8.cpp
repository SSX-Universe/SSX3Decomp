// Out-of-line copies of the inlines in ovstatepause.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00221958.
#include "common.h"
#include "fe/ovstatepause.h"

INCLUDE_ASM("inline/ovstatepause_2219C8", _$_20cOVState_PAUSE_SPOKE);
#ifdef SKIP_ASM
cOVState_PAUSE_SPOKE::~cOVState_PAUSE_SPOKE()
{
}
#endif
