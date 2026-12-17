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
                state->setMode(cUIState::kPENDINGCREATE);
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
#ifdef SKIP_ASM
// Steps every enabled state through its mode: 2 creates its screen, 4 runs the gain transition, 3 gives it
// focus, 5 updates it, 6 runs the lose transition and 7 destroys it. Returns true when a state was destroyed
// and none was created, so the caller runs the loop again.
bool cUIStateStack::updateLoop()
{
    bool ondestroy = false;
    bool oncreate = false;
    cUIState* pState = static_cast<cUIState*>(mStack.first());
    if (pState) {
        while (!pState->isSentinel()) {
            cUIState* pNextState = static_cast<cUIState*>(pState->next());
            if (pState->isEnabled()) {
                char mode = pState->getMode();
                switch (mode) {
                case 2:
                    oncreate = true;
                    pState->onCreateScreen();
                    pState->setMode(cUIState::kGAINTRANSITION);
                    pState->updateScreens();
                    if (pState->isPopup()) {
                        cUIState* pParentState = pState->mpParentState;
                        if (pParentState) {
                            setVisibleToChain(pParentState, true, true);
                            pParentState->onPopupEvent(pState, 0x15);
                        }
                    }
                    // fall through
                case 4:
                    if (pState->onGainTransition(pState->isFirstTime())) {
                        pState->setMode(cUIState::kGAINFOCUS);
                    }
                    pState->setFirstTime(false);
                    pState->updateScreens();
                    break;
                case 3:
                    if (pState->isFirstTime()) {
                        pState->onGainTransition(true);
                        pState->setFirstTime(false);
                    }
                    pState->onGainFocus(0);
                    pState->setMode(cUIState::kUPDATE);
                    pState->updateScreens();
                    break;
                case 5:
                    pState->onUpdate();
                    pState->updateScreens();
                    break;
                case 6:
                    if (pState->onLoseTransition()) {
                        pState->setMode(cUIState::kLOSEFOCUS);
                    }
                    pState->setFirstTime(true);
                    pState->updateScreens();
                    break;
                case 7: {
                    bool bPopupCreated = false;
                    ondestroy = true;
                    pState->onLoseFocus(0);
                    pState->onDestroyScreen();
                    pState->setMode(cUIState::kNOFOCUS);
                    pState->setEnabled(false);
                    if (pState->isPendingDelete()) {
                        pState->removeFromList();
                    }
                    bool IsPopup = pState->isPopup();
                    if (IsPopup) {
                        cUIState* pParentState = pState->mpParentState;
                        ondestroy = false;
                        if (!pState->isPushCheck()) {
                            bPopupCreated = checkForState(1);
                        } else {
                            bPopupCreated = false;
                        }
                        if (!bPopupCreated) {
                            pState->setPendingDelete(true);
                            if (pParentState) {
                                if (pParentState->mAttrState.mHasPopup) {
                                    pParentState->mAttrState.mHasPopup--;
                                }
                                pParentState->setEnabled(pParentState->mAttrState.mHasPopup == 0);
                                pParentState->onPopupEvent(pState, 0x16);
                            }
                        } else if (pParentState) {
                            setVisibleToChain(pParentState, false, true);
                        }
                    }
                    if (pState) {
                        if (pState->isPendingDelete()) {
                            pState->removeFromList();
                            delete pState;
                        } else {
                            pState->setVisible(false);
                        }
                    }
                    if (!IsPopup || bPopupCreated) {
                        if (!getCurrentState() && !enableState(1)) {
                            enableState(8);
                        }
                    }
                    break;
                }
                }
            }
            pState = pNextState;
        }
    }
    if (!ondestroy) {
        return false;
    }
    return !oncreate;
}
#endif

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
// Marks the top count states for deletion (mode 6, the mode the PSP build also sets when popping) and
// returns the state below them.
cUIState* cUIStateStack::pop(int count)
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    int i = 0;
    if (i < count) {
        do {
            if (state == 0) {
                break;
            }
            state->setMode(cUIState::kLOSETRANSITION);
            state->setPendingDelete(true);
            state = static_cast<cUIState*>(state->next());
            i++;
        } while (i < count);
    }
    return state;
}
#endif

INCLUDE_ASM("ui/uistatestack", suspendState__13cUIStateStackP8cUIState);
#ifdef SKIP_ASM
// Suspends (mode 6, marked for deletion) an enabled state that is in mode 5.
void cUIStateStack::suspendState(cUIState* state)
{
    if (state->isEnabled() && state->getMode() == cUIState::kUPDATE) {
        state->setMode(cUIState::kLOSETRANSITION);
        state->setPendingDelete(true);
    }
}
#endif

INCLUDE_ASM("ui/uistatestack", pushExplicit__13cUIStateStackP8cUIState);
#ifdef SKIP_ASM
void cUIStateStack::pushExplicit(cUIState* pPushState)
{
    pPushState->setEnabled(true);
    pPushState->setExplicit(true);
    pPushState->onCreateScreen();
    mExplicitStack.addToEnd(pPushState);
}
#endif

INCLUDE_ASM("ui/uistatestack", pushPopup__13cUIStateStackP8cUIState);
#ifdef SKIP_ASM
// Pushes a popup. The state it covers (its parent, else the top state) is disabled.
void cUIStateStack::pushPopup(cUIState* pPushState)
{
    cUIState* pParentState = pPushState->mpParentState;
    if (pParentState != 0) {
        pParentState->setEnabled(false);
        pParentState->incrementPopup();
    } else {
        cUIState* top = static_cast<cUIState*>(mStack.first());
        if (top != 0) {
            top->setEnabled(false);
            top->incrementPopup();
        }
    }
    pPushState->setPopup(true);
    pPushState->setEnabled(true);
    mStack.addToFront(pPushState);
}
#endif

