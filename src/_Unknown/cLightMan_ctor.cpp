#include "common.h"
#include "render/lightman.h"

INCLUDE_ASM("_Unknown/cLightMan_ctor", __9cLightMan);
#ifdef SKIP_ASM
cLightMan::cLightMan()
{
    TheLightMan = this;
}
#endif
