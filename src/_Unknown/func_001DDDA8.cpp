#include "common.h"
#include "fe/fememcard.h"

INCLUDE_ASM("_Unknown/func_001DDDA8", isFormatPressed__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::isFormatPressed()
{
    return mInstance->mIsFormatPressed;
}
#endif
