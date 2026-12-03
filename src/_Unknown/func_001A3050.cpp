#include "common.h"
#include "fe/festateselectmultiplayermode.h"

INCLUDE_ASM("_Unknown/func_001A3050", __29cFEStateSelectMultiplayerModeP9cUIEngine);
#ifdef SKIP_ASM
cFEStateSelectMultiplayerMode::cFEStateSelectMultiplayerMode(cUIEngine* engine) : cFEState(engine)
{
    mHashName = 0x16;
}
#endif
