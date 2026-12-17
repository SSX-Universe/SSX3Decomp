#ifndef UI_UISTATESTACK_H
#define UI_UISTATESTACK_H

#include "common.h"
#include "ui/uimenu.h"

class cUIState;

// The stack of active UI states. Size 0x38. Only the methods used by decompiled code are declared.
class cUIStateStack {
public:
    bool updateLoop(); // PSP name; true when it should run again
    void update();
    void render2D();
    void render3D(); // PSP name; empty
    ~cUIStateStack();
    cUIState* pop(int count);
    cUIState* popToStateInclusive();
    cUIState* popToFloor(); // PSP name
    void suspendState(cUIState* state); // unnamed
    cUIState* getCurrentState();
    // True when a non-explicit state on the stack is in the mode.
    bool checkForState(char mode);
    // Re-shows and restarts the first non-explicit state in the mode.
    bool enableState(char mode);
    void destroyStates();
    void purgeNormalStates();
    cUIState* findState(unsigned int hashName);
    void setVisibleToChain(cUIState* pStartState, bool bVisible, bool bIncludeReal);
    void push(cUIState* pPushState);
    void pushSpecial(cUIState* pPushState, bool bEnable, bool bDestroyCurrent);
    void pushCheck(cUIState* pPushState);
    void pushExplicit(cUIState* pPushState);
    void pushPopup(cUIState* pPushState);
    // Unnamed (see docs/unnamed_symbols.md): walks back from the top of the stack.
    cUIState* popToState();
    cUIState* getTopState(); // unnamed

    /* 0x00 */ cList mStack;
    /* 0x1C */ cList mExplicitStack;
};

#endif /* UI_UISTATESTACK_H */
