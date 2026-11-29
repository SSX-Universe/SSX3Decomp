#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015C090", setUseDJSpeechSFX__18cBEOptionInterfaceb);
#ifdef SKIP_ASM
void cBEOptionInterface::setUseDJSpeechSFX(bool use)
{
    mOption.iUseDJSpeech = use != 0;
}
#endif
