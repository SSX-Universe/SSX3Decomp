#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/func_001DDD48", isDeletePressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isDeletePressed()
{
    return mInstance->mIsDeletePressed;
}
#endif
