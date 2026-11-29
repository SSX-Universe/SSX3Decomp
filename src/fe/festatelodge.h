#ifndef FE_FESTATELODGE_H
#define FE_FESTATELODGE_H

#include "common.h"
#include "fe/festate.h"

// The lodge front-end screen. Only what decompiled code uses is declared.
class cFEStateLodge : public cFEState {
public:
    virtual ~cFEStateLodge();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
};

#endif /* FE_FESTATELODGE_H */
