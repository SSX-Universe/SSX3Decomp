#include "common.h"
#include "fe/festaterewards.h"

INCLUDE_ASM("_Unknown/func_001E0210", _$_18cFEStateTrophyRoom);
#ifdef SKIP_ASM
// The trophy room frees its loaded textures on the way out.
cFEStateTrophyRoom::~cFEStateTrophyRoom()
{
    purgeTextures();
}
#endif
