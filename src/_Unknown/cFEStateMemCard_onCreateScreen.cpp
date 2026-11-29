#include "common.h"
#include "main/ssxapp.h"
#include "fe/festatememcard.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "ui/uithing.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cFEStateMemCard_onCreateScreen", onCreateScreen__15cFEStateMemCard);
#ifdef SKIP_ASM
void cFEStateMemCard::onCreateScreen() {
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("06cAutoload"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    SSXApp->getMCManager();
    mpScreen->getObjectByHashName(GetHashValue32("mc messages"))->setVisible(false);
}
#endif
