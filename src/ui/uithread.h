#ifndef UI_UITHREAD_H
#define UI_UITHREAD_H

#include "common.h"

// An animation thread of a UI screen (a cListNode in the original). Only the members used by decompiled code
// are declared.
class cUIThread {
public:
    enum tType {
        kTHREAD_PRIMARY = 0,
        kTHREAD_NORMAL = 1,
    };

    void deleteThread();
};

#endif /* UI_UITHREAD_H */
