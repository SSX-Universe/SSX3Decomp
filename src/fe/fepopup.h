#ifndef FE_FEPOPUP_H
#define FE_FEPOPUP_H

#include "common.h"
#include "vector.h"
#include "ui/uimenu.h"
#include "util/menu.h"

// A front-end message box with buttons. The PS2 positions are 8 bytes further on than the PSP build's, and the
// PS2 bools are 4 bytes. Only the members used by decompiled code are declared.
class cScreenPopup {
public:
    void adjustButtonPosition();
    void increaseBoxSize(t3Vector& size, tRect& rect);
    float centerOffset();

    /* 0x000 */ char Unknown000[0x70];
    /* 0x070 */ cUIGroup* mpButtonGroup;
    /* 0x074 */ char Unknown074[0x138];
    /* 0x1AC */ t3Vector mvPosButtons;
    /* 0x1B8 */ t3Vector mvPosTitle;
    /* 0x1C4 */ char Unknown1C4[0x9C];
    /* 0x260 */ t3Vector mvCurSize;
    /* 0x26C */ char Unknown26C[0x24];
    /* 0x290 */ t3Vector mvButtonOffset;
    /* 0x29C */ char Unknown29C[0x30];
    /* 0x2CC */ bool mbCenterText;
};

#endif /* FE_FEPOPUP_H */
