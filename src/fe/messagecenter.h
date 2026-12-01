#ifndef FE_MESSAGECENTER_H
#define FE_MESSAGECENTER_H

#include "common.h"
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

#endif /* FE_MESSAGECENTER_H */
