#include "common.h"
#include "fe/festatenetaccount.h"

INCLUDE_ASM("_Unknown/func_001E0FC0", onGainTransition__20cFEStateNetMessengerb);
#ifdef SKIP_ASM
bool cFEStateNetMessenger::onGainTransition(bool firstTime)
{
    updateSkip();
    return true;
}
#endif
