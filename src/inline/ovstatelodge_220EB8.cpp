// Out-of-line copies of the inlines in ovstatelodge.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/festatecareerstats_220E90.
#include "common.h"
#include "fe/ovstatelodge.h"

INCLUDE_ASM("inline/ovstatelodge_220EB8", _$_19cOVState_ENTERLODGE);
#ifdef SKIP_ASM
cOVState_ENTERLODGE::~cOVState_ENTERLODGE()
{
}
#endif
