#ifndef FE_FEPOPUPVIDEOCALIBRATION_H
#define FE_FEPOPUPVIDEOCALIBRATION_H

#include "common.h"
#include "ui/uistate.h"

// The video calibration popup (vtable D_0046B300). The class has no known symbols; the name is a
// placeholder.
class cFEPopupVideoCalibration : public cUIState {
public:
    virtual ~cFEPopupVideoCalibration();
    cFEPopupVideoCalibration(cUIEngine* engine, cUIState* parentState) : cUIState(engine, parentState)
    {
        setHashName(0x1B);
    }
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual bool onInputBegin(cUIInput* input);
    virtual bool onLoseTransition();

    /* 0x48 */ char Unknown048;
};

#endif /* FE_FEPOPUPVIDEOCALIBRATION_H */
