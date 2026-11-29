#include "common.h"
#include "argb.h"
#include "bx/hashname.h"
#include "fe/ovstatepause.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cOVState_PAUSE_ONLINE_ERROR_setCancelHighLight", setCancelHighLight__27cOVState_PAUSE_ONLINE_ERRORb);
#ifdef SKIP_ASM
// The highlighted "Cancel Game" row: white text with its button prompt and backing, otherwise black.
void cOVState_PAUSE_ONLINE_ERROR::setCancelHighLight(bool highlight)
{
    cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("Text_CancelGame"));
    cUIThing* button = mpScreen->getObjectByHashName(GetHashValue32("Cancelps2X"));
    cUIThing* back = mpScreen->getObjectByHashName(GetHashValue32("CancelButtonBack"));
    // The black goes through set() inside the call, as in setContinueHighLight.
    if (highlight) {
        text->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    } else {
        tARGB colour;
        text->setColour((colour.set(1.0f, 0.0f, 0.0f, 0.0f), colour));
    }
    button->setVisible(highlight);
    back->setVisible(highlight);
}
#endif
