#ifndef FE_OVSTATETROPHY_H
#define FE_OVSTATETROPHY_H

#include "common.h"
#include "fe/ovstates.h"

// The trophy overlay. Only the members used by decompiled code are declared.
class cOVStateTrophy : public cOVState {
public:
    cOVStateTrophy();
    cOVStateTrophy(cUIEngine* engine, tOVStateEnum id);
    virtual ~cOVStateTrophy();
    virtual void onCreateScreen();
};

#endif /* FE_OVSTATETROPHY_H */
