#ifndef SCRIPTER_SCANIMMGR_H
#define SCRIPTER_SCANIMMGR_H

#include "common.h"

// One linked bank of script animations (PSP layout). Size 0x14.
struct tScriptAnimBankInfo {
    /* 0x00 */ int userID;
    /* 0x04 */ int bankNum;
    /* 0x08 */ char* pData; // 0 while the slot is empty
    /* 0x0C */ int numAnims;
    /* 0x10 */ int* pTableAnimID;
};

// Size 0x10 in the PSP build.
class cScriptAnimBankManager {
public:
    cScriptAnimBankManager(int memFlags, int maxBanks, int firstBankNum);
    virtual ~cScriptAnimBankManager();
    virtual void UnlinkBank(tScriptAnimBankInfo* info); // slot 1 (UnlinkBanksAll calls it)
    tScriptAnimBankInfo* GetEmptyBankInfo();
    tScriptAnimBankInfo* GetBankInfo(int bankID);
    void UnlinkBanksAll();
    void UnlinkBank(int bankID);
    // Links a loaded .adf file as bank bankID, once; returns its source number.
    int LinkBank(int bankID, char* data);

    /* 0x00 */ int mMemFlags;
    /* 0x04 */ int mMaxBanks;
    /* 0x08 */ tScriptAnimBankInfo* mpBankInfo;
    /* 0x0C */ // vtable pointer
};

#endif /* SCRIPTER_SCANIMMGR_H */
