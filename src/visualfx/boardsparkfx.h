#ifndef VISUALFX_BOARDSPARKFX_H
#define VISUALFX_BOARDSPARKFX_H

#include "common.h"
#include "ai/rider.h"

// The sparks off a board's edge on rails and rock (PSP name). The PSP's members (mFlashBasePosition,
// mEmitter, mFlashSprites ...) aren't mapped to the PS2 yet.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __13cBoardSparkFXi builds the cRider at 0xB0). 0xB0 bytes without cRider.
class cBoardSparkFX : virtual public cRider {
public:
    void update();
    // Unnamed: what cRiderHandler::resetRiderFX, renderRiderFX call (see docs/unnamed_symbols.md).
    void func_002DAA78(); // reset
    void func_002DB478(); // render
    /* 0x04 */ char Unknown04[0xAC];
};

#endif /* VISUALFX_BOARDSPARKFX_H */
