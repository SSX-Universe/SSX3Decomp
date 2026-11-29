#include "common.h"
#include "ui/uitext.h"
#include "ui/uiicon.h"
#include "fe/festatenethelppopup.h"
#include "bx/hashname.h"
#include <stdio.h>

INCLUDE_ASM("_Unknown/cFEStateNetHelpPopup_onWidgetCreate", onWidgetCreate__20cFEStateNetHelpPopupP8cUIThing);
#ifdef SKIP_ASM
// Takes the popup's texts, button icons and option lines.
void cFEStateNetHelpPopup::onWidgetCreate(cUIThing* widget)
{
    unsigned int hash = widget->getHashName();
    if (hash == GetHashValue32("OnlineAccSetup")) {
        mpScreenName = static_cast<cUIText*>(widget);
        widget->setWrap(true);
    } else if (hash == GetHashValue32("TopText")) {
        mpDescription = static_cast<cUIText*>(widget);
        widget->setWrap(true);
    } else if (hash == GetHashValue32("BottomNote")) {
        mpBottom = static_cast<cUIText*>(widget);
        widget->setWrap(true);
    } else if (widget->getHashName() == GetHashValue32("xselect")) {
        mpObject[0] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("ps2triangle")) {
        mpObject[1] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("ps2circle")) {
        mpObject[2] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("updownarrows")) {
        mpObject[3] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("leftrightarrows")) {
        mpObject[4] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("ps2l1")) {
        mpObject[6] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("ps2r1")) {
        mpObject[5] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("actrl")) {
        mpObject[8] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("ps2sel")) {
        mpObject[7] = static_cast<cUIIcon*>(widget);
    } else {
        char name[16];
        for (int i = 0; i < 7; i++) {
            sprintf(name, "TextOption%d", i);
            if (hash == GetHashValue32(name)) {
                mpOptions[i] = static_cast<cUIText*>(widget);
                break;
            }
        }
    }
}
#endif
