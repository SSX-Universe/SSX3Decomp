#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015C0F8", getAudioMix__18cBEOptionInterface);
#ifdef SKIP_ASM
unsigned char cBEOptionInterface::getAudioMix()
{
    return mOption.iAudioMix;
}
#endif
