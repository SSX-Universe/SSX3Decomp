#ifndef FE_FEPOPUPVIDEOCALIBRATION_H
#define FE_FEPOPUPVIDEOCALIBRATION_H

#pragma interface

#include "common.h"
#include "ui/uistate.h"

// The video calibration popup (vtable _vt$24cFEPopupVideoCalibration). The class has no known symbols; the name is a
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

    /* 0x48 */ char mImage; // PSP name and place
};


// Out-of-line copies in inline/fepopupvideocalibration_1DEB58 (#pragma implementation).
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "ui/uiinput.h"
#include "ui/uisound.h"
extern const char* kCalibrationImageNames[2]; // "brightps2", ...
extern cUISoundInterface gUISoundNull; // the silent default sound interface

inline cFEPopupVideoCalibration::~cFEPopupVideoCalibration()
{
}

inline bool cFEPopupVideoCalibration::onGainTransition(bool firstTime)
{
    return true;
}

inline bool cFEPopupVideoCalibration::onLoseTransition()
{
    return true;
}

inline void cFEPopupVideoCalibration::onCreateScreen() {
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("156thx"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32(kCalibrationImageNames[0]));
    if (thing) {
        thing->setVisible(true);
    }
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Text0000")));
    if (text) {
        text->setUnicodeStringByID(GetHashValue32("kT_THXBrightness"));
    }
    mImage = 0;
}

// The first press swaps the brightness image for the colour bars; the second closes the popup.
inline bool cFEPopupVideoCalibration::onInputBegin(cUIInput* input)
{
    if (input->isNext()) {
        if (mImage == 0) {
            cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32(kCalibrationImageNames[0]));
            if (thing) {
                thing->setVisible(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32(kCalibrationImageNames[1]));
            if (thing) {
                thing->setVisible(true);
            }
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Text0000")));
            if (text) {
                text->setUnicodeStringByID(GetHashValue32("kT_THXBars"));
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Text0001"));
            if (thing) {
                thing->setVisible(false);
            }
            mImage = 1;
        } else {
            setPendingDelete(true);
            setMode(cUIState::kLOSEFOCUS);
        }
        cUISoundInterface* sound = &gUISoundNull;
        cUISoundInterface* engineSound = getEngine()->mpSound;
        if (engineSound)
            sound = engineSound;
        if (sound)
            sound->playSound(6);
    }
    return true;
}
#endif

#endif /* FE_FEPOPUPVIDEOCALIBRATION_H */
