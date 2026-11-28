#include "common.h"
#include "object/magnetmodifier.h"

INCLUDE_ASM("_Unknown/func_00361A48", getRadius__C15cMagnetModifier);
#ifdef SKIP_ASM
float cMagnetModifier::getRadius() const
{
    return Radius;
}
#endif
