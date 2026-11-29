#include "common.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "fe/festatecareerstats.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cFEStateCareerStats_setupMenuFocus", setupMenuFocus__19cFEStateCareerStatsi);
#ifdef SKIP_ASM
void cFEStateCareerStats::setupMenuFocus(int statsState)
{
    mStatsState = statsState;

    cUIThing* highlightsMenu = mpScreen->getObjectByHashName(GetHashValue32("highlightsMenu"));
    if (highlightsMenu) {
        highlightsMenu->setFocus(false);
    }

    cUIThing* racesMenu = mpScreen->getObjectByHashName(GetHashValue32("race_platinumdummyMenu"));
    if (racesMenu) {
        racesMenu->setFocus(false);
    }

    cUIThing* freestyleMenu = mpScreen->getObjectByHashName(GetHashValue32("fs_platinumdummyMenu"));
    if (freestyleMenu) {
        freestyleMenu->setFocus(false);
    }

    cUIThing* ridersBestMenu = mpScreen->getObjectByHashName(GetHashValue32("ridersbestDummyMenu"));
    if (ridersBestMenu) {
        ridersBestMenu->setFocus(false);
    }

    switch (mStatsState) {
    case 0:
        highlightsMenu->setFocus(true);
        setupHighlightsList();
        break;
    case 1:
        racesMenu->setFocus(true);
        func_001F60E0();
        break;
    case 2:
        freestyleMenu->setFocus(true);
        func_001F6490();
        break;
    case 3:
        ridersBestMenu->setFocus(true);
        setupRidersBest();
        break;
    }
}
#endif
