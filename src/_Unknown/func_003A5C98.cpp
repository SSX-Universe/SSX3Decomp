#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_003A5C98", getHashName__C9cUIScreen);
#ifdef SKIP_ASM
unsigned int cUIScreen::getHashName() const
{
    return mpScreenHeader->mHashID;
}
#endif
