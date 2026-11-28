#include "common.h"
#include "fe/ovstatepause.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "argb.h"

INCLUDE_ASM("_Unknown/cOVState_PAUSE_ONLINE_ERROR_setContinueHighLight", setContinueHighLight__27cOVState_PAUSE_ONLINE_ERRORb);
#ifdef SKIP_ASM
// White text and its button prompt when highlighted, otherwise black with the prompt hidden.
void cOVState_PAUSE_ONLINE_ERROR::setContinueHighLight(bool highlight)
{
    cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("Text_ContinueGame"));
    cUIThing* button = mpScreen->getObjectByHashName(GetHashValue32("Continueps2X"));
    cUIThing* back = mpScreen->getObjectByHashName(GetHashValue32("ContinueButtonBack"));

    // The black goes through set() inside the call: only this fetches the virtual before the stores.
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
