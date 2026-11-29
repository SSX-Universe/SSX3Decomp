#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015BFD0", setAudioMix__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setAudioMix(unsigned char mix)
{
    mOption.iAudioMix = mix;
}
#endif
