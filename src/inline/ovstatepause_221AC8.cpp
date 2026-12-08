// Out-of-line copies of the inlines in ovstatepause.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00221A58.
#include "common.h"
#include "fe/ovstatepause.h"

INCLUDE_ASM("inline/ovstatepause_221AC8", _$_24cOVState_PAUSE_QUICKPLAY);
#ifdef SKIP_ASM
cOVState_PAUSE_QUICKPLAY::~cOVState_PAUSE_QUICKPLAY()
{
}
#endif
