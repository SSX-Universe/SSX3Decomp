#include "common.h"
#include "render/lightman.h"

#ifdef SKIP_ASM
cLightMan* cLightMan::TheLightMan; // a gp-addressed common
#endif

INCLUDE_ASM("render/lightman", __9cLightMan);
#ifdef SKIP_ASM
cLightMan::cLightMan()
{
    TheLightMan = this;
}
#endif

INCLUDE_ASM("render/lightman", _$_9cLightMan);
#ifdef SKIP_ASM
cLightMan::~cLightMan()
{
    TheLightMan = 0;
}
#endif
