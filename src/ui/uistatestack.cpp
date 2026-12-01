#include "common.h"
#include "ui/uistatestack.h"
#include "ui/uistate.h"

INCLUDE_ASM("ui/uistatestack", _$_13cUIStateStack);
#ifdef SKIP_ASM
cUIStateStack::~cUIStateStack()
{
    destroyStates();
}
#endif

INCLUDE_ASM("ui/uistatestack", enableState__13cUIStateStackc);
#ifdef SKIP_ASM
bool cUIStateStack::enableState(char mode)
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    if (state) {
        do {
            if (state->getMode() == mode && !state->isExplicit()) {
                state->setVisible(true);
                state->setEnabled(true);
                state->setMode(2);
                state->setFirstTime(true);
                return true;
            }
            state = static_cast<cUIState*>(state->next());
        } while (!state->isSentinel());
    }
    return false;
}
#endif

INCLUDE_ASM("ui/uistatestack", checkForState__13cUIStateStackc);
#ifdef SKIP_ASM
bool cUIStateStack::checkForState(char mode)
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    if (state) {
        do {
            if (state->getMode() == mode && !state->isExplicit()) {
                return true;
            }
            state = static_cast<cUIState*>(state->next());
        } while (!state->isSentinel());
    }
    return false;
}
#endif

INCLUDE_ASM("ui/uistatestack", render2D__13cUIStateStack);
#ifdef SKIP_ASM
// Draws the visible states, then the visible explicit ones.
void cUIStateStack::render2D()
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    if (state) {
        do {
            if (state->isVisible()) {
                state->onRender2D();
            }
            state = static_cast<cUIState*>(state->next());
        } while (!state->isSentinel());
    }
    state = static_cast<cUIState*>(mExplicitStack.first());
    if (state) {
        do {
            if (state->isVisible()) {
                state->onRender2D();
            }
            state = static_cast<cUIState*>(state->next());
        } while (!state->isSentinel());
    }
}
#endif

INCLUDE_ASM("ui/uistatestack", render3D__13cUIStateStack);
#ifdef SKIP_ASM
void cUIStateStack::render3D() {}
#endif

INCLUDE_ASM("ui/uistatestack", updateLoop__13cUIStateStack);

INCLUDE_ASM("ui/uistatestack", update__13cUIStateStack);
#ifdef SKIP_ASM
// Runs the stack's update (again if it asks), then updates the explicit states and every state's screens.
void cUIStateStack::update()
{
    if (updateLoop()) {
        updateLoop();
    }
    cUIState* state = static_cast<cUIState*>(mExplicitStack.first());
    if (state) {
        do {
            if (state->isEnabled()) {
                state->onUpdate();
            }
            state->updateScreens();
            state = static_cast<cUIState*>(state->next());
        } while (!state->isSentinel());
    }
}
#endif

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

INCLUDE_ASM("ui/uistatestack", func_0039F200__13cUIStateStackP8cUIState);
#ifdef SKIP_ASM
// Suspends (mode 6, marked for deletion) an enabled state that is in mode 5.
void cUIStateStack::func_0039F200(cUIState* state)
{
    if (state->isEnabled() && state->getMode() == 5) {
        state->setMode(6);
        state->setPendingDelete(true);
    }
}
#endif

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

INCLUDE_ASM("ui/uistatestack", pushPopup__13cUIStateStackP8cUIState);
#ifdef SKIP_ASM
// Pushes a popup. The state it covers (its parent, else the top state) is disabled.
void cUIStateStack::pushPopup(cUIState* state)
{
    cUIState* parent = state->mpParentState;
    if (parent != 0) {
        parent->setEnabled(false);
        parent->incrementPopup();
    } else {
        cUIState* top = static_cast<cUIState*>(mStack.first());
        if (top != 0) {
            top->setEnabled(false);
            top->incrementPopup();
        }
    }
    state->setPopup(true);
    state->setEnabled(true);
    mStack.addToFront(state);
}
#endif

INCLUDE_ASM("ui/uistatestack", pushSpecial__13cUIStateStackP8cUIStatebT2);
#ifdef SKIP_ASM
// Pushes a state over the current one, closing (mode 7) a current state in mode 5. With nothing current, the
// new state starts enabled in mode 2.
void cUIStateStack::pushSpecial(cUIState* state, bool enabled, bool pendingDelete)
{
    cUIState* current = getCurrentState();
    if (current != 0) {
        if (current->isEnabled() && current->getMode() == 5) {
            current->setMode(7);
            current->setPendingDelete(pendingDelete);
        }
    } else {
        state->setMode(2);
        enabled = true;
    }
    mStack.addToFront(state);
    state->setEnabled(enabled);
}
#endif

INCLUDE_ASM("ui/uistatestack", push__13cUIStateStackP8cUIState);
#ifdef SKIP_ASM
// Pushes a state. If the top state can be covered it is suspended (mode 6) and the new state starts in
// mode 1 disabled, otherwise in mode 2 enabled.
void cUIStateStack::push(cUIState* state)
{
    bool covered = false;
    cUIState* top = static_cast<cUIState*>(mStack.first());
    if (top != 0) {
        if (top->isEnabled() && !top->isExplicit()) {
            int mode = top->getMode();
            if (mode < 6) {
                top->setMode(6);
                top->setPendingDelete(true);
                covered = true;
            }
        }
    }
    if (covered) {
        state->setMode(1);
        state->setEnabled(false);
    } else {
        state->setMode(2);
        state->setEnabled(true);
    }
    mStack.addToFront(state);
}
#endif

