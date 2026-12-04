#include "common.h"
#include "fe/festatenetconfig.h"

INCLUDE_ASM("_Unknown/func_001E09A0", _$_22cFEStateChallengePopup);
#ifdef SKIP_ASM
cFEStateChallengePopup::~cFEStateChallengePopup()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
}
#endif
