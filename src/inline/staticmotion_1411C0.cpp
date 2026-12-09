// Out-of-line copies of the inlines in staticmotion.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "staticmotion.h"
#endif
#include "ai/motion/staticmotion.h"

// Implicit destructor; named from the vtables cRiderHandler constructs and destroys this base with.
INCLUDE_ASM("inline/staticmotion_1411C0", _$_13cStaticMotion);
