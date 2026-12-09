#include "common.h"
#include "render/ps2lightman.h"

INCLUDE_ASM("_Unknown/func_0038E008", CreateSpot__12cPS2LightManiRC5tARGBRC8t3VectorT3ffif);
#ifdef SKIP_ASM
void cPS2LightMan::CreateSpot(int index, const tARGB& colour, const t3Vector& position, const t3Vector& direction,
                              float innerAngle, float outerAngle, int flags, float radius)
{
    GetLightObj(index)->CreateSpot(colour, position, direction, innerAngle, outerAngle, flags, radius);
}
#endif
