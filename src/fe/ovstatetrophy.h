#ifndef FE_OVSTATETROPHY_H
#define FE_OVSTATETROPHY_H

#pragma interface

#include "common.h"
#include "fe/ovstates.h"

// The trophy overlay. Only the members used by decompiled code are declared.
class cOVStateTrophy : public cOVState {
public:
    cOVStateTrophy();
    cOVStateTrophy(cUIEngine* engine, tOVStateEnum id);
    virtual ~cOVStateTrophy();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
};


// Out-of-line copies in inline/ovstatetrophy_2223C0 (#pragma implementation).

inline cOVStateTrophy::~cOVStateTrophy()
{
}

#endif /* FE_OVSTATETROPHY_H */
