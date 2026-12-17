// Out-of-line copies of the inlines in festatenetbase.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festatenetbase.h"
#endif
#include "fe/festatenetbase.h"

INCLUDE_ASM("inline/festatenetbase_1DE7B0", __11cFEStateNet);
#ifdef SKIP_ASM
cFEStateNet::cFEStateNet()
    : cUIState(0, 0), GainedFocus(0), IgnoreInput(0), KeyboardPopup(0), KeyboardTarget(0), ConnectionLostShown(0), Unknown6B0(0),
      LockedMessage(0), Unknown6BC(2), SelectedPlayer(" ")
{
}
#endif

INCLUDE_ASM("inline/festatenetbase_1DE7B0", onInputBegin__11cFEStateNetP8cUIInput);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", setupHelp__11cFEStateNetP8cUIState);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", needsBuddyConnection__11cFEStateNet);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", getFEPath__11cFEStateNet);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", fePathIsOnline__11cFEStateNet);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", func_001DE890__11cFEStateNet);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", setPlayerOptionsShown__11cFEStateNeti);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", canProcessEvents__11cFEStateNet);

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetbase_1DE7B0", __13cFEBlankPopup);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", needsBuddyConnection__13cFEBlankPopup);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", updateSkip__13cFEBlankPopup);

INCLUDE_ASM("inline/festatenetbase_1DE7B0", _$_13cFEBlankPopup);
