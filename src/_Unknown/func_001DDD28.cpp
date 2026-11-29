#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/func_001DDD28", isSavePressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isSavePressed()
{
    return mInstance->mIsSavePressed;
}
#endif
