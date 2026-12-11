// Out-of-line copies of the inlines in railslidemotion.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "railslidemotion.h"
#endif
#include "ai/motion/railslidemotion.h"

// Implicit destructor; named from the vtables cRiderHandler constructs and destroys this base with.
INCLUDE_ASM("inline/railslidemotion_141040", _$_16cRailslideMotion);

INCLUDE_ASM("inline/railslidemotion_141040", func_001411A0__FPc);
#ifdef SKIP_ASM
// Returns the word at +0x44 of its argument (a member getter; the class is not known).
int func_001411A0(char* self)
{
    return *reinterpret_cast<int*>(self + 0x44);
}
#endif
