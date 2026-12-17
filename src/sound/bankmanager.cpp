#include "common.h"
#include <string.h>
#include "realmem.h"
#include "filesys.h"
#include "sound/bankmanager.h"
#include "sound/soundsys.h"

INCLUDE_ASM("sound/bankmanager", __13cBankInstance);
#ifdef SKIP_ASM
cBankInstance::cBankInstance()
{
    mBankStatus = EMPTY;
    mBankHandle = -1;
    mAllocLocation = keSoundMemLocation_Dynamic;
    mSoundMemHandle = -1;
    mpMainMemData = 0;
    mMainMemDataSize = 0;
    mpNext = 0;
    mpPrev = 0;
    mBankFilename[0] = 0;
}
#endif

INCLUDE_ASM("sound/bankmanager", _$_13cBankInstance);
#ifdef SKIP_ASM
cBankInstance::~cBankInstance()
{
    Unload();
    UnshareBank();
    DeallocMem();
}
#endif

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
#ifdef SKIP_ASM
// Loads the bank file into the bank's memory and adds it to the sound library.
void cBankInstance::SyncLoad(char* Filename, int mainMemFlag)
{
    Unload();
    SharedUnload();
    char* data = 0;
    int size = 0;
    switch (mAllocLocation) {
    case keSoundMemLocation_Dynamic:
        data = FILE_loadsizez(Filename, &size, mainMemFlag);
        if (!data)
            return;
        break;
    case keSoundMemLocation_Sound:
        data = FILE_loadsizez(Filename, &size, 0x100);
        if (!data)
            return;
        break;
    case keSoundMemLocation_Main:
        if (!FILE_loadatz(Filename, mpMainMemData, mMainMemDataSize))
            return;
        size = mMainMemDataSize;
        data = mpMainMemData;
        break;
    }
    if (mAllocLocation == keSoundMemLocation_Sound) {
        gpBankManager->GetSoundManager()->SetSoundMemLoadLimits(mSoundMemHandle);
    }
    switch (SNDbankadd(&mBankHandle, data)) {
    case 7: {
        int newSize = SNDbankheadersize(mBankHandle);
        if (mAllocLocation == keSoundMemLocation_Sound) {
            SNDbankheadercopy(mpMainMemData, mBankHandle);
        } else {
            mpMainMemData = static_cast<char*>(MEM_alloc(Filename, newSize, 0));
            SNDbankheadercopy(mpMainMemData, mBankHandle);
            MEM_free(data);
            mMainMemDataSize = newSize;
        }
        mBankStatus = USED;
        break;
    }
    case 8:
        if (mAllocLocation == keSoundMemLocation_Dynamic) {
            mpMainMemData = data;
            mMainMemDataSize = size;
        }
        mBankStatus = USED;
        break;
    default:
        if (mAllocLocation != keSoundMemLocation_Main) {
            MEM_free(data);
        }
        mBankStatus = EMPTY;
        break;
    }
    gpBankManager->GetSoundManager()->RestoreSoundMemLoadLimits();
    strcpy(mBankFilename, Filename);
}
#endif

