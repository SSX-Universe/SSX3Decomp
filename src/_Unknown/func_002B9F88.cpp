#include "common.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("_Unknown/func_002B9F88", BANK_Handle__12cBankManageri);
#ifdef SKIP_ASM
int cBankManager::BANK_Handle(int Bank)
{
    if (isBankReady(Bank)) {
        return mBank[Bank].mBankHandle;
    }
    return -1;
}
#endif
