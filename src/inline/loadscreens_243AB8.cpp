// Out-of-line copies of the inlines in loadscreens.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cPreStartScreen_load.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "loadscreens.h"
#endif
#include "main/loadscreens.h"

INCLUDE_ASM("inline/loadscreens_243AB8", __15cInitLoadScreen);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in main/loadscreens.h (#pragma implementation).
#endif

// Unnamed inlines (no PSP copies; see docs/unnamed_symbols.md).
INCLUDE_ASM("inline/loadscreens_243AB8", func_00243AD8__15cInitLoadScreen);

INCLUDE_ASM("inline/loadscreens_243AB8", _$_11cLoadScreen);
#ifdef SKIP_ASM
// The out-of-line copy of the inline destructor of cLoadScreen in main/loadscreens.h (#pragma implementation).
#endif

INCLUDE_ASM("inline/loadscreens_243AB8", __11cLoadScreen);
#ifdef SKIP_ASM
// The out-of-line copy of the inline constructor of cLoadScreen in main/loadscreens.h (#pragma implementation).
#endif

INCLUDE_ASM("inline/loadscreens_243AB8", _$_12cStartScreen);
#ifdef SKIP_ASM
cStartScreen::~cStartScreen()
{
}
#endif

INCLUDE_ASM("inline/loadscreens_243AB8", _$_15cGameLoadScreen);
#ifdef SKIP_ASM
// The out-of-line copy of the implicit destructor of cGameLoadScreen in main/loadscreens.h (#pragma implementation).
#endif

INCLUDE_ASM("inline/loadscreens_243AB8", __15cGameLoadScreen);
#ifdef SKIP_ASM
// The out-of-line copy of the inline constructor of cGameLoadScreen in main/loadscreens.h (#pragma implementation).
#endif

INCLUDE_RODATA("inline/loadscreens_243AB8", _vt$11cLoadScreen);

INCLUDE_ASM("inline/loadscreens_243AB8", func_00243BF0__15cGameLoadScreeni);

INCLUDE_ASM("inline/loadscreens_243AB8", _$_13cFELoadScreen);
#ifdef SKIP_ASM
cFELoadScreen::~cFELoadScreen() {}
#endif

INCLUDE_ASM("inline/loadscreens_243AB8", __13cFELoadScreen);
#ifdef SKIP_ASM
// The out-of-line copy of the inline constructor of cFELoadScreen in main/loadscreens.h (#pragma implementation).
#endif

INCLUDE_ASM("inline/loadscreens_243AB8", func_00243C70__13cFELoadScreeni);
