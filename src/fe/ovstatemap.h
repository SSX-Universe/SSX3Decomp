#ifndef FE_OVSTATEMAP_H
#define FE_OVSTATEMAP_H

#include "common.h"

enum eMapState {
    kMAPSTATE_SELECTPEAK = 0,
    kMAPSTATE_SELECTGOAL = 1,
    kMAPSTATE_SELECTLOCATION = 2,
};

// The overlay world map screen. Size 0x124 in the PSP build; only the members and methods used by
// decompiled code are declared. PS2 bools are 4 bytes.
class cUIInput;

class cUITemplate_MAP {
public:
    bool onInputBegin(cUIInput* input);
    bool onGainTransition(bool gained);
    void setupMenus();
    void setupMenuFocus(eMapState state);
    void setupLocationInfo();
    void setShowInfo(bool show);

    static eMapState mMapState; // gp-0xB54

    /* 0x00 */ bool mShowInfo;
};

#endif /* FE_OVSTATEMAP_H */
