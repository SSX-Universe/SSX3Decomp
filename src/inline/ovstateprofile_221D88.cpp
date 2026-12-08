// Out-of-line copies of the inlines in ovstateprofile.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/ovstatepause_2215F0.
#include "common.h"
#include "fe/ovstateprofile.h"

INCLUDE_ASM("inline/ovstateprofile_221D88", _$_16cOVState_PROFILE);
#ifdef SKIP_ASM
cOVState_PROFILE::~cOVState_PROFILE()
{
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/ovstateprofile_221D88", __16cOVState_PROFILE);
#ifdef SKIP_ASM
cOVState_PROFILE::cOVState_PROFILE() : cFEMemCard(0, 0)
{
}
#endif
