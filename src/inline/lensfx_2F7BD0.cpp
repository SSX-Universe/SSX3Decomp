// Out-of-line copies of the inlines in lensfx.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/punchfx_2F7BA0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "lensfx.h"
#endif
#include "visualfx/lensfx.h"

INCLUDE_ASM("inline/lensfx_2F7BD0", SetNumViews__10cLensFxMani);

INCLUDE_ASM("inline/lensfx_2F7BD0", Lock__10cLensFxManb);
