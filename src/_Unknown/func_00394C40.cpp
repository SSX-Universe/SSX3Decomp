#include "common.h"
#include "render/lightman.h"

INCLUDE_ASM("_Unknown/func_00394C40", getTheLightMan__9cLightMan);
#ifdef SKIP_ASM
cLightMan* cLightMan::getTheLightMan()
{
    return TheLightMan;
}
#endif
