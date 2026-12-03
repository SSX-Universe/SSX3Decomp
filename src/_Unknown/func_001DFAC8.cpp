#include "common.h"
#include "fe/festaterewards.h"

INCLUDE_ASM("_Unknown/func_001DFAC8", purgeRewards__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
// Empty in the base; each gallery overrides it.
void cFEStateRewardGalleryBase::purgeRewards() {}
#endif
