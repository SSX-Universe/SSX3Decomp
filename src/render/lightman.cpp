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

INCLUDE_ASM("render/lightman", func_0038DC20__Fv);
#ifdef SKIP_ASM
void func_0038DC20() {}
#endif

INCLUDE_ASM("render/lightman", resetHandles__FPUi);
#ifdef SKIP_ASM
// Sets four words to -1 (an unnamed 16-byte record's reset).
void resetHandles(unsigned int* words)
{
    words[0] = 0xFFFFFFFF;
    words[1] = 0xFFFFFFFF;
    words[2] = 0xFFFFFFFF;
    words[3] = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("render/lightman", func_0038DC48__Fv);
#ifdef SKIP_ASM
void func_0038DC48() {}
#endif
