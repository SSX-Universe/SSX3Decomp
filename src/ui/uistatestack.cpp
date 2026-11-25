#include "common.h"
#include "ui/uistatestack.h"
#include "ui/uistate.h"

INCLUDE_ASM("ui/uistatestack", pop__13cUIStateStacki);
#ifdef SKIP_ASM
// 85%: the two bit-field masks are loaded after the first null test instead of before the loop. See
// docs/problematic_functions.md.
// Marks the top count states for deletion (mode 6, the mode the PSP build also sets when popping) and
// returns the state below them.
cUIState* cUIStateStack::pop(int count)
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    for (int i = 0; i < count; i++) {
        if (state == 0) {
            return state;
        }
        state->setMode(6);
        state->setPendingDelete(true);
        state = static_cast<cUIState*>(state->next());
    }
    return state;
}
#endif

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
#ifdef SKIP_ASM
// Marks every state on the normal stack for deletion (mode 7).
void cUIStateStack::purgeNormalStates()
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    if (state != 0) {
        while (!state->isSentinel()) {
            cUIState* next = static_cast<cUIState*>(state->next());
            state->setMode(7);
            state->setPendingDelete(true);
            state->setEnabled(true);
            state = next;
        }
    }
}
#endif

INCLUDE_ASM("ui/uistatestack", func_0039F8C8);

INCLUDE_ASM("ui/uistatestack", findState__13cUIStateStackUi);
#ifdef SKIP_ASM
// Looks for a state by hash name on the normal stack, then on the explicit one.
cUIState* cUIStateStack::findState(unsigned int hashName)
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    if (state != 0) {
        for (; !state->isSentinel(); state = static_cast<cUIState*>(state->next())) {
            if (state->getHashName() == hashName) {
                return state;
            }
        }
    }
    state = static_cast<cUIState*>(mExplicitStack.first());
    if (state != 0) {
        for (; !state->isSentinel(); state = static_cast<cUIState*>(state->next())) {
            if (state->getHashName() == hashName) {
                return state;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uistatestack", cUIStateStack_getCurrentState);

