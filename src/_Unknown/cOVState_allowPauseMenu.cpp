#include "common.h"
#include "fe/ovstates.h"

INCLUDE_ASM("_Unknown/cOVState_allowPauseMenu", allowPauseMenu__8cOVState);
#ifdef SKIP_ASM
bool cOVState::allowPauseMenu()
{
    return mAllowPauseMenu;
}
#endif
