#include "common.h"
#include "fe/festatetitle.h"
#include "bx/hashname.h"
#include "ui/uithing.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("fe/festatetitle", onCreateScreen__13cFEStateTitle);
#ifdef SKIP_ASM
void cFEStateTitle::onCreateScreen()
{
    mNumTicksIdle = 0;
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("06title"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cAudioInterface::bxAudio()->func_0028F140(0);
}
#endif

INCLUDE_ASM("fe/festatetitle", onGainTransition__13cFEStateTitleb);

INCLUDE_ASM("fe/festatetitle", onUpdate__13cFEStateTitle);

INCLUDE_ASM("fe/festatetitle", onPopupEvent__13cFEStateTitleP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateTitle::onPopupEvent(cUIState *, unsigned int)
{
}
#endif

INCLUDE_ASM("fe/festatetitle", onWidgetCreate__13cFEStateTitleP8cUIThing);
#ifdef SKIP_ASM
void cFEStateTitle::onWidgetCreate(cUIThing* thing)
{
    if (thing->getHashName() == GetHashValue32("tReal")) {
        thing->setMiscData(0);
        thing->setSound(0, 0);
    }
}
#endif

INCLUDE_ASM("fe/festatetitle", onWidgetEvent__13cFEStateTitleP8cUIThingUi);
#ifdef SKIP_ASM
// On accept, pushes whichever state the front end says follows the chosen item.
void cFEStateTitle::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (event == 5)
    {
        cUIState* next = getEngine()->mpCustomInterface->getNextState(this, thing->getMiscData());
        if (next != 0)
        {
            getEngine()->mStateStack.push(next);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatetitle", onWidgetMenu__13cFEStateTitleP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateTitle::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == 6)
    {
        return 0x101;
    }
    return 0x100;
}
#endif

