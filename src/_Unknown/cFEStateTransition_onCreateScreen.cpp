#include "common.h"
#include "fe/festatetransition.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cFEStateTransition_onCreateScreen", onCreateScreen__18cFEStateTransition);
#ifdef SKIP_ASM
void cFEStateTransition::onCreateScreen()
{
    mpSnow = getEngine()->addScreenByHashName(this, GetHashValue32("transition"), 0);
    mpWhite = getEngine()->addScreenByHashName(this, GetHashValue32("whitefade"), 0);
}
#endif
