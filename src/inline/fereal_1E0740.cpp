// Out-of-line copies of the inlines in fereal.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fereal.h"
#endif
#include "fe/fereal.h"

INCLUDE_ASM("inline/fereal_1E0740", _$_10cFEUISound);

// Slot 3 of the vtable at _vt$10cFEUISound; does nothing.
INCLUDE_ASM("inline/fereal_1E0740", soundInitialize__10cFEUISound);

// Slot 4 of the vtable at _vt$10cFEUISound; does nothing.
INCLUDE_ASM("inline/fereal_1E0740", soundShutdown__10cFEUISound);
