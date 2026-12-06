#include "common.h"
#include "fe/festatelegal.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("fe/festatelegal", __13cFEStateLegalP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateLegal::cFEStateLegal(cUIEngine* engine, cUIState* parentState) : cUIState(engine, parentState)
{
    mDisplayTicks = 0;
}
#endif

INCLUDE_ASM("fe/festatelegal", onCreateScreen__13cFEStateLegal);
#ifdef SKIP_ASM
void cFEStateLegal::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("122bAutosave"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mDisplayTicks = 0;
}
#endif

INCLUDE_ASM("fe/festatelegal", onUpdate__13cFEStateLegal);
#ifdef SKIP_ASM
// Shows the legal screen for 240 frames, then plays its way out.
void cFEStateLegal::onUpdate()
{
    cUIState::onUpdate();
    if (++mDisplayTicks == 240) {
        unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        getEngine()->getStateStack()->pop(1);
    }
}
#endif

INCLUDE_RODATA("fe/festatelegal", D_0045DD10);

