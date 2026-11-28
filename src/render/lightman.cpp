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

INCLUDE_RODATA("render/lightman", jtbl_00492EF0);

INCLUDE_RODATA("render/lightman", jtbl_00492F10);

INCLUDE_RODATA("render/lightman", D_00492F30);

INCLUDE_RODATA("render/lightman", D_00492F40);

INCLUDE_RODATA("render/lightman", D_00492F50);

INCLUDE_RODATA("render/lightman", jtbl_00492F60);

INCLUDE_RODATA("render/lightman", D_00492FA0);

INCLUDE_RODATA("render/lightman", D_00492FD0);

INCLUDE_RODATA("render/lightman", D_00493000);

INCLUDE_RODATA("render/lightman", D_00493038);

INCLUDE_RODATA("render/lightman", D_00493068);

INCLUDE_RODATA("render/lightman", D_004930A0);

INCLUDE_RODATA("render/lightman", _vt$21cDynamicColourEmitter);

INCLUDE_RODATA("render/lightman", _vt$25cBaseClass_DynamicEmitter);

INCLUDE_RODATA("render/lightman", _vt$14cStaticEmitter);

INCLUDE_RODATA("render/lightman", D_00493178);

INCLUDE_RODATA("render/lightman", D_004931A8);

INCLUDE_RODATA("render/lightman", D_00493208);

INCLUDE_RODATA("render/lightman", D_00493260);

INCLUDE_RODATA("render/lightman", D_00493650);

