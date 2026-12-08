// Out-of-line copies of the inlines in ovstatepause.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00221758.
#include "common.h"
#include "fe/ovstatepause.h"

INCLUDE_ASM("inline/ovstatepause_2217C8", _$_22cOVState_PAUSE_BIGCHAL);
#ifdef SKIP_ASM
cOVState_PAUSE_BIGCHAL::~cOVState_PAUSE_BIGCHAL()
{
}
#endif
