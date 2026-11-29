#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015C068", setUseArcadeSFX__18cBEOptionInterfaceb);
#ifdef SKIP_ASM
void cBEOptionInterface::setUseArcadeSFX(bool use)
{
    mOption.iUseArcadeSFX = use != 0;
}
#endif
