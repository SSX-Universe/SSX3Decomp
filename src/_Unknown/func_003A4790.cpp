#include "common.h"
#include "ui/uianimation.h"

INCLUDE_ASM("_Unknown/func_003A4790", getHashName__C12cUIAnimation);
#ifdef SKIP_ASM
unsigned int cUIAnimation::getHashName() const
{
    return mpAnimHeader->mHashID;
}
#endif