INCLUDE_ASM("ui/uistatestack", pushCheck__13cUIStateStackP8cUIState);
#ifdef SKIP_ASM
// Pushes a state. Popups on top are closed (mode 7) first; if the state under them can be covered it is
// suspended (mode 6) and the new state starts in mode 1 disabled, otherwise in mode 2 enabled.
void cUIStateStack::pushCheck(cUIState* state)
{
    bool covered = false;
    bool hadPopups = false;
    cUIState* top = static_cast<cUIState*>(mStack.first());
    if (top != 0) {
        if (top->isPopup()) {
            do {
                if (top->getMode() < 6) {
                    top->setMode(7);
                    top->setPendingDelete(true);
                }
                top->setPushCheck(true);
                top = static_cast<cUIState*>(top->next());
                hadPopups = true;
            } while (top->isPopup());
        }
        if (hadPopups || top->isEnabled()) {
            if (!top->isExplicit()) {
                int mode = top->getMode();
                if (mode < 6) {
                    covered = true;
                    top->setMode(6);
                    top->setPendingDelete(true);
                }
            }
        }
    }
    if (covered) {
        state->setMode(1);
        state->setEnabled(false);
    } else {
        state->setMode(2);
        state->setEnabled(true);
    }
    mStack.addToFront(state);
}
#endif

INCLUDE_ASM("ui/uistatestack", popToFloor__13cUIStateStack);
#ifdef SKIP_ASM
// Closes (mode 7) the popups on top, down to one that is a pop floor; returns the state it stops at.
cUIState* cUIStateStack::popToFloor()
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    if (state != 0) {
        while (state->isPopup() && !state->isPopFloor()) {
            if (state->getMode() < 6) {
                state->setMode(7);
                state->setPendingDelete(true);
            }
            state = static_cast<cUIState*>(state->next());
        }
        return state;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uistatestack", func_0039F698__13cUIStateStack);
#ifdef SKIP_ASM
// Closes (mode 7) the popups on top; returns the first state under them.
cUIState* cUIStateStack::func_0039F698()
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    if (state != 0) {
        while (state->isPopup()) {
            if (state->getMode() < 6) {
                state->setMode(7);
                state->setPendingDelete(true);
            }
            state = static_cast<cUIState*>(state->next());
        }
        return state;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uistatestack", popToStateInclusive__13cUIStateStack);
#ifdef SKIP_ASM
// Closes (mode 7) the popups on top and the first state under them; returns the state below that.
cUIState* cUIStateStack::popToStateInclusive()
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    if (state != 0) {
        while (state->isPopup()) {
            if (state->getMode() < 6) {
                state->setMode(7);
                state->setPendingDelete(true);
            }
            state = static_cast<cUIState*>(state->next());
        }
        if (state->getMode() < 6) {
            state->setMode(7);
            state->setPendingDelete(true);
        }
        return static_cast<cUIState*>(state->next());
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uistatestack", setVisibleToChain__13cUIStateStackP8cUIStatebT2);
#ifdef SKIP_ASM
// 99.71%: retail keeps the loop's bit-field mask in another register. See docs/problematic_functions.md.
// Shows or hides state and the states under it that have a parent; with includeLast, the one the walk stops
// at too. States marked for deletion (mode 6 and up) are left alone.
void cUIStateStack::setVisibleToChain(cUIState* state, bool visible, bool includeLast)
{
    if (state) {
        while (state->mpParentState) {
            if (state->getMode() < 6) {
                state->setVisible(visible);
            }
            state = static_cast<cUIState*>(state->next());
        }
        if (includeLast) {
            if (state->getMode() < 6) {
                state->setVisible(visible);
            }
        }
    }
}
#endif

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

INCLUDE_ASM("ui/uistatestack", destroyStates__13cUIStateStack);
#ifdef SKIP_ASM
// Destroys every state on both stacks that isn't marked explicit.
void cUIStateStack::destroyStates()
{
    cUIState* state;
    state = static_cast<cUIState*>(mStack.first());
    if (state != 0) {
        while (!state->isSentinel()) {
            cUIState* next = static_cast<cUIState*>(state->next());
            if (!state->isExplicit()) {
                state->onDestroyScreen();
                delete state;
            }
            state = next;
        }
    }
    state = static_cast<cUIState*>(mExplicitStack.first());
    if (state != 0) {
        while (!state->isSentinel()) {
            cUIState* next = static_cast<cUIState*>(state->next());
            if (!state->isExplicit()) {
                state->onDestroyScreen();
                delete state;
            }
            state = next;
        }
    }
}
#endif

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

INCLUDE_ASM("ui/uistatestack", getCurrentState__13cUIStateStack);
#ifdef SKIP_ASM
// The topmost enabled state on the normal stack, or 0.
cUIState* cUIStateStack::getCurrentState()
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    if (state != 0) {
        for (; !state->isSentinel(); state = static_cast<cUIState*>(state->next())) {
            if (state->isEnabled()) {
                return state;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uistatestack", func_0039FAE8__13cUIStateStack);
#ifdef SKIP_ASM
cUIState* cUIStateStack::func_0039FAE8()
{
    return static_cast<cUIState*>(mStack.first());
}
#endif

