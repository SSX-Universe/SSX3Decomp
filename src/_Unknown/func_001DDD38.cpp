#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/func_001DDD38", isLoadPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isLoadPressed()
{
    return mInstance->mIsLoadPressed;
}
#endif
