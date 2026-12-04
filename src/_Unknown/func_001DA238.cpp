#include "common.h"
#include "fe/festatenethelppopup.h"
#include "ui/uitext.h"
#include "ui/uiicon.h"

extern const char D_004A1408[];

INCLUDE_ASM("_Unknown/func_001DA238", onGainTransition__20cFEStateNetHelpPopupb);
#ifdef SKIP_ASM
// On the first gain, fills in the screen name, description and bottom text, then shows one option line per
// option with its button picture beside it.
bool cFEStateNetHelpPopup::onGainTransition(bool firstTime)
{
    if (firstTime) {
        if (muiScreenName != 0) {
            mpScreenName->setUnicodeStringByID(muiScreenName);
        } else {
            mpScreenName->setAsciiString(D_004A1408);
        }
        if (muiDescription[0] != 0) {
            createAndSetDescriptionString();
        } else {
            mpDescription->setAsciiString(D_004A1408);
        }
        if (muiBottomText != 0) {
            mpBottom->setUnicodeStringByID(muiBottomText);
        } else {
            mpBottom->setAsciiString(D_004A1408);
        }
        for (int i = 0; i < 9; i++) {
            mpObject[i]->setVisible(false);
        }
        for (int i = 0; i < 7; i++) {
            if (i < miNumOptions) {
                mpOptions[i]->setVisible(true);
                mpObject[meObject[i]]->setVisible(true);
                t3Vector pos;
                mpObject[meObject[i]]->getPosition(pos);
                pos.y += i * 22.0f;
                mpObject[meObject[i]]->setPosition(pos);
                if (muiOptions[i] != 0) {
                    mpOptions[i]->setUnicodeStringByID(muiOptions[i]);
                } else {
                    mpOptions[i]->setAsciiString(D_004A1408);
                }
            } else {
                mpOptions[i]->setVisible(false);
            }
        }
    }
    return true;
}
#endif
