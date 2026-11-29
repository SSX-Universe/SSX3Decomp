#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_001DD580", __11tAttrScreen);
#ifdef SKIP_ASM
// A new screen starts focused, with no unpacked buffer of its own.
tAttrScreen::tAttrScreen()
{
    mFocused = true;
    mBufferAlloc = false;
}
#endif
