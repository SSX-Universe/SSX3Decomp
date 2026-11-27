#include "common.h"
#include "scripter/scanimmgr.h"
#include "bx/memman.h"

INCLUDE_ASM("scripter/scanimmgr", __22cScriptAnimBankManageriii);
#ifdef SKIP_ASM
cScriptAnimBankManager::cScriptAnimBankManager(int memFlags, int maxBanks, int firstBankNum)
{
    mMemFlags = memFlags;
    mMaxBanks = maxBanks;
    mpBankInfo = new ("tScriptAnimBankInfo", mMemFlags, 0) tScriptAnimBankInfo[maxBanks];
    int bankNum = firstBankNum;
    for (int i = 0; i < mMaxBanks; i++) {
        mpBankInfo[i].userID = -1;
        mpBankInfo[i].bankNum = bankNum++;
        mpBankInfo[i].pData = 0;
        mpBankInfo[i].numAnims = 0;
        mpBankInfo[i].pTableAnimID = 0;
    }
}
#endif

INCLUDE_ASM("scripter/scanimmgr", _$_22cScriptAnimBankManager);
#ifdef SKIP_ASM
cScriptAnimBankManager::~cScriptAnimBankManager()
{
    UnlinkBanksAll();
    delete[] mpBankInfo;
}
#endif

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

INCLUDE_ASM("scripter/scanimmgr", UnlinkBank__22cScriptAnimBankManagerP19tScriptAnimBankInfo);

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

