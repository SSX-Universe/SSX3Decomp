#include "common.h"
#include "fe/festatenetconfig.h"

INCLUDE_ASM("_Unknown/func_001E0A50", _$_30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
cFEStateChallengeReceivedPopup::~cFEStateChallengeReceivedPopup()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
}
#endif
