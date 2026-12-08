// Out-of-line copies of the inlines in festaterewards.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001E01D8.
#include "common.h"
#include "fe/festaterewards.h"

INCLUDE_ASM("inline/festaterewards_1E0210", _$_18cFEStateTrophyRoom);
#ifdef SKIP_ASM
// The trophy room frees its loaded textures on the way out.
cFEStateTrophyRoom::~cFEStateTrophyRoom()
{
    purgeTextures();
}
#endif
