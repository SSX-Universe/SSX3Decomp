// Out-of-line copies of the inlines in loadscreens.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00243BF0.
#include "common.h"
#include "main/loadscreens.h"

INCLUDE_ASM("inline/loadscreens_243C00", _$_13cFELoadScreen);
#ifdef SKIP_ASM
cFELoadScreen::~cFELoadScreen() {}
#endif
