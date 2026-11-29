#include "common.h"
#include "fe/fepopupvideocalibration.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "ui/uitext.h"
#include "bx/hashname.h"

extern const char* D_004A1540; // "brightps2"

INCLUDE_ASM("_Unknown/cFEPopupVideoCalibration_onCreateScreen", onCreateScreen__24cFEPopupVideoCalibration);
#ifdef SKIP_ASM
void cFEPopupVideoCalibration::onCreateScreen() {
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("156thx"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32(D_004A1540));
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
