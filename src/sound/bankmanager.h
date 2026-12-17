#ifndef SOUND_BANKMANAGER_H
#define SOUND_BANKMANAGER_H

#pragma interface

#include "common.h"
#include "snd.h"
#include "sound/asyncsys.h"
#include "sound/bankmonitor.h"

// PSP name and values.
enum eBankStatus {
    EMPTY = 0,
    USED = 1,
    LOADING = 2,
};

// One loaded sound bank. Size 0x60. Only the members used by decompiled code are declared.

// Where a bank's data was allocated (PSP names).
enum eSoundMemLocation {
    keSoundMemLocation_Dynamic = 0,
    keSoundMemLocation_Main = 1,
    keSoundMemLocation_Sound = 2,
};

class cBankInstance {
public:
    cBankInstance();
    ~cBankInstance();
    int IsBankLoaded(char* pFilename); // bool in the PSP build; PS2 returns the status word
    void UnAttach();
    void DeallocMem();
    void Attach(char* pMainMemData, int iMainMemSize);
    void* OnAsyncMainMemAlloc(int size, int memflags);
    void AllocMem(int mainMemSize, int soundMemSize, int memflags);
    void Unload();
    void SharedUnload();
    void UnshareBank();
    void ShareBank(cBankInstance* other);
    void OnBeginAsyncLoad();
    // PSP DWARF inlines (On Tour's cBankInstance::GetStatus / Handle).
    int GetStatus() { return mBankStatus; }
    int Handle() { return mBankHandle; }
    void SyncLoad(char* Filename, int mainMemFlag);
    int OnAsyncMainMemSize();
    void OnEndAsyncLoad(int soundHandle, eAsyncSysEndState endState, char* pFilename, void* pBuffer, int dataSize);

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

// The sound banks. cAsyncSys at 0x0, cBankMonitor at 0x1D8, then its own members (one word further on
// than the PSP build, from cBankMonitor's 4-byte bools). Only the members used by decompiled code are
// declared.
class cBankManager : public cAsyncSys, public cBankMonitor, virtual public cSoundSys {
public:
    cBankManager(int MaxBanks, eSOUNDDEF_MODE audioMode);
    ~cBankManager();
    void BANK_ShareBank(int Bank, int otherBank);
    void BANK_UnshareBank(int Bank);
    void BANK_Attach(int Bank, char* pMainMemData, int iMainMemSize);
    void ASYNCSYS_OnBeginAsyncLoad(int userHandle);
    void* ASYNCSYS_OnAsyncMainMemAlloc(int userHandle, int size, int memflags);
    int ASYNCSYS_OnAsyncMainMemSize(int userHandle);
    void ASYNCSYS_OnEndAsyncLoad(int userHandle, int soundHandle, eAsyncSysEndState endState, char* pFilename, void* pBuffer,
                                 int dataSize);
    void BANK_AllocMem(int Bank, int mainMemSize, int soundMemSize, int memflags);
    void BANK_UnAttach(int Bank);
    void BANK_UnLoad(int Bank);
    void BANK_SyncLoad(int Bank, char* Filename, int mainMemFlag);
    void BANK_DeallocMem(int Bank);
    void BANK_AsyncLoad(int Bank, char* pFilename, int memflags);
    // PSP names; inline in July 17 too.
    eBankStatus BANK_Status(int Bank) { return (eBankStatus)mBank[Bank].mBankStatus; }
    int BANK_Used(int BankID) { return mBank[BankID].GetStatus() == USED; }
    int BANK_Loading(int Bank) { return mBank[Bank].mBankStatus == LOADING; }
    // Whether a sound from the loaded bank is still playing.
    int BANK_InUse(int Bank)
    {
        SNDSYS_entercritical();
        int inUse = 0;
        if (BANK_Used(Bank)) {
            inUse = SNDbankinuse(BANK_Handle(Bank)) == 1;
        }
        SNDSYS_leavecritical();
        return inUse;
    }
    // The bank's handle, or -1 while it isn't loaded.
    int BANK_Handle(int BankID)
    {
        if (BANK_Used(BankID)) {
            return mBank[BankID].Handle();
        }
        return -1;
    }
    // One variable holds the ready flag and then the handle. That is what keeps retail's two-armed branch:
    // with a separate result, GCC moves the -1 above the test (cSSXAudio::UpdateTrackBanks and
    // UnAttachAudioBank then share one fade-time register instead of reloading it). An equivalent form,
    // not a known original statement.
    int getBankHandle(int Bank)
    {
        int handle = BANK_Used(Bank);
        if (handle) {
            handle = mBank[Bank].mBankHandle;
        } else {
            handle = -1;
        }
        return handle;
    }
    void stopBankSounds(int Bank, float fadeTime) { BANKMONITOR_StopBank(getBankHandle(Bank), fadeTime); }

    /* 0xAC8 */ int mMaxBanks;
    /* 0xACC */ cBankInstance* mBank;
};

// The one bank manager (small data).
extern cBankManager* gpBankManager;

#endif /* SOUND_BANKMANAGER_H */
