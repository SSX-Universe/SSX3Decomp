#include "common.h"
#include "fe/festatebonusmaterial.h"
#include "fe/festaterewards.h"
#include "bx/memman.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/func_00195600", onWidgetEvent__21cFEStateBonusMaterialP8cUIThingUi);
#ifdef SKIP_ASM
extern const char* D_00441128[]; // the three bonus movies (data\\movies\\*.mpc; see docs/unnamed_symbols.md)

// 95.0%: same behaviour; retail tests event < 6 between the two cases (docs/problematic_functions.md).
// Accepting plays the picked bonus movie in a video player popup.
void cFEStateBonusMaterial::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case 5: {
        cFEStateVideoPlayer* player =
            new ("cFEStateVideoPlayer", 0, 0) cFEStateVideoPlayer(getEngine(), this, mUserNum);
        player->setVideoSourceFiles(D_00441128[widget->getMiscData()], 0);
        getEngine()->getStateStack()->pushPopup(player);
        break;
    }
    case 6: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    }
}
#endif