INCLUDE_ASM("sound/bankmanager", Unload__13cBankInstance);
#ifdef SKIP_ASM
// Removes a loaded bank and frees its main memory if the bank owns it there.
void cBankInstance::Unload()
{
    if (mBankStatus == USED) {
        mBankStatus = EMPTY;
        SNDbankremove(mBankHandle);
        mBankHandle = -1;
        if (mAllocLocation == keSoundMemLocation_Dynamic) {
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
    mAllocLocation = keSoundMemLocation_Main;
    if (soundMemSize != 0) {
        int handle = gpBankManager->GetSoundManager()->AllocSoundMem(soundMemSize);
        if (handle >= 0) {
            mSoundMemHandle = handle;
            mAllocLocation = keSoundMemLocation_Sound;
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
    if (mAllocLocation != keSoundMemLocation_Dynamic) {
        if (mAllocLocation == keSoundMemLocation_Sound) {
            gpBankManager->GetSoundManager()->DeallocSoundMem(mSoundMemHandle);
            mSoundMemHandle = -1;
        }
        MEM_free(mpMainMemData);
        mpMainMemData = 0;
        mMainMemDataSize = 0;
        mAllocLocation = keSoundMemLocation_Dynamic;
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", ShareBank__13cBankInstanceP13cBankInstance);
#ifdef SKIP_ASM
// Joins other's share ring and takes over its memory.
void cBankInstance::ShareBank(cBankInstance* other)
{
    if (other->mpNext != 0) {
        mpNext = other;
        mpPrev = other->mpPrev;
        other->mpPrev = this;
        mpPrev->mpNext = this;
    } else {
        other->mpNext = this;
        other->mpPrev = this;
        mpNext = other;
        mpPrev = other;
    }
    if (other->mAllocLocation != keSoundMemLocation_Dynamic) {
        mAllocLocation = other->mAllocLocation;
        mpMainMemData = other->mpMainMemData;
        mMainMemDataSize = other->mMainMemDataSize;
        mSoundMemHandle = other->mSoundMemHandle;
    }
}
#endif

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
    mAllocLocation = keSoundMemLocation_Dynamic;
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
    mBankStatus = USED;
}
#endif

INCLUDE_ASM("sound/bankmanager", UnAttach__13cBankInstance);
#ifdef SKIP_ASM
void cBankInstance::UnAttach()
{
    mBankStatus = EMPTY;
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
    mBankStatus = LOADING; // loading
    if (mAllocLocation == keSoundMemLocation_Sound) {
        gpBankManager->pManager->SetSoundMemLoadLimits(mSoundMemHandle);
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", OnAsyncMainMemAlloc__13cBankInstanceii);
#ifdef SKIP_ASM
// Gives an asynchronous load its main memory: allocates it unless the bank already has some.
void* cBankInstance::OnAsyncMainMemAlloc(int size, int memflags)
{
    if (mAllocLocation == keSoundMemLocation_Dynamic) {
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
void cBankInstance::OnEndAsyncLoad(int soundHandle, eAsyncSysEndState endState, char* pFilename, void* pBuffer,
                                   int dataSize)
{
    gpBankManager->GetSoundManager()->RestoreSoundMemLoadLimits();
    mBankHandle = soundHandle;
    if (endState == keAsyncSysEndState_Complete) {
        mBankStatus = USED;
    } else {
        mBankStatus = EMPTY;
    }
    strcpy(mBankFilename, pFilename);
}
#endif

INCLUDE_ASM("sound/bankmanager", __12cBankManagerii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cBankManager::cBankManager(int MaxBanks, eSOUNDDEF_MODE audioMode) : cSoundSys(audioMode), cBankMonitor(audioMode)
{
    mMaxBanks = MaxBanks;
    mBank = new ("BankInstances", 0, 0) cBankInstance[MaxBanks];
    gpBankManager = this;
}
#endif

INCLUDE_ASM("sound/bankmanager", _$_12cBankManager);
#ifdef SKIP_ASM
cBankManager::~cBankManager()
{
    gpBankManager = 0;
    delete[] mBank;
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_SyncLoad__12cBankManageriPci);
#ifdef SKIP_ASM
// Loads the bank now, unless it's already loaded, cancelling any pending async load for it first.
void cBankManager::BANK_SyncLoad(int Bank, char* Filename, int mainMemFlag)
{
    if (!mBank[Bank].IsBankLoaded(Filename)) {
        ASYNCSYS_Cancel(Bank);
        mBank[Bank].SyncLoad(Filename, mainMemFlag);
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
#ifdef SKIP_ASM
// Queues a background load of the bank, unless it's already loaded, cancelling any pending one first.
void cBankManager::BANK_AsyncLoad(int Bank, char* pFilename, int memflags)
{
    if (!mBank[Bank].IsBankLoaded(pFilename)) {
        ASYNCSYS_Cancel(Bank);
        ASYNCSYS_QueueLoad(Bank, pFilename, mBank[Bank].mAllocLocation, memflags);
    }
}
#endif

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

INCLUDE_ASM("sound/bankmanager", BANK_ShareBank__12cBankManagerii);
#ifdef SKIP_ASM
void cBankManager::BANK_ShareBank(int Bank, int otherBank)
{
    mBank[Bank].ShareBank(&mBank[otherBank]);
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_UnshareBank__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::BANK_UnshareBank(int Bank)
{
    mBank[Bank].UnshareBank();
}
#endif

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
void cBankManager::ASYNCSYS_OnEndAsyncLoad(int userHandle, int soundHandle, eAsyncSysEndState endState, char* pFilename,
                                           void* pBuffer, int dataSize)
{
    mBank[userHandle].OnEndAsyncLoad(soundHandle, endState, pFilename, pBuffer, dataSize);
}
#endif

INCLUDE_RODATA("sound/bankmanager", D_00482998);

INCLUDE_RODATA("sound/bankmanager", D_004829A8);

INCLUDE_RODATA("sound/bankmanager", D_004829B8);

