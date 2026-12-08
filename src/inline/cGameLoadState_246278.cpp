// Out-of-line copies of the inlines in cGameLoadState.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cFEStateProgressiveVerifyPS2.
#include "common.h"
#include "_Unknown/cGameLoadState.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "util/bxustr.h"
#include <string.h>

INCLUDE_ASM("inline/cGameLoadState_246278", widgetCreateQP__14cGameLoadStateP8cUIThing);
#ifdef SKIP_ASM
// The event's location text ("<peak name>-<location name>"), or shows the title of the event's game mode.
void cGameLoadState::widgetCreateQP(cUIThing* widget)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));

    if (widget->getHashName() == GetHashValue32("Location Text")) {
        unsigned short text[100];
        memset(text, 0, sizeof(text));
        const char* format = "%s-%S";
        switch (newRace->getLocationPeak()) {
        case 0:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak1name"), newRace->getLocationName());
            break;
        case 1:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak2name"), newRace->getLocationName());
            break;
        case 2:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak3name"), newRace->getLocationName());
            break;
        }
        static_cast<cUIText*>(widget)->setUnicodeString(text);
        return;
    }

    switch (newRace->getGameMode()) {
    case 0:
        if (widget->getHashName() == GetHashValue32("Title Multi Race")) {
            widget->setVisible(true);
        }
        break;
    case 1:
        if (widget->getHashName() == GetHashValue32("Title Multi SS")) {
            widget->setVisible(true);
        }
        break;
    case 2:
        if (widget->getHashName() == GetHashValue32("Title Multi BA")) {
            widget->setVisible(true);
        }
        break;
    case 3:
        if (widget->getHashName() == GetHashValue32("Title Multi SP")) {
            widget->setVisible(true);
        }
        break;
    case 4:
        if (widget->getHashName() == GetHashValue32("Title Multi Race")) {
            widget->setVisible(true);
        }
        break;
    case 5:
        if (widget->getHashName() == GetHashValue32("Title Multi BC")) {
            widget->setVisible(true);
        }
        break;
    case 6:
        if (widget->getHashName() == GetHashValue32("Title Multi BC")) {
            widget->setVisible(true);
        }
        break;
    }
}
#endif
