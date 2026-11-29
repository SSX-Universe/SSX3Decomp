#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015C130", getSFXVolume__18cBEOptionInterface);
#ifdef SKIP_ASM
unsigned char cBEOptionInterface::getSFXVolume()
{
    return mOption.iSFXVolume;
}
#endif