INCLUDE_ASM("ui/uistatestack", pushSpecial__13cUIStateStackP8cUIStatebT2);
#ifdef SKIP_ASM
// Pushes a state over the current one, closing (mode 7) a current state in mode 5. With nothing current, the
// new state starts enabled in mode 2.
void cUIStateStack::pushSpecial(cUIState* pPushState, bool bEnable, bool bDestroyCurrent)
{
    cUIState* current = getCurrentState();
    if (current != 0) {
        if (current->isEnabled() && current->getMode() == cUIState::kUPDATE) {
            current->setMode(cUIState::kLOSEFOCUS);
            current->setPendingDelete(bDestroyCurrent);
        }
    } else {
        pPushState->setMode(cUIState::kPENDINGCREATE);
        bEnable = true;
    }
    mStack.addToFront(pPushState);
    pPushState->setEnabled(bEnable);
}
#endif

INCLUDE_ASM("ui/uistatestack", push__13cUIStateStackP8cUIState);
#ifdef SKIP_ASM
// Pushes a state. If the top state can be covered it is suspended (mode 6) and the new state starts in
// mode 1 disabled, otherwise in mode 2 enabled.
void cUIStateStack::push(cUIState* pPushState)
{
    bool covered = false;
    cUIState* top = static_cast<cUIState*>(mStack.first());
    if (top != 0) {
        if (top->isEnabled() && !top->isExplicit()) {
            int mode = top->getMode();
            if (mode < 6) {
                top->setMode(cUIState::kLOSETRANSITION);
                top->setPendingDelete(true);
                covered = true;
            }
        }
    }
    if (covered) {
        pPushState->setMode(cUIState::kPENDINGNEXT);
        pPushState->setEnabled(false);
    } else {
        pPushState->setMode(cUIState::kPENDINGCREATE);
        pPushState->setEnabled(true);
    }
    mStack.addToFront(pPushState);
}
#endif

INCLUDE_ASM("ui/uistatestack", pushCheck__13cUIStateStackP8cUIState);
#ifdef SKIP_ASM
// Pushes a state. Popups on top are closed (mode 7) first; if the state under them can be covered it is
// suspended (mode 6) and the new state starts in mode 1 disabled, otherwise in mode 2 enabled.
void cUIStateStack::pushCheck(cUIState* pPushState)
{
    bool covered = false;
    bool hadPopups = false;
    cUIState* top = static_cast<cUIState*>(mStack.first());
    if (top != 0) {
        if (top->isPopup()) {
            do {
                if (top->getMode() < 6) {
                    top->setMode(cUIState::kLOSEFOCUS);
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
                    top->setMode(cUIState::kLOSETRANSITION);
                    top->setPendingDelete(true);
                }
            }
        }
    }
    if (covered) {
        pPushState->setMode(cUIState::kPENDINGNEXT);
        pPushState->setEnabled(false);
    } else {
        pPushState->setMode(cUIState::kPENDINGCREATE);
        pPushState->setEnabled(true);
    }
    mStack.addToFront(pPushState);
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
                state->setMode(cUIState::kLOSEFOCUS);
                state->setPendingDelete(true);
            }
            state = static_cast<cUIState*>(state->next());
        }
        return state;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uistatestack", popToState__13cUIStateStack);
#ifdef SKIP_ASM
// Closes (mode 7) the popups on top; returns the first state under them.
cUIState* cUIStateStack::popToState()
{
    cUIState* state = static_cast<cUIState*>(mStack.first());
    if (state != 0) {
        while (state->isPopup()) {
            if (state->getMode() < 6) {
                state->setMode(cUIState::kLOSEFOCUS);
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
                state->setMode(cUIState::kLOSEFOCUS);
                state->setPendingDelete(true);
            }
            state = static_cast<cUIState*>(state->next());
        }
        if (state->getMode() < 6) {
            state->setMode(cUIState::kLOSEFOCUS);
            state->setPendingDelete(true);
        }
        return static_cast<cUIState*>(state->next());
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uistatestack", setVisibleToChain__13cUIStateStackP8cUIStatebT2);
#ifdef SKIP_ASM
// Shows or hides state and the states under it that have a parent; with includeLast, the one the walk stops
// at too. States marked for deletion (mode 6 and up) are left alone.
void cUIStateStack::setVisibleToChain(cUIState* pStartState, bool bVisible, bool bIncludeReal)
{
    cUIState* cur = pStartState;
    if (cur) {
        for (; cur->mpParentState; cur = static_cast<cUIState*>(cur->next())) {
            if (cur->getMode() < 6) {
                cur->setVisible(bVisible);
            }
        }
        if (bIncludeReal) {
            if (cur->getMode() < 6) {
                cur->setVisible(bVisible);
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
            state->setMode(cUIState::kLOSEFOCUS);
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

INCLUDE_ASM("ui/uistatestack", getTopState__13cUIStateStack);
#ifdef SKIP_ASM
cUIState* cUIStateStack::getTopState()
{
    return static_cast<cUIState*>(mStack.first());
}
#endif

struct tQuadwordBlock {
    int Unknown00[16];
} __attribute__((aligned(16)));

INCLUDE_ASM("ui/uistatestack", CopyQuadwords64__FP14tQuadwordBlockT0);
#ifdef SKIP_ASM
// Copies a 64-byte, 16-byte aligned block (four quadwords), such as a matrix (unnamed).
void CopyQuadwords64(tQuadwordBlock* dest, tQuadwordBlock* src)
{
    *dest = *src;
}
#endif
