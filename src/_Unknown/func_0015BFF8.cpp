#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015BFF8", setRadioBigVolume__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setRadioBigVolume(unsigned char volume)
{
    mOption.iRadioBigVolume = volume;
}
#endif
