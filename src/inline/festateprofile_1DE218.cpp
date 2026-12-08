// Out-of-line copies of the inlines in festateprofile.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/festateprofileselect_1DE1B8.
#include "common.h"
#include "fe/festateprofile.h"

INCLUDE_ASM("inline/festateprofile_1DE218", _$_19cFEStateProfileLoad);
#ifdef SKIP_ASM
cFEStateProfileLoad::~cFEStateProfileLoad()
{
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/festateprofile_1DE218", __19cFEStateProfileLoad);
#ifdef SKIP_ASM
cFEStateProfileLoad::cFEStateProfileLoad() : cFEMemCard(0, 0)
{
}
#endif

INCLUDE_ASM("inline/festateprofile_1DE218", func_001DE280);
