#include "common.h"
#include "fe/festatemainmenu.h"

INCLUDE_ASM("_Unknown/func_00194A60", __16cFEStateMainMenuP9cUIEngine);
#ifdef SKIP_ASM
cFEStateMainMenu::cFEStateMainMenu(cUIEngine* engine) : cFEState(engine)
{
    mHashName = 2;
    Unknown48 = 0;
    Unknown4C = 0;
}
#endif
