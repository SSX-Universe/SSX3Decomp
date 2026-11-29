#include "common.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/cUIState_dtor", _$_8cUIState);

#ifdef SKIP_ASM
cUIState::~cUIState()
{
    mScreens.destroyList();
}
#endif
