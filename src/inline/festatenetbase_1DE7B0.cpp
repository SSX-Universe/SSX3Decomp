// Out-of-line copies of the inlines in festatenetbase.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festatenetbase.h"
#endif
#include "fe/festatenetbase.h"

INCLUDE_ASM("inline/festatenetbase_1DE7B0", __11cFEStateNet);
#ifdef SKIP_ASM
cFEStateNet::cFEStateNet()
    : cUIState(0, 0), Unknown48(0), Unknown58(0), Unknown69C(0), Unknown6A4(0), Unknown6AC(0), Unknown6B0(0),
      Unknown6B8(0), Unknown6BC(2), Unknown6C0(" ")
{
}
#endif

INCLUDE_ASM("inline/festatenetbase_1DE7B0", onInputBegin__11cFEStateNetP8cUIInput);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", setupHelp__11cFEStateNetP8cUIState);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", func_001DE870__11cFEStateNet);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", getFEPath__11cFEStateNet);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", fePathIsOnline__11cFEStateNet);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", func_001DE890__11cFEStateNet);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", setPlayerOptionsShown__11cFEStateNeti);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", canProcessEvents__11cFEStateNet);

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetbase_1DE7B0", __24cUnknownFEStateNet46B6F8);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", func_001DE870__24cUnknownFEStateNet46B6F8);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", updateSkip__24cUnknownFEStateNet46B6F8);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", _$_24cUnknownFEStateNet46B6F8);
