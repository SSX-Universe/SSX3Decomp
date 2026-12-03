#include "common.h"
#include "fe/fecustom.h"
#include "fe/festatetransition.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/cFECustom_cFECustom", __9cFECustomP9cUIEngine);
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
