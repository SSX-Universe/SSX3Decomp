#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/func_001DDD68", isOWPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isOWPressed()
{
    return mInstance->mIsOverwriteOK;
}
#endif
