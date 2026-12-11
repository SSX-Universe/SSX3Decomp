// Out-of-line copies of the inlines in debugfe.h, cAppModule.h (see docs/decomp_workflow.md, "Inline copies").
// cAppModule's inline destructor and out-of-line methods, then cDebugScreen's inline destructor
// (#pragma implementation of fe/debugfe.h; both vtables are next to each other in retail).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "debugfe.h"
#pragma implementation "cAppModule.h"
#endif
#include "fe/debugfe.h"
#include "_Unknown/cAppModule.h"

INCLUDE_ASM("inline/debugfe_1DC900", _$_10cAppModule);

INCLUDE_ASM("inline/debugfe_1DC900", purge__10cAppModule);

INCLUDE_ASM("inline/debugfe_1DC900", gainFocus__10cAppModule);

INCLUDE_ASM("inline/debugfe_1DC900", _$_12cDebugScreen);

INCLUDE_ASM("inline/debugfe_1DC900", func_001DC970__FPc);
#ifdef SKIP_ASM
// Returns the word at +0x18 of its argument (a member getter; the class is not known).
int func_001DC970(char* self)
{
    return *reinterpret_cast<int*>(self + 0x18);
}
#endif

INCLUDE_ASM("inline/debugfe_1DC900", func_001DC978__FPc);
#ifdef SKIP_ASM
// Returns the word at +0x20 of its argument (a member getter; the class is not known).
int func_001DC978(char* self)
{
    return *reinterpret_cast<int*>(self + 0x20);
}
#endif

INCLUDE_ASM("inline/debugfe_1DC900", func_001DC980__FPc);
#ifdef SKIP_ASM
// Copies the word at +0x10 to +0x14.
void func_001DC980(char* self)
{
    *reinterpret_cast<int*>(self + 0x14) = *reinterpret_cast<int*>(self + 0x10);
}
#endif
