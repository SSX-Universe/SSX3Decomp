#include "common.h"
#include "fe/festatemainmenu.h"

INCLUDE_ASM("_Unknown/func_00194A60", __16cFEStateMainMenuP9cUIEngine);
#ifdef SKIP_ASM
cFEStateMainMenu::cFEStateMainMenu(cUIEngine* engine) : cFEState(engine)
{
    mHashName = 2;
    mGoToNextState = false;
    mpSelectMultiModeWidget = 0;
}
#endif
