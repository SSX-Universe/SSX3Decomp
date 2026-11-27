#ifndef FE_FESTATERIDERBIO_H
#define FE_FESTATERIDERBIO_H

#include "common.h"
#include "fe/festate.h"

// The rider biography screen. Same member offsets as the PSP build. Only the members and methods used by
// decompiled code are declared.
class cFEStateRiderBio : public cFEState {
public:
    // Fills the biography text.
    void func_00191228();

    /* 0x48 */ int mCharID;
    /* 0x4C */ int mScreen;
};

#endif /* FE_FESTATERIDERBIO_H */
