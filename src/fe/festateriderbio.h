#ifndef FE_FESTATERIDERBIO_H
#define FE_FESTATERIDERBIO_H
#pragma interface

#include "common.h"
#include "fe/festate.h"

// The rider biography screen. Same member offsets as the PSP build. Only the members and methods used by
// decompiled code are declared.
class cFEStateRiderBio : public cFEState {
public:
    cFEStateRiderBio() {} // never called; only #pragma implementation emits it
    cFEStateRiderBio(cUIEngine* engine, char userNum);
    virtual ~cFEStateRiderBio();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    // Unnamed; see docs/unnamed_symbols.md.
    void func_00190A08();
    void func_00190CD8();
    void fillDNAInfo();
    void fillFavesInfo();
    void fillQnAInfo();
    // Fills the biography text.
    void func_00191228();

    /* 0x48 */ int mCharID;
    /* 0x4C */ int mScreen;
};


// Out-of-line copies in inline/festateriderbio_1DF380 (#pragma implementation).

inline cFEStateRiderBio::~cFEStateRiderBio()
{
}

#endif /* FE_FESTATERIDERBIO_H */
