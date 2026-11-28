#ifndef _UNKNOWN_CFESTATELODGE_H
#define _UNKNOWN_CFESTATELODGE_H

#include "common.h"
#include "fe/festate.h"

// The lodge screen. Only what decompiled code uses is declared.
class cFEStateLodge : public cFEState {
public:
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
};

#endif /* _UNKNOWN_CFESTATELODGE_H */
