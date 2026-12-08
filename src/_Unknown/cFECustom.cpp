#include "common.h"
#include "fe/fecustom.h"
#include "fe/festatetransition.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "bx/memman.h"
#include "bx/hashname.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/cFECustom", __9cFECustomP9cUIEngine);
#ifdef SKIP_ASM
// Creates the transition state and keeps it on the stack for good.
cFECustom::cFECustom(cUIEngine* engine) : cUICustomInterface(engine)
{
    mpTransition = 0;
    mpTransition = new ("cFEStateTransition", 0, 0) cFEStateTransition(mpEngine);
    if (mpTransition) {
        mpTransition->onCreateScreen();
        mpEngine->getStateStack()->pushExplicit(mpTransition);
    }
}
#endif

INCLUDE_ASM("_Unknown/cFECustom", onScreenEvent__9cFECustomP9cUIScreenUi);
#ifdef SKIP_ASM
// On the "whitefade" screen event, tells the transition state (handleEvent 1).
bool cFECustom::onScreenEvent(cUIScreen* screen, unsigned int event)
{
    if (event == GetHashValue32("whitefade")) {
        if (mpTransition) {
            mpTransition->handleEvent(1, 0);
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cFECustom", getNextState__9cFECustomP8cUIStatei);

INCLUDE_ASM("_Unknown/cFECustom", getPrevState__9cFECustomP8cUIStatei);

INCLUDE_ASM("_Unknown/cFECustom", setPlayerCtrlMask__9cFECustomcUc);
#ifdef SKIP_ASM
void cFECustom::setPlayerCtrlMask(char userNum, unsigned char mask)
{
    mCtrlMask[userNum] = mask;
}
#endif

INCLUDE_ASM("_Unknown/cFECustom", getPlayerCtrlMask__C9cFECustomc);
#ifdef SKIP_ASM
unsigned char cFECustom::getPlayerCtrlMask(char userNum) const
{
    return mCtrlMask[userNum];
}
#endif
