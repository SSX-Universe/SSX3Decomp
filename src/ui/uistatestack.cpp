#include "common.h"
#include "ui/uistatestack.h"
#include "ui/uistate.h"

INCLUDE_ASM("ui/uistatestack", pop__13cUIStateStacki);

INCLUDE_ASM("ui/uistatestack", func_0039F200);

INCLUDE_ASM("ui/uistatestack", pushExplicit__13cUIStateStackP8cUIState);
#ifdef SKIP_ASM
void cUIStateStack::pushExplicit(cUIState* state)
{
    state->setEnabled(true);
    state->setExplicit(true);
    state->onCreateScreen();
    mExplicitStack.addToEnd(state);
}
#endif

INCLUDE_ASM("ui/uistatestack", func_0039F290);

INCLUDE_ASM("ui/uistatestack", cUIStateStack_pushSpecial);

INCLUDE_ASM("ui/uistatestack", func_0039F400);

INCLUDE_ASM("ui/uistatestack", pushCheck__13cUIStateStackP8cUIState);

INCLUDE_ASM("ui/uistatestack", func_0039F600);

INCLUDE_ASM("ui/uistatestack", func_0039F698);

INCLUDE_ASM("ui/uistatestack", func_0039F718);

INCLUDE_ASM("ui/uistatestack", func_0039F7B8);

INCLUDE_ASM("ui/uistatestack", purgeNormalStates__13cUIStateStack);

INCLUDE_ASM("ui/uistatestack", func_0039F8C8);

INCLUDE_ASM("ui/uistatestack", findState__13cUIStateStackUi);

INCLUDE_ASM("ui/uistatestack", cUIStateStack_getCurrentState);

