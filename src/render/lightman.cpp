#include "common.h"
#include "bx/memman.h"
#include "render/ps2lightman.h"

INCLUDE_ASM("render/lightman", construct__9cLightMan);
#ifdef SKIP_ASM
cLightMan* cLightMan::construct()
{
    return new ("LightMan", 0, 0) cPS2LightMan;
}
#endif

INCLUDE_RODATA("render/lightman", D_00492EE0);

