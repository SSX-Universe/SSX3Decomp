#include "common.h"
#include "fe/feloadhintstate.h"
#include "main/loadscreens.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "ui/uiicon.h"
#include "bx/hashname.h"
#include <stdio.h>

INCLUDE_ASM("_Unknown/cFELoadHintState_onCreateScreen", onCreateScreen__16cFELoadHintState);
#ifdef SKIP_ASM
void cFELoadHintState::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("101QPMPHints"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }

    // Each load shows the next hint. The strings are numbered from 1.
    static char hintIndex;
    int hint = hintIndex + 1;
    if (hint == 12) {
        hintIndex++;
        hint = hintIndex + 1;
    }
    char title[0x40];
    char body[0x40];
    sprintf(title, "kT_FEHINTTitle%d", hint);
    sprintf(body, "kT_FEHINTDES%d", hint);
    hintIndex = (hintIndex + 1) % 15;

    cUIText* titleText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("hint title")));
    if (titleText) {
        titleText->setUnicodeStringByID(GetHashValue32(title));
    }
    cUIText* bodyText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("hint body")));
    if (bodyText) {
        bodyText->setUnicodeStringByID(GetHashValue32(body));
    }
    cUIIcon* bitmap = static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32("Bitmap0000")));
    if (bitmap && mpParentModule && mpParentModule->mTexID[1]) {
        bitmap->setTexture(mpParentModule->mTexID[1]);
    }
}
#endif
