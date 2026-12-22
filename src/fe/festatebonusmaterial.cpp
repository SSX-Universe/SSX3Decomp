#include "common.h"
#include "fe/festatebonusmaterial.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "ui/uithing.h"
#include "fe/festaterewards.h"
#include "bx/memman.h"
#include "ui/uistatestack.h"

// The three bonus movies (see docs/unnamed_symbols.md).
#ifdef SKIP_ASM
const char* kBonusMaterialVideoFiles[4] = {
    "data\\movies\\nfsxsell.mpc", "data\\movies\\nflxsell.mpc", "data\\movies\\st3xsell.mpc", 0,
};
#else
// The asm build has the strings in the INCLUDE_RODATA lines below.
extern char D_00460178[];
extern char D_00460198[];
extern char D_004601B8[];
const char* kBonusMaterialVideoFiles[4] = {D_00460178, D_00460198, D_004601B8, 0};
#endif

INCLUDE_ASM("fe/festatebonusmaterial", __21cFEStateBonusMaterialP9cUIEngine);
#ifdef SKIP_ASM
cFEStateBonusMaterial::cFEStateBonusMaterial(cUIEngine* engine) : cFEState(engine)
{
    mHashName = 5;
}
#endif

INCLUDE_ASM("fe/festatebonusmaterial", onCreateScreen__21cFEStateBonusMaterial);
#ifdef SKIP_ASM
void cFEStateBonusMaterial::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("146Bonusmat"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festatebonusmaterial", onWidgetCreate__21cFEStateBonusMaterialP8cUIThing);
#ifdef SKIP_ASM
// Buttons "1" to "3" carry 0 to 2 as their misc data.
void cFEStateBonusMaterial::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1")) {
        widget->setMiscData(0);
    }
    if (widget->getHashName() == GetHashValue32("2")) {
        widget->setMiscData(1);
    }
    if (widget->getHashName() == GetHashValue32("3")) {
        widget->setMiscData(2);
    }
}
#endif

INCLUDE_ASM("fe/festatebonusmaterial", onWidgetMenu__21cFEStateBonusMaterialP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateBonusMaterial::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    switch (event) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatebonusmaterial", onGainFocus__21cFEStateBonusMaterialP8cUIState);
#ifdef SKIP_ASM
void cFEStateBonusMaterial::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festatebonusmaterial", onWidgetEvent__21cFEStateBonusMaterialP8cUIThingUi);
#ifdef SKIP_ASM

// Accepting plays the picked bonus movie in a video player popup.
void cFEStateBonusMaterial::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONSELECT:
        break;
    case cUIState::kONNEXT: {
        cFEStateVideoPlayer* player =
            new ("cFEStateVideoPlayer", 0, 0) cFEStateVideoPlayer(getEngine(), this, mUserNum);
        player->setVideoSourceFiles(kBonusMaterialVideoFiles[widget->getMiscData()], 0);
        getEngine()->getStateStack()->pushPopup(player);
        break;
    }
    case cUIState::kONPREV: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    }
}
#endif

INCLUDE_RODATA("fe/festatebonusmaterial", D_00460168);

INCLUDE_RODATA("fe/festatebonusmaterial", D_00460178);

INCLUDE_RODATA("fe/festatebonusmaterial", D_00460198);

INCLUDE_RODATA("fe/festatebonusmaterial", D_004601B8);

INCLUDE_RODATA("fe/festatebonusmaterial", D_004601D8);

