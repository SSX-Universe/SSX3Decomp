#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015BFA8", setSoundMode__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setSoundMode(unsigned char mode)
{
    mOption.iSoundMode = mode;
}
#endif
