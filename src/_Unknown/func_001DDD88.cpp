#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/func_001DDD88", isNextMCPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isNextMCPressed()
{
    bool pressed = mInstance->mDoNextMemCard;
    mInstance->mDoNextMemCard = false;
    return pressed;
}
#endif
