#include "common.h"
#include "scripter/scanimmgr.h"

INCLUDE_ASM("scripter/scanimmgr", cScriptAnimBankManager_cScriptAnimBankManager);

INCLUDE_ASM("scripter/scanimmgr", func_00275498);

INCLUDE_ASM("scripter/scanimmgr", LinkBank__22cScriptAnimBankManageriPc);

INCLUDE_ASM("scripter/scanimmgr", func_00275650);

INCLUDE_ASM("scripter/scanimmgr", UnlinkBanksAll__22cScriptAnimBankManager);

INCLUDE_ASM("scripter/scanimmgr", GetBankInfo__22cScriptAnimBankManageri);

INCLUDE_ASM("scripter/scanimmgr", func_00275760);

INCLUDE_ASM("scripter/scanimmgr", GetEmptyBankInfo__22cScriptAnimBankManager);
#ifdef SKIP_ASM
tScriptAnimBankInfo* cScriptAnimBankManager::GetEmptyBankInfo()
{
    for (int i = 0; i < mMaxBanks; i++) {
        if (mpBankInfo[i].pData == 0) {
            return &mpBankInfo[i];
        }
    }
    return 0;
}
#endif

