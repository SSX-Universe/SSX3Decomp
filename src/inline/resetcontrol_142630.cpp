// Out-of-line copies of the inlines in resetcontrol.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "resetcontrol.h"
#endif
#include "ai/control/resetcontrol.h"

// Implicit destructor; named from the vtables cRiderHandler constructs and destroys this base with.
INCLUDE_ASM("inline/resetcontrol_142630", _$_13cResetControl);
