#ifndef SCRIPTER_SCSNDMGR_H
#define SCRIPTER_SCSNDMGR_H

#include "common.h"

// A sound bank loaded for a script. Size 0xC.
struct tScriptSoundBankInfo {
    /* 0x0 */ int userID;
    /* 0x4 */ int bankNum;
    /* 0x8 */ char* pData; // 0 when the slot is free
};

// The sound banks scripts have loaded. Size 0x10.
class cScriptSoundBankManager {
public:
    // Room for maxBanks banks, numbered from firstBankNum.
    cScriptSoundBankManager(int memFlags, int maxBanks, int startBankNum);
    virtual ~cScriptSoundBankManager();
    virtual void UnlinkBank(tScriptSoundBankInfo* pBankInfo);
    int LinkBank(int userID, char* pData, int dataSize);
    void UnlinkBank(int userID);
    tScriptSoundBankInfo* GetBankInfo(int userID);
    tScriptSoundBankInfo* GetEmptyBankInfo();
    void UnlinkBanksAll();

    /* 0x0 */ int mMemFlags;
    /* 0x4 */ int mMaxBanks;
    /* 0x8 */ tScriptSoundBankInfo* mpBankInfo;
    /* 0xC */ // vtable pointer
};

#endif /* SCRIPTER_SCSNDMGR_H */
