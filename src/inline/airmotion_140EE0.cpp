// Out-of-line copies of the inlines in airmotion.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "airmotion.h"
#endif
#include "ai/motion/airmotion.h"

// Implicit destructor; named from the vtables cRiderHandler constructs and destroys this base with.
INCLUDE_ASM("inline/airmotion_140EE0", _$_10cAirMotion);
