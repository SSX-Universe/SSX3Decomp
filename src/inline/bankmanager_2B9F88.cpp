// Out-of-line copies of the inlines in bankmanager.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002B9F08.
#include "common.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("inline/bankmanager_2B9F88", BANK_Handle__12cBankManageri);
#ifdef SKIP_ASM
int cBankManager::BANK_Handle(int Bank)
{
    if (isBankReady(Bank)) {
        return mBank[Bank].mBankHandle;
    }
    return -1;
}
#endif
