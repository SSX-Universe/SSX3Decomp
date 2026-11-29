#include "common.h"
#include "ui/uiengine.h"

INCLUDE_ASM("_Unknown/func_001DCC08", setDisplayMode__18cUILocaleInterfacec);
#ifdef SKIP_ASM
// Mode 2 turns on whatever func_001E1090 switches.
void cUILocaleInterface::setDisplayMode(char mode)
{
    mDisplayMode = mode;
    func_001E1090(mode == 2);
}
#endif
