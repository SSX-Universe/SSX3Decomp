#ifndef FE_DEBUGFE_H
#define FE_DEBUGFE_H

#include "common.h"
#include "fe/fadescreen.h"

class cBackgroundMan {
public:
    cBackgroundMan();

    /* 0x00 */ int* mpiImageTID;
    /* 0x04 */ int miNumImage;
    /* 0x08 */ int miActiveImage;
};

// The debug front end. Only the members used by decompiled code are declared.
class cDebugFE : public cFadeScreen {
public:
    ~cDebugFE();
    bool loseFocus();
};

#endif
