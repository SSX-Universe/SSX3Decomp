#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/func_001DDD98", isPrevMCPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isPrevMCPressed()
{
    bool pressed = mInstance->mDoPrevMemCard;
    mInstance->mDoPrevMemCard = false;
    return pressed;
}
#endif
