// Out-of-line copies of the inlines in lensfx.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002F7BC8.
#include "common.h"
#include "visualfx/lensfx.h"

INCLUDE_ASM("inline/lensfx_2F7BD0", SetNumViews__10cLensFxMani);
#ifdef SKIP_ASM
void cLensFxMan::SetNumViews(int numViews)
{
    mNumViews = numViews;
}
#endif

INCLUDE_ASM("inline/lensfx_2F7BD0", Lock__10cLensFxManb);
#ifdef SKIP_ASM
void cLensFxMan::Lock(bool lock)
{
    mbLocked = lock;
}
#endif
