#ifndef SOUND_BANKMANAGER_H
#define SOUND_BANKMANAGER_H

#include "common.h"

extern "C" {
int SNDbankremove(int handle);
}

// One loaded sound bank. Size 0x60. Only the members used by decompiled code are declared.
class cBankInstance {
public:
    int IsBankLoaded(char* pFilename); // bool in the PSP build; PS2 returns the status word
    void UnAttach();
    void Attach(char* pMainMemData, int iMainMemSize);
    void* OnAsyncMainMemAlloc(int size, int memflags);
    void AllocMem(int mainMemSize, int soundMemSize, int memflags);

    /* 0x00 */ int mBankStatus; // eBankStatus
    /* 0x04 */ int mBankHandle;
    /* 0x08 */ int mAllocLocation; // eSoundMemLocation
    /* 0x0C */ int mSoundMemHandle;
    /* 0x10 */ char* mpMainMemData;
    /* 0x14 */ int mMainMemDataSize;
    /* 0x18 */ cBankInstance* mpNext;
    /* 0x1C */ cBankInstance* mpPrev;
    /* 0x20 */ char mBankFilename[64];
};

// The sound banks. Only the members used by
// decompiled code are declared.
class cBankManager {
public:
    void BANK_Attach(int Bank, char* pMainMemData, int iMainMemSize);
    void* ASYNCSYS_OnAsyncMainMemAlloc(int userHandle, int size, int memflags);
    void BANK_AllocMem(int Bank, int mainMemSize, int soundMemSize, int memflags);
    void BANK_UnAttach(int Bank);

    /* 0x000 */ char Unknown000[0xACC];
    /* 0xACC */ cBankInstance* mBank;
};

#endif /* SOUND_BANKMANAGER_H */
