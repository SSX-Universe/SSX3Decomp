// Out-of-line copies of the inlines in uiengine.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/railslidemotion_141040.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uiengine.h"
#endif
#include "ui/uiengine.h"

INCLUDE_ASM("inline/uiengine_1411A8", getAnimBank__9cUIEngine);

INCLUDE_ASM("inline/uiengine_1411A8", func_001411B0__FPc);
#ifdef SKIP_ASM
// Returns the word at +0x0 of its argument (a member getter; the class is not known).
int func_001411B0(char* self)
{
    return *reinterpret_cast<int*>(self + 0x0);
}
#endif

INCLUDE_ASM("inline/uiengine_1411A8", func_001411B8__FPc);
#ifdef SKIP_ASM
// Returns the address of the member at +0x30.
char* func_001411B8(char* self)
{
    return self + 0x30;
}
#endif
