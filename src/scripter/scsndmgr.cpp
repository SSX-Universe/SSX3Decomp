#include "common.h"
#include "scripter/scsndmgr.h"
#include "bx/memman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "sound/bankmanager.h"

INCLUDE_RODATA("scripter/scsndmgr", D_00481FB0);

INCLUDE_ASM("scripter/scsndmgr", __23cScriptSoundBankManageriii);
#ifdef SKIP_ASM
cScriptSoundBankManager::cScriptSoundBankManager(int memFlags, int maxBanks, int startBankNum)
{
    mMemFlags = memFlags;
    mMaxBanks = maxBanks;
    mpBankInfo = new ("tScriptSoundBankInfo", memFlags, 0) tScriptSoundBankInfo[maxBanks];
    int bankNum = startBankNum;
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
int cScriptSoundBankManager::LinkBank(int userID, char* pData, int dataSize)
{
    tScriptSoundBankInfo* pBankInfo = GetBankInfo(userID);
    if (!pBankInfo) {
        pBankInfo = GetEmptyBankInfo();
        pBankInfo->userID = userID;
        pBankInfo->pData = pData;
        cAudioInterface::bxAudio()->GetStreamSys()->BANK_Attach(pBankInfo->bankNum, pData, dataSize);
    }
    return pBankInfo->bankNum;
}
#endif

INCLUDE_ASM("scripter/scsndmgr", UnlinkBank__23cScriptSoundBankManageri);
#ifdef SKIP_ASM
void cScriptSoundBankManager::UnlinkBank(int userID)
{
    tScriptSoundBankInfo* pBankInfo = GetBankInfo(userID);
    if (pBankInfo) {
        UnlinkBank(pBankInfo);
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
void cScriptSoundBankManager::UnlinkBank(tScriptSoundBankInfo* pBankInfo)
{
    cAudioInterface::bxAudio()->GetStreamSys()->BANK_UnAttach(pBankInfo->bankNum);
    pBankInfo->pData = 0;
    pBankInfo->userID = -1;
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

