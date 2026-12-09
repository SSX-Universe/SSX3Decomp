#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/func_003A10F0", getNumLinesOfString__7cUIText);
#ifdef SKIP_ASM
// The number of lines the string takes, laid out again first unless it is cached.
int cUIText::getNumLinesOfString()
{
    if (mpString == 0 || !isCached()) {
        updateLocale();
    }
    return mNumLines;
}
#endif
