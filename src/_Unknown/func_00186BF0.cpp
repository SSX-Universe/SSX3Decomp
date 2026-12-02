#include "common.h"
#include "fe/festatememcard.h"
#include "main/ssxapp.h"
#include "main/memcard.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/func_00186BF0", onUpdate__15cFEStateMemCard);
#ifdef SKIP_ASM
// Once the memory card manager is done (or in state 6), stops the warning icon and hides the messages.
void cFEStateMemCard::onUpdate()
{
    cFEMemCard::onUpdate();
    if (SSXApp->getMCManager()->isManagerDone() || mState == 6) {
        cUIThing* exclam = mpScreen->getObjectByHashName(GetHashValue32("exclam"));
        if (exclam) {
            exclam->deleteAnimation();
        }
        mpScreen->getObjectByHashName(GetHashValue32("mc messages"))->setVisible(false);
    }
}
#endif
