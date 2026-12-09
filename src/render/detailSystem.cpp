#include "common.h"
#include "render/detailsystem.h"

INCLUDE_ASM("render/detailSystem", __13cDetailSystem);
#ifdef SKIP_ASM
cDetailSystem::cDetailSystem()
{
}
#endif

INCLUDE_ASM("render/detailSystem", update__13cDetailSystem);
#ifdef SKIP_ASM
// Empty on the PS2 (the PSP's update is too).
void cDetailSystem::update()
{
}
#endif
