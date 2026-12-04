#include "common.h"
#include "fe/festatememcard.h"

INCLUDE_ASM("_Unknown/func_00187180", callbackFileChecked__15cFEStateMemCard);
#ifdef SKIP_ASM
void cFEStateMemCard::callbackFileChecked()
{
    cFEMemCard::callbackFileChecked();
    mInstance->func_00187A38();
}
#endif
