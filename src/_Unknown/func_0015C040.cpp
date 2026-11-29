#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015C040", setSFXVolume__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setSFXVolume(unsigned char volume)
{
    mOption.iSFXVolume = volume;
}
#endif
