#include "common.h"
#include "render/ps2graphicsman.h"
#include "realmem.h"
#include "ai/rideranim.h"

INCLUDE_ASM("_Unknown/func_00369690", func_00369690__12cGraphicsManiPC11tTextureRef);
#ifdef SKIP_ASM
void cGraphicsMan::func_00369690(int count, const tTextureRef* refs)
{
    mNumTexRefs = count;
    MEM_copy(mTexRefs, refs, count * sizeof(tTextureRef));
}
#endif
