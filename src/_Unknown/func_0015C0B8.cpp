#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015C0B8", setUseVOIP__18cBEOptionInterfaceb);
#ifdef SKIP_ASM
void cBEOptionInterface::setUseVOIP(bool use)
{
    mOption.iUseVOIP = use != 0;
}
#endif
