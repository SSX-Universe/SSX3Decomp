#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/func_001DDD58", isCancelPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isCancelPressed()
{
    bool pressed = mInstance->mIsCancelPressed;
    mInstance->mIsCancelPressed = false;
    return pressed;
}
#endif
