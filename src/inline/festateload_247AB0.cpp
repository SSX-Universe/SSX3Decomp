// Out-of-line copies of the inlines in festateload.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cFELoadState_InitwidgetMultiP.
#include "common.h"
#include "fe/festateload.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintcharacter.h"
#include "be/beintstat.h"
#include "be/beintscore.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "util/bxustr.h"
#include <stdio.h>

INCLUDE_ASM("inline/festateload_247AB0", widgetCreateQP__12cFELoadStateP8cUIThing);
#ifdef SKIP_ASM
// Fills in one of the results texts (by the widget's name) for the first human rider's last event.
void cFELoadState::widgetCreateQP(cUIThing* thing)
{
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBECharacterInterface* character = static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    cBEStatInterface* stat = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    tLastEventRiderStats* stats = score->getPlayerLastCompletedEventStats(player->getHumanRider(false));
    unsigned short text[24];
    unsigned short format[32];

    if (thing->getHashName() == GetHashValue32("results_rider")) {
        strcpy(text, character->getShortName(player->getHumanRider(false)));
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_ranking")) {
        strcpy(format, SSXApp->getFELocale()->getString("kT_OVRCMNLevelNum"));
        sprintf(text, format, stat->getStatLevel(player->getHumanRider(false)));
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_knockdown")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.NumFrags);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_wipeouts")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.NumWipeouts);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_ubertricks")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.NumUberTricks);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_ubergrinds")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.NumUberGrindTricks);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_handplants")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.NumHandplants);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    } else if (thing->getHashName() == GetHashValue32("results_grabtime")) {
        int seconds = static_cast<int>(stats->ridingStats.GrabTime);
        int minutes = seconds / 60;
        seconds %= 60;
        char timeFormat[32];
        // Copied in line, as retail does; a plain strcpy is emitted as a call here.
        __builtin_strcpy(timeFormat, "%02.0f:%02.0f");
        char time[32];
        sprintf(time, timeFormat, static_cast<float>(minutes), static_cast<float>(seconds));
        static_cast<cUIText*>(thing)->setAsciiString(time);
    } else if (thing->getHashName() == GetHashValue32("results_best combo")) {
        strcpy(format, "%d");
        sprintf(text, format, stats->ridingStats.LongestCombo);
        static_cast<cUIText*>(thing)->setUnicodeString(text);
    }
}
#endif
