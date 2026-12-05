#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/func_003A5AF0", getScreen__8cUIState);
#ifdef SKIP_ASM
cUIScreen* cUIState::getScreen()
{
    return mpScreen;
}
#endif
