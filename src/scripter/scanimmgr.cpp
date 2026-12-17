#include "common.h"
#include "scripter/scanimmgr.h"
#include "bx/memman.h"
#include "animation/animdatabase.h"

INCLUDE_RODATA("scripter/scanimmgr", D_00481A80);

INCLUDE_RODATA("scripter/scanimmgr", D_00481A98);

INCLUDE_RODATA("scripter/scanimmgr", D_00481AA8);

INCLUDE_ASM("scripter/scanimmgr", __22cScriptAnimBankManageriii);
#ifdef SKIP_ASM
cScriptAnimBankManager::cScriptAnimBankManager(int memFlags, int maxBanks, int startBankNum)
{
    mMemFlags = memFlags;
    mMaxBanks = maxBanks;
    mpBankInfo = new ("tScriptAnimBankInfo", mMemFlags, 0) tScriptAnimBankInfo[maxBanks];
    int bankNum = startBankNum;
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
#ifdef SKIP_ASM
// The table lists the animations of the file that have a name.
int cScriptAnimBankManager::LinkBank(int userID, char* pData)
{
    tScriptAnimBankInfo* info = GetBankInfo(userID);
    if (info != 0) {
        return info->bankNum;
    }
    info = GetEmptyBankInfo();
    info->userID = userID;
    info->pData = pData;
    cAdfDataSource* source = new ("cAdfDataSource", mMemFlags, 0) cAdfDataSource(static_cast<void*>(info->pData));
    int numAnims = source->getNumAnims();
    info->numAnims = 0;
    for (int i = 0; i < numAnims; i++) {
        if (source->getHashName(i) != 0) {
            info->numAnims++;
        }
    }
    if (info->numAnims != 0) {
        info->pTableAnimID = new ("pTableAnimID", mMemFlags, 0) int[info->numAnims];
        int num = 0;
        for (int i = 0; i < numAnims; i++) {
            if (source->getHashName(i) != 0) {
                info->pTableAnimID[num++] = i;
            }
        }
    }
    cAnimDataBase::getAnimDataBase()->addSource(info->bankNum, source);
    return info->bankNum;
}
#endif

INCLUDE_ASM("scripter/scanimmgr", UnlinkBank__22cScriptAnimBankManageri);
#ifdef SKIP_ASM
void cScriptAnimBankManager::UnlinkBank(int userID)
{
    tScriptAnimBankInfo* pBankInfo = GetBankInfo(userID);
    if (pBankInfo != 0) {
        UnlinkBank(pBankInfo);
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
tScriptAnimBankInfo* cScriptAnimBankManager::GetBankInfo(int userID)
{
    for (int i = 0; i < mMaxBanks; i++) {
        if (mpBankInfo[i].pData != 0 && mpBankInfo[i].userID == userID) {
            return &mpBankInfo[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("scripter/scanimmgr", UnlinkBank__22cScriptAnimBankManagerP19tScriptAnimBankInfo);
#ifdef SKIP_ASM
// Frees the bank's animation source and table and empties the slot.
void cScriptAnimBankManager::UnlinkBank(tScriptAnimBankInfo* pBankInfo)
{
    cAdfDataSource* source = cAnimDataBase::getAnimDataBase()->getSource(pBankInfo->bankNum);
    cAnimDataBase::getAnimDataBase()->removeSource(pBankInfo->bankNum);
    delete source;
    if (pBankInfo->numAnims) {
        delete[] pBankInfo->pTableAnimID;
    }
    pBankInfo->pTableAnimID = 0;
    pBankInfo->numAnims = 0;
    pBankInfo->pData = 0;
    pBankInfo->userID = -1;
}
#endif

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

