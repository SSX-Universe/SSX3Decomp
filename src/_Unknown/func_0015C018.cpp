#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015C018", setCharacterVolume__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setCharacterVolume(unsigned char volume)
{
    mOption.iCharVolume = volume;
}
#endif
