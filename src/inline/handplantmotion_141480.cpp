// Out-of-line copies of the inlines in handplantmotion.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00141320.
#include "common.h"
#include "ai/motion/handplantmotion.h"

INCLUDE_ASM("inline/handplantmotion_141480", __16cHandplantMotioni);
#ifdef SKIP_ASM
// The virtual cRider base, the vtable stores and their this-adjustment copies are compiler-made.
cHandplantMotion::cHandplantMotion()
{
}
#endif
