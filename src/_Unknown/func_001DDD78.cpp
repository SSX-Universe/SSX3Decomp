#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/func_001DDD78", isDeviceSelected__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isDeviceSelected()
{
    return mInstance->mIsProcessing;
}
#endif
