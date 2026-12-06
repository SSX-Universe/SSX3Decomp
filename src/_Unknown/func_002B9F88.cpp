#include "common.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("_Unknown/func_002B9F88", func_002B9F88__12cBankManageri);
#ifdef SKIP_ASM
int cBankManager::func_002B9F88(int Bank)
{
    if (isBankReady(Bank)) {
        return mBank[Bank].mBankHandle;
    }
    return -1;
}
#endif
