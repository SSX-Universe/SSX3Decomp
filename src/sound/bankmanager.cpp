#include "common.h"
#include <string.h>
#include "realmem.h"
#include "sound/bankmanager.h"
#include "sound/soundsys.h"

INCLUDE_ASM("sound/bankmanager", __13cBankInstance);
#ifdef SKIP_ASM
cBankInstance::cBankInstance()
{
    mBankStatus = 0;
    mBankHandle = -1;
    mAllocLocation = 0;
    mSoundMemHandle = -1;
    mpMainMemData = 0;
    mMainMemDataSize = 0;
    mpNext = 0;
    mpPrev = 0;
    mBankFilename[0] = 0;
}
#endif

INCLUDE_ASM("sound/bankmanager", func_0028B278);

INCLUDE_ASM("sound/bankmanager", SharedUnload__13cBankInstance);
#ifdef SKIP_ASM
// Unloads every other instance in this bank's share ring.
void cBankInstance::SharedUnload()
{
    if (mpNext != 0) {
        for (cBankInstance* instance = mpNext; instance != this; instance = instance->mpNext) {
            instance->Unload();
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", SyncLoad__13cBankInstancePci);

INCLUDE_ASM("sound/bankmanager", Unload__13cBankInstance);
#ifdef SKIP_ASM
// Removes a loaded bank and frees its main memory if the bank owns it there.
void cBankInstance::Unload()
{
    if (mBankStatus == 1) {
        mBankStatus = 0;
        SNDbankremove(mBankHandle);
        mBankHandle = -1;
        if (mAllocLocation == 0) {
            MEM_free(mpMainMemData);
            mpMainMemData = 0;
            mMainMemDataSize = 0;
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", AllocMem__13cBankInstanceiii);
#ifdef SKIP_ASM
// Allocates the bank's sound memory and main memory. If the sound manager returns -3, the sound part is
// added to the main memory block instead.
void cBankInstance::AllocMem(int mainMemSize, int soundMemSize, int memflags)
{
    if (mainMemSize == 0 && soundMemSize == 0) {
        return;
    }
    mAllocLocation = 1;
    if (soundMemSize != 0) {
        int handle = gpBankManager->GetSoundManager()->AllocSoundMem(soundMemSize);
        if (handle >= 0) {
            mSoundMemHandle = handle;
            mAllocLocation = 2;
        } else if (handle == -3) {
            mainMemSize += soundMemSize;
        }
    }
    mMainMemDataSize = mainMemSize;
    mpMainMemData = static_cast<char*>(MEM_alloc("StaticSoundMem", mainMemSize, memflags));
}
#endif

INCLUDE_ASM("sound/bankmanager", DeallocMem__13cBankInstance);
#ifdef SKIP_ASM
// Unloads the bank, then frees its sound memory (if it has any) and its main memory.
void cBankInstance::DeallocMem()
{
    Unload();
    if (mAllocLocation != 0) {
        if (mAllocLocation == 2) {
            gpBankManager->GetSoundManager()->DeallocSoundMem(mSoundMemHandle);
            mSoundMemHandle = -1;
        }
        MEM_free(mpMainMemData);
        mpMainMemData = 0;
        mMainMemDataSize = 0;
        mAllocLocation = 0;
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", func_0028B6C8);

INCLUDE_ASM("sound/bankmanager", UnshareBank__13cBankInstance);
#ifdef SKIP_ASM
// Takes the bank out of the ring of banks that share its sound memory and clears its memory fields.
void cBankInstance::UnshareBank()
{
    if (mpNext == 0) {
        return;
    }
    mpMainMemData = 0;
    mMainMemDataSize = 0;
    mSoundMemHandle = -1;
    mAllocLocation = 0;
    if (mpNext == mpPrev) {
        mpNext->mpNext = 0;
        mpNext->mpPrev = 0;
    } else {
        mpNext->mpPrev = mpPrev;
        mpPrev->mpNext = mpNext;
    }
    mpPrev = 0;
    mpNext = 0;
}
#endif

INCLUDE_ASM("sound/bankmanager", Attach__13cBankInstancePci);
#ifdef SKIP_ASM
void cBankInstance::Attach(char* pMainMemData, int iMainMemSize)
{
    UnAttach();
    mpMainMemData = pMainMemData;
    mMainMemDataSize = iMainMemSize;
    SNDbankadd(&mBankHandle, pMainMemData);
    mBankStatus = 1;
}
#endif

INCLUDE_ASM("sound/bankmanager", UnAttach__13cBankInstance);
#ifdef SKIP_ASM
void cBankInstance::UnAttach()
{
    mBankStatus = 0;
    if (mBankHandle != -1) {
        SNDbankremove(mBankHandle);
        mBankHandle = -1;
    }
    mpMainMemData = 0;
    mMainMemDataSize = 0;
}
#endif

INCLUDE_ASM("sound/bankmanager", IsBankLoaded__13cBankInstancePc);
#ifdef SKIP_ASM
int cBankInstance::IsBankLoaded(char* pFilename)
{
    int status = mBankStatus;
    if (status != 1) {
        return 0;
    }
    if (strcmp(pFilename, mBankFilename) != 0) {
        status = 0;
    }
    return status;
}
#endif

INCLUDE_ASM("sound/bankmanager", OnBeginAsyncLoad__13cBankInstance);
#ifdef SKIP_ASM
void cBankInstance::OnBeginAsyncLoad()
{
    Unload();
    SharedUnload();
    mBankStatus = 2; // loading
    if (mAllocLocation == 2) {
        gpBankManager->pManager->SetSoundMemLoadLimits(mSoundMemHandle);
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", OnAsyncMainMemAlloc__13cBankInstanceii);
#ifdef SKIP_ASM
// Gives an asynchronous load its main memory: allocates it unless the bank already has some.
void* cBankInstance::OnAsyncMainMemAlloc(int size, int memflags)
{
    if (mAllocLocation == 0) {
        mpMainMemData = static_cast<char*>(MEM_alloc("DynamicSoundMem", size, memflags));
        mMainMemDataSize = size;
    }
    return mpMainMemData;
}
#endif

INCLUDE_ASM("sound/bankmanager", OnAsyncMainMemSize__13cBankInstance);
#ifdef SKIP_ASM
int cBankInstance::OnAsyncMainMemSize()
{
    return mMainMemDataSize;
}
#endif

INCLUDE_ASM("sound/bankmanager", OnEndAsyncLoad__13cBankInstancei17eAsyncSysEndStatePcPvi);
#ifdef SKIP_ASM
// The file name is copied even when the load failed.
void cBankInstance::OnEndAsyncLoad(int bankHandle, eAsyncSysEndState endState, char* pFilename, void* pBuffer,
                                   int size)
{
    gpBankManager->GetSoundManager()->RestoreSoundMemLoadLimits();
    mBankHandle = bankHandle;
    if (endState == keAsyncSysEndState_Complete) {
        mBankStatus = 1;
    } else {
        mBankStatus = 0;
    }
    strcpy(mBankFilename, pFilename);
}
#endif

INCLUDE_ASM("sound/bankmanager", __12cBankManagerii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cBankManager::cBankManager(int maxBanks, eSOUNDDEF_MODE mode) : cSoundSys(mode), cBankMonitor(mode)
{
    mMaxBanks = maxBanks;
    mBank = new ("BankInstances", 0, 0) cBankInstance[maxBanks];
    gpBankManager = this;
}
#endif

INCLUDE_ASM("sound/bankmanager", func_0028BB10);

INCLUDE_ASM("sound/bankmanager", BANK_SyncLoad__12cBankManageriPci);
#ifdef SKIP_ASM
// Loads the bank now, unless it's already loaded, cancelling any pending async load for it first.
void cBankManager::BANK_SyncLoad(int Bank, char* pFilename, int memflags)
{
    if (!mBank[Bank].IsBankLoaded(pFilename)) {
        ASYNCSYS_Cancel(Bank);
        mBank[Bank].SyncLoad(pFilename, memflags);
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_UnLoad__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::BANK_UnLoad(int Bank)
{
    mBank[Bank].Unload();
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_AsyncLoad__12cBankManageriPci);

INCLUDE_ASM("sound/bankmanager", BANK_AllocMem__12cBankManageriiii);
#ifdef SKIP_ASM
void cBankManager::BANK_AllocMem(int Bank, int mainMemSize, int soundMemSize, int memflags)
{
    mBank[Bank].AllocMem(mainMemSize, soundMemSize, memflags);
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_DeallocMem__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::BANK_DeallocMem(int Bank)
{
    mBank[Bank].DeallocMem();
}
#endif

INCLUDE_ASM("sound/bankmanager", func_0028BE08);

INCLUDE_ASM("sound/bankmanager", func_0028BE38);

INCLUDE_ASM("sound/bankmanager", BANK_Attach__12cBankManageriPci);
#ifdef SKIP_ASM
void cBankManager::BANK_Attach(int Bank, char* pMainMemData, int iMainMemSize)
{
    mBank[Bank].Attach(pMainMemData, iMainMemSize);
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_UnAttach__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::BANK_UnAttach(int Bank)
{
    mBank[Bank].UnAttach();
}
#endif

INCLUDE_ASM("sound/bankmanager", ASYNCSYS_OnBeginAsyncLoad__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::ASYNCSYS_OnBeginAsyncLoad(int userHandle)
{
    mBank[userHandle].OnBeginAsyncLoad();
}
#endif

INCLUDE_ASM("sound/bankmanager", ASYNCSYS_OnAsyncMainMemAlloc__12cBankManageriii);
#ifdef SKIP_ASM
// The async system asks for memory for a bank; userHandle is the bank index.
void* cBankManager::ASYNCSYS_OnAsyncMainMemAlloc(int userHandle, int size, int memflags)
{
    return mBank[userHandle].OnAsyncMainMemAlloc(size, memflags);
}
#endif

INCLUDE_ASM("sound/bankmanager", ASYNCSYS_OnAsyncMainMemSize__12cBankManageri);
#ifdef SKIP_ASM
int cBankManager::ASYNCSYS_OnAsyncMainMemSize(int userHandle)
{
    return mBank[userHandle].OnAsyncMainMemSize();
}
#endif

INCLUDE_ASM("sound/bankmanager", ASYNCSYS_OnEndAsyncLoad__12cBankManagerii17eAsyncSysEndStatePcPvi);
#ifdef SKIP_ASM
void cBankManager::ASYNCSYS_OnEndAsyncLoad(int userHandle, int handle, eAsyncSysEndState endState, char* pFilename,
                                           void* pBuffer, int size)
{
    mBank[userHandle].OnEndAsyncLoad(handle, endState, pFilename, pBuffer, size);
}
#endif

