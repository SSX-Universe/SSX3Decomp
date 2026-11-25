#ifndef SOUND_BANKMANAGER_H
#define SOUND_BANKMANAGER_H

#include "common.h"

// One loaded sound bank. Size 0x60. Only the members used by decompiled code are declared.
class cBankInstance {
public:
    void Attach(char* pMainMemData, int iMainMemSize);
    void* OnAsyncMainMemAlloc(int size, int memflags);
    void AllocMem(int mainMemSize, int soundMemSize, int memflags);

    /* 0x00 */ char Unknown00[0x60];
};

// The sound banks. Only the members used by
// decompiled code are declared.
class cBankManager {
public:
    void BANK_Attach(int Bank, char* pMainMemData, int iMainMemSize);
    void* ASYNCSYS_OnAsyncMainMemAlloc(int userHandle, int size, int memflags);
    void BANK_AllocMem(int Bank, int mainMemSize, int soundMemSize, int memflags);

    /* 0x000 */ char Unknown000[0xACC];
    /* 0xACC */ cBankInstance* mBank;
};

#endif /* SOUND_BANKMANAGER_H */
