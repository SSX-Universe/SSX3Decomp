// Out-of-line copies of the inlines in festate.h (see docs/decomp_workflow.md, "Inline copies"): cFEState's three
// constructors, its destructor, setControllerFilter and setControllerMask.
#include "common.h"
#include "fe/fecustom.h"
#ifdef SKIP_ASM
#pragma implementation "festate.h"
#endif
#include "fe/festate.h"

INCLUDE_ASM("inline/festate_1DD6A8", __8cFEState);

INCLUDE_ASM("inline/festate_1DD6A8", __8cFEStateP9cUIEngine);

INCLUDE_ASM("inline/festate_1DD6A8", __8cFEStateP9cUIEngineP8cUIState);

INCLUDE_ASM("inline/festate_1DD6A8", _$_8cFEState);

INCLUDE_ASM("inline/festate_1DD6A8", setControllerFilter__8cFEStatec);

INCLUDE_ASM("inline/festate_1DD6A8", setControllerMask__8cFEStatecc);
