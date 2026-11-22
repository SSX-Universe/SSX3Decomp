#ifndef FE_FESTATETITLE_H
#define FE_FESTATETITLE_H

#include "common.h"

class cUIState;

// The title screen's front-end state. Only the methods decompiled so far are declared.
class cFEStateTitle {
public:
    void onPopupEvent(cUIState *, unsigned int);
};

#endif /* FE_FESTATETITLE_H */
