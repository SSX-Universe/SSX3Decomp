#include "common.h"
#include "online/usbkeyboard.h"

INCLUDE_ASM("_Unknown/func_00266B80", clearKeys__12cUsbKeyboardi);
#ifdef SKIP_ASM
void cUsbKeyboard::clearKeys(int port)
{
    if (mbInitialised) {
        mKeyboards[port].Unknown04 = 0;
        mKeyboards[port].Unknown00 = 0;
    }
}
#endif
