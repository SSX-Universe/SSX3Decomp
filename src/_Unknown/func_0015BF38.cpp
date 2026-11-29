#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015BF38", setBrightness__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setBrightness(unsigned char brightness)
{
    mOption.iBrightness = brightness;
}
#endif
