#ifndef FE_MESSAGECENTER_H
#define FE_MESSAGECENTER_H

#include "common.h"
#include "ui/uistate.h"
#include "be/belibrary.h" // tUnknownMessageList (kept in each character's career record)

// Unnamed (see docs/unnamed_symbols.md).
tUnknownMessageList* func_001E39F8();
// The message list's per-message flags of the first rider (see docs/unnamed_symbols.md).
bool func_001E3A30(int flag);
void func_001E3A78(int flag, bool value);
// Adds a message by its title and text string IDs.
void func_001E3510(unsigned int titleId, unsigned int msgId);
// The number of unread messages.
int func_001E3408();

// The popup that shows one message (screen 113ViewMessage). It derives from cUIState directly: its onUpdate calls
// cUIState's.
class cOVState_ViewPopup : public cUIState {
public:
    virtual ~cOVState_ViewPopup();
    virtual void onCreateScreen();
    virtual bool onLoseTransition();
    virtual void onUpdate();
};

#endif /* FE_MESSAGECENTER_H */
