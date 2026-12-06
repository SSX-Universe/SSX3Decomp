#include "common.h"
#include "render/ps2graphicsman.h"
#include "realmem.h"
#include "ai/rideranim.h"

INCLUDE_ASM("_Unknown/func_00369690", func_00369690__15cPS2GraphicsManiPC11tTextureRef);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_00369690(int count, const tTextureRef* refs)
{
    UnknownE80 = count;
    MEM_copy(Unknown280, refs, count * sizeof(tTextureRef));
}
#endif
