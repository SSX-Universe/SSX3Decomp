#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/func_001DDDB8", callbackIsRetryPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::callbackIsRetryPressed()
{
    bool pressed = mInstance->mIsRetryPressed;
    mInstance->mIsRetryPressed = false;
    return pressed;
}
#endif
