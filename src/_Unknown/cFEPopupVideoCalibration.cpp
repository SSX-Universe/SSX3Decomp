#include "common.h"
#include "fe/fepopupvideocalibration.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "ui/uiinput.h"
#include "ui/uisound.h"

INCLUDE_ASM("_Unknown/cFEPopupVideoCalibration", _$_24cFEPopupVideoCalibration);
#ifdef SKIP_ASM
cFEPopupVideoCalibration::~cFEPopupVideoCalibration()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEPopupVideoCalibration", onGainTransition__24cFEPopupVideoCalibrationb);
#ifdef SKIP_ASM
bool cFEPopupVideoCalibration::onGainTransition(bool firstTime)
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFEPopupVideoCalibration", onLoseTransition__24cFEPopupVideoCalibration);
#ifdef SKIP_ASM
bool cFEPopupVideoCalibration::onLoseTransition()
{
    return true;
}
#endif

extern const char* D_004A1540[2]; // "brightps2", ...

INCLUDE_ASM("_Unknown/cFEPopupVideoCalibration", onCreateScreen__24cFEPopupVideoCalibration);
#ifdef SKIP_ASM
void cFEPopupVideoCalibration::onCreateScreen() {
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("156thx"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32(D_004A1540[0]));
    if (thing) {
        thing->setVisible(true);
    }
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Text0000")));
    if (text) {
        text->setUnicodeStringByID(GetHashValue32("kT_THXBrightness"));
    }
    Unknown048 = 0;
}
#endif

// The popup's two images, "brightps2" and "barsps2". An array: retail reloads the second through $gp after
// the first call, which a second scalar pointer doesn't reproduce.
extern cUISoundInterface D_004A5A58; // the silent default sound interface

INCLUDE_ASM("_Unknown/cFEPopupVideoCalibration", onInputBegin__24cFEPopupVideoCalibrationP8cUIInput);
#ifdef SKIP_ASM
// The first press swaps the brightness image for the colour bars; the second closes the popup.
bool cFEPopupVideoCalibration::onInputBegin(cUIInput* input)
{
    if (input->isNext()) {
        if (Unknown048 == 0) {
            cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32(D_004A1540[0]));
            if (thing) {
                thing->setVisible(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32(D_004A1540[1]));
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
            Unknown048 = 1;
        } else {
            setPendingDelete(true);
            setMode(7);
        }
        cUISoundInterface* sound = &D_004A5A58;
        cUISoundInterface* engineSound = getEngine()->mpSound;
        if (engineSound)
            sound = engineSound;
        if (sound)
            sound->playSound(6);
    }
    return true;
}
#endif
