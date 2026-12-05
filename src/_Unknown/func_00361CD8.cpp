#include "object/rollermodifier.h"

INCLUDE_ASM("_Unknown/func_00361CD8", collide__15cRollerModifierPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
void cRollerModifier::collide(const tCollideInfo* info, const tIntersectInfo* intersect)
{
    Life = 0.0f;
    Collision(info, intersect);
}
#endif
