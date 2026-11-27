#include "common.h"
#include "scripter/scanimmgr.h"

INCLUDE_ASM("scripter/scanimmgr", __22cScriptAnimBankManageriii);

INCLUDE_ASM("scripter/scanimmgr", func_00275498);

INCLUDE_ASM("scripter/scanimmgr", LinkBank__22cScriptAnimBankManageriPc);

INCLUDE_ASM("scripter/scanimmgr", UnlinkBank__22cScriptAnimBankManageri);
#ifdef SKIP_ASM
void cScriptAnimBankManager::UnlinkBank(int bankID)
{
    tScriptAnimBankInfo* info = GetBankInfo(bankID);
    if (info != 0) {
        UnlinkBank(info);
    }
}
#endif

INCLUDE_ASM("scripter/scanimmgr", UnlinkBanksAll__22cScriptAnimBankManager);
#ifdef SKIP_ASM
void cScriptAnimBankManager::UnlinkBanksAll()
{
    for (int i = 0; i < mMaxBanks; i++) {
        if (mpBankInfo[i].pData != 0) {
            UnlinkBank(&mpBankInfo[i]);
        }
    }
}
#endif

INCLUDE_ASM("scripter/scanimmgr", GetBankInfo__22cScriptAnimBankManageri);
#ifdef SKIP_ASM
tScriptAnimBankInfo* cScriptAnimBankManager::GetBankInfo(int bankID)
{
    for (int i = 0; i < mMaxBanks; i++) {
        if (mpBankInfo[i].pData != 0 && mpBankInfo[i].userID == bankID) {
            return &mpBankInfo[i];
        }
    }
    return 0;
}
#endif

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

