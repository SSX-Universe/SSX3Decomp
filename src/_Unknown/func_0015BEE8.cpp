#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015BEE8", setUseWidescreen__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setUseWidescreen(unsigned char widescreen)
{
    mOption.iUseWidescreen = widescreen;
}
#endif
