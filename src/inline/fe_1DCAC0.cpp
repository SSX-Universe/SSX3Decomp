// Out-of-line copies of the inlines in fe.h, lobbyman.h (see docs/decomp_workflow.md, "Inline copies").
// Out-of-line copies of the inlines in fe/fe.h (see docs/decomp_workflow.md, "Inline copies"): tUnknownFECamera's
// implicit destructor, then cPrivateMessage's destructor (defined here), then cFE's accessors. In retail they
// follow inline/font_1DC9D0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe.h"
#pragma implementation "lobbyman.h"
#endif
#include "fe/fe.h"
#include "online/lobbyman.h"

INCLUDE_ASM("inline/fe_1DCAC0", _$_16tUnknownFECamera);

INCLUDE_ASM("inline/fe_1DCAC0", _$_15cPrivateMessage);

// Out-of-line copies of the inlines in fe/fe.h (#pragma implementation).
INCLUDE_ASM("inline/fe_1DCAC0", getCamera__C3cFE);

INCLUDE_ASM("inline/fe_1DCAC0", getCamera__3cFE);

INCLUDE_ASM("inline/fe_1DCAC0", getHuman__C3cFEi);

INCLUDE_ASM("inline/fe_1DCAC0", getHuman__3cFEi);

INCLUDE_ASM("inline/fe_1DCAC0", getRiderManager__C3cFE);

INCLUDE_ASM("inline/fe_1DCAC0", getRiderManager__3cFE);

INCLUDE_ASM("inline/fe_1DCAC0", getBoltFileManager__C3cFE);

INCLUDE_ASM("inline/fe_1DCAC0", getBoltFileManager__3cFE);

INCLUDE_ASM("inline/fe_1DCAC0", getUI__3cFE);
