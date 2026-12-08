// Out-of-line copies of the inlines in ovstatereplay.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00221FC8.
#include "common.h"
#include "fe/ovstatereplay.h"

INCLUDE_ASM("inline/ovstatereplay_222030", _$_19cOVState_SAVEREPLAY);
#ifdef SKIP_ASM
cOVState_SAVEREPLAY::~cOVState_SAVEREPLAY()
{
}
#endif
