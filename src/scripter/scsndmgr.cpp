#include "common.h"
#include "scripter/scsndmgr.h"
#include "bx/memman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "sound/bankmanager.h"

INCLUDE_RODATA("scripter/scsndmgr", D_00481FB0);

INCLUDE_ASM("scripter/scsndmgr", __23cScriptSoundBankManageriii);
#ifdef SKIP_ASM
cScriptSoundBankManager::cScriptSoundBankManager(int memFlags, int maxBanks, int firstBankNum)
{
    mMemFlags = memFlags;
    mMaxBanks = maxBanks;
    mpBankInfo = new ("tScriptSoundBankInfo", memFlags, 0) tScriptSoundBankInfo[maxBanks];
    int bankNum = firstBankNum;
    for (int i = 0; i < mMaxBanks; i++) {
        mpBankInfo[i].userID = -1;
        mpBankInfo[i].bankNum = bankNum++;
        mpBankInfo[i].pData = 0;
    }
}
#endif

INCLUDE_ASM("scripter/scsndmgr", _$_23cScriptSoundBankManager);
#ifdef SKIP_ASM
cScriptSoundBankManager::~cScriptSoundBankManager()
{
    UnlinkBanksAll();
    delete[] mpBankInfo;
}
#endif

INCLUDE_ASM("scripter/scsndmgr", LinkBank__23cScriptSoundBankManageriPci);
#ifdef SKIP_ASM
// The bank loaded for the user ID; a new one takes a free slot and attaches the data to its bank.
int cScriptSoundBankManager::LinkBank(int userID, char* pData, int size)
{
    tScriptSoundBankInfo* bankInfo = GetBankInfo(userID);
    if (!bankInfo) {
        bankInfo = GetEmptyBankInfo();
        bankInfo->userID = userID;
        bankInfo->pData = pData;
        cAudioInterface::bxAudio()->GetStreamSys()->BANK_Attach(bankInfo->bankNum, pData, size);
    }
    return bankInfo->bankNum;
}
#endif

INCLUDE_ASM("scripter/scsndmgr", UnlinkBank__23cScriptSoundBankManageri);
#ifdef SKIP_ASM
void cScriptSoundBankManager::UnlinkBank(int userID)
{
    tScriptSoundBankInfo* bankInfo = GetBankInfo(userID);
    if (bankInfo) {
        UnlinkBank(bankInfo);
    }
}
#endif

INCLUDE_ASM("scripter/scsndmgr", UnlinkBanksAll__23cScriptSoundBankManager);
#ifdef SKIP_ASM
void cScriptSoundBankManager::UnlinkBanksAll()
{
    for (int i = 0; i < mMaxBanks; i++) {
        if (mpBankInfo[i].pData != 0) {
            UnlinkBank(&mpBankInfo[i]);
        }
    }
}
#endif

INCLUDE_ASM("scripter/scsndmgr", GetBankInfo__23cScriptSoundBankManageri);
#ifdef SKIP_ASM
tScriptSoundBankInfo* cScriptSoundBankManager::GetBankInfo(int userID)
{
    for (int i = 0; i < mMaxBanks; i++)
    {
        if (mpBankInfo[i].pData && mpBankInfo[i].userID == userID)
        {
            return &mpBankInfo[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("scripter/scsndmgr", UnlinkBank__23cScriptSoundBankManagerP20tScriptSoundBankInfo);
#ifdef SKIP_ASM
void cScriptSoundBankManager::UnlinkBank(tScriptSoundBankInfo* bankInfo)
{
    cAudioInterface::bxAudio()->GetStreamSys()->BANK_UnAttach(bankInfo->bankNum);
    bankInfo->pData = 0;
    bankInfo->userID = -1;
}
#endif

INCLUDE_ASM("scripter/scsndmgr", GetEmptyBankInfo__23cScriptSoundBankManager);
#ifdef SKIP_ASM
tScriptSoundBankInfo* cScriptSoundBankManager::GetEmptyBankInfo()
{
    for (int i = 0; i < mMaxBanks; i++)
    {
        if (!mpBankInfo[i].pData)
        {
            return &mpBankInfo[i];
        }
    }
    return 0;
}
#endif

