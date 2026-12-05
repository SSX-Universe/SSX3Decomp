#include "common.h"
#include "fe/festatememcard.h"

INCLUDE_ASM("_Unknown/func_00187148", callbackFileNotFound__15cFEStateMemCard);
#ifdef SKIP_ASM
void cFEStateMemCard::callbackFileNotFound()
{
    mInstance->cancel();
    mInstance->mState = 6;
}
#endif
