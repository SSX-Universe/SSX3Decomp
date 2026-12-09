// Out-of-line copies of the inlines in spincontrol.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "spincontrol.h"
#endif
#include "ai/control/spincontrol.h"

// Implicit destructor; named from the vtables cRiderHandler constructs and destroys this base with.
INCLUDE_ASM("inline/spincontrol_141CA8", _$_12cSpinControl);
