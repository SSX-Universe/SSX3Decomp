#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("_Unknown/func_003A2068", getStringByIndex__13cUITextScrolli);

#ifdef SKIP_ASM
unsigned short* cUITextScroll::getStringByIndex(int index)
{
    if (mpLineOffset && index >= 0 && index < mLineSize) {
        return mpLineOffset[index];
    }
    return 0;
}
#endif
