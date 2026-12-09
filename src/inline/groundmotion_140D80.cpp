// Out-of-line copies of the inlines in groundmotion.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "groundmotion.h"
#endif
#include "ai/motion/groundmotion.h"

// Implicit destructor; named from the vtables cRiderHandler constructs and destroys this base with.
INCLUDE_ASM("inline/groundmotion_140D80", _$_13cGroundMotion);
