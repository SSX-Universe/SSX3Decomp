#ifndef FE_FESTATELODGERIDERDETAIL_H
#define FE_FESTATELODGERIDERDETAIL_H

#include "common.h"
#include "fe/festate.h"

// A front-end screen (PSP class name and base). Only what decompiled code uses is declared.
class cFEStateLodgeRiderDetail : public cFEState {
public:
    virtual void onCreateScreen();

    /* 0x48 */ bool mbCheatCharEnable;
};

#endif /* FE_FESTATELODGERIDERDETAIL_H */
