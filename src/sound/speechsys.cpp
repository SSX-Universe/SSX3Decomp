#include "common.h"
#include "sound/speechsys.h"
#include "sound/ssxaudio.h"
#include "sound/crowdsys.h"
#include "ai/rider.h"
#include "realmem.h"
#include "filesys.h"
#include "realtimer.h"
#include "bx/memman.h"
#include "bx/bxutil.h"
#include "debug.h"
#include <stdio.h>
#include <string.h>

extern const char D_004A3590[]; // "data/"
extern const char D_004832F8[]; // "%s%s%s.dat"

// A cSpeechSys monitor callback as the cController member pointer MONITOR_Create takes: converting it adds the
// offset of cSpeechSys in cController (0x5560) to the pointer's delta, as retail's constants have.
#define SPEECH_CALLBACK(method)                                                                                    \
    reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(                                       \
        static_cast<int (cController::*)(cMonitorInstance*)>(&cSpeechSys::method))

INCLUDE_ASM("sound/speechsys", findSpeechBank__Fi);
#ifdef SKIP_ASM
int findSpeechBank(int request)
{
    int result;
    if (!gSpeechEnabled)
        result = gpSpeechSys->SPEECH_FindBank(request);
    else
        result = -1;
    return result;
}
#endif

INCLUDE_ASM("sound/speechsys", __11cSpeechBank);
#ifdef SKIP_ASM
cSpeechBank::cSpeechBank()
{
    mOwnsData = 0;
    mBank = -1;
    mData = 0;
    mName[0] = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", _$_11cSpeechBank);
#ifdef SKIP_ASM
cSpeechBank::~cSpeechBank()
{
    SPCH_FreeBank(mBank);
    if (mOwnsData)
        MEM_free(mData);
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int cSpeechInstance::mNumTotalBanks = 0;
int gSpeechEnabled = 0;
#endif

INCLUDE_ASM("sound/speechsys", LoadSpeechBank__FPCciPv);
#ifdef SKIP_ASM
cSpeechBank* LoadSpeechBank(const char* name, int unknown, void* data)
{
    char path[0x50];
    bool ownsData = data == 0;
    sprintf(path, "%s.hdr", name);
    if (!data) {
        if (!BXFILE_exists(path))
            return 0;
        data = FILE_load(path, 0);
    }
    cSpeechBank* bank = new ("SpeechBank", 0, 0) cSpeechBank;
    bank->mOwnsData = ownsData;
    bank->mData = data;
    bank->mBank = SPCH_AddBank(data);
    strcpy(bank->mName, name);
    char* slash = strrchr(bank->mName, '\\');
    if (!slash)
        bank->mBaseName = bank->mName;
    else
        bank->mBaseName = slash + 1;
    return bank;
}
#endif

INCLUDE_ASM("sound/speechsys", IsBank__11cSpeechBanki);
#ifdef SKIP_ASM
bool cSpeechBank::IsBank(int bank)
{
    return bank == mBank;
}
#endif

INCLUDE_ASM("sound/speechsys", __15cSpeechInstanceiiiiii);
#ifdef SKIP_ASM
cSpeechInstance::cSpeechInstance(int index, int stream, int unknown1, int unknown2, int unknown3, int unknown4)
{
    mStream = stream;
    mChooseNext = 1;
    Unknown008 = unknown4;
    mIndex = index;
    mNumSlots = 0;
    mNumBanks = 0;
    Unknown8C4 = 0;
    mPriority = 0;
    mPosition = 0;
    mPtr = 0;
    mRadius = 0;
    Unknown00C[0] = 0;
    for (int i = 0; i < 4; i++) {
        mSlots[i].mData = 0;
        mSlots[i].mLoaded = 0;
    }
    // unknown2 is the stream's volume control
    gpSpeechSys->STREAM_Create(mStream, reinterpret_cast<float*>(unknown2), 0, 0x20000);
    LoadConfig(index, unknown1, unknown3);
}
#endif

INCLUDE_ASM("sound/speechsys", _$_15cSpeechInstance);
#ifdef SKIP_ASM
cSpeechInstance::~cSpeechInstance()
{
    int i;
    for (i = 0; i < mNumBanks; i++) {
        if (mBanks[i])
            delete mBanks[i];
    }
    mNumTotalBanks -= mNumBanks;
    for (i = 0; i < mNumSlots; i++) {
        for (int j = 0; j < 2; j++) {
            if (mSlotData[i][j])
                MEM_free(mSlotData[i][j]);
        }
        if (mSlots[i].mLoaded) {
            MEM_free(mSlots[i].mData);
            mSlots[i].mLoaded = 0;
            mSlots[i].mData = 0;
        }
    }
    gpSpeechSys->STREAM_Destroy(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", Update__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::Update(int index)
{
    if (IsReady()) {
        if (mChooseNext) {
            gpSpeechSys->UpdateQueuedSpeech();
            if (SPCH_Choose(index))
                mChooseNext = 0;
        } else {
            SPCH_Play(index);
            mChooseNext = 1;
        }
    } else {
        mChooseNext = 1;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", Choose__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::Choose(int value)
{
    if (SPCH_Choose(value))
        mChooseNext = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", LoadSlot__15cSpeechInstanceiPcii);
#ifdef SKIP_ASM
int cSpeechInstance::LoadSlot(int unknown1, char* path, int index, int unknown2)
{
    int slot = 0;
    if (!unknown1)
        slot++;
    mSlotData[mNumSlots][slot] = FILE_loadz(path, 0);
    if (mSlotData[mNumSlots][slot]) {
        char directory[0x60];
        directory[0] = 0;
        if (unknown1) {
            sprintf(path, "%seventdat\\events.evt", mBasePath);
            const char* file = path;
            int length = strlen(path);
            for (int i = 0; i < length; i++) {
                if (path[i] == '|') {
                    int n = i + 1;
                    file = path + n;
                    strncpy(directory, path, n);
                    directory[n] = 0;
                    break;
                }
            }
            mSlots[mNumSlots].mData = BIG_locate(mSlotData[mNumSlots][slot], file);
            mSlots[mNumSlots].mLoaded = 0;
            if (!mSlots[mNumSlots].mData) {
                MEM_free(mSlotData[mNumSlots][slot]);
                mSlotData[mNumSlots][slot] = 0;
                return 0;
            }
            SPCH_AddEventDB(mSlots[mNumSlots].mData, index);
        } else {
            directory[1] = 0;
            directory[0] = '|';
        }
        int count = BIG_count(mSlotData[mNumSlots][slot]);
        for (int i = 0; i < count; i++) {
            char bank[0x60];
            int offset;
            char* name = BIG_locateentryz(mSlotData[mNumSlots][slot], 0, i, &offset, 0);
            char* data = static_cast<char*>(mSlotData[mNumSlots][slot]) + offset;
            if (data != mSlots[mNumSlots].mData) {
                sprintf(bank, "%s%s", directory, name);
                int length = strlen(bank);
                bank[length - 4] = 0;
                int end = length - 4;
                while (bank[end] != '\\' && end >= 0)
                    end--;
                AddBank(bank, reinterpret_cast<int>(bank + end + 1), data);
            }
        }
    } else {
        sprintf(path, "%seventdat\\events.evt", mBasePath);
        mSlots[mNumSlots].mData = FILE_loadz(path, 0);
        if (!mSlots[mNumSlots].mData)
            return 0;
        mSlots[mNumSlots].mLoaded = 1;
        SPCH_AddEventDB(mSlots[mNumSlots].mData, index);
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/speechsys", LoadConfig__15cSpeechInstanceiii);
#ifdef SKIP_ASM
void cSpeechInstance::LoadConfig(int index, int unknown1, int unknown2)
{
    FileParser file(kpSpeechConfigFilename, 0x100);
    if (file.FindPartialSection(reinterpret_cast<const char*>(unknown1))) {
        file.SkipSectionNames();
        char value[0x100];
        char bigFile[0x40];
        char bankPath[0x80];
        char bankName[0x60];
        while (!file.IsEOF()) {
            char* key = file.GetName();
            if (strcasecmp("BIGFILE", key) == 0) {
                file.AssignString("BIGFILE", bigFile);
                gpSpeechSys->STREAM_SetBigFile(mStream, bigFile);
            }
            if (strcasecmp("BASEPATH", key) == 0) {
                file.AssignString("BASEPATH", mBasePath);
                sprintf(value, "%sheaders.big", mBasePath);
                if (!LoadSlot(1, value, index, unknown1))
                    break;
                if (unknown2) {
                    sprintf(value, "%slanghead.big", mBasePath);
                    LoadSlot(0, value, index, unknown1);
                }
                mNumSlots++;
            }
            if (strcasecmp("BANK", key) == 0) {
                // Retail reads the value into one buffer and formats the other.
                file.AssignString("BANK", value);
                sprintf(bankPath, "%s%s", mBasePath, bankName);
                AddBank(bankPath, reinterpret_cast<int>(bankName), 0);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", IsReady__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::IsReady()
{
    int state = gpSpeechSys->STREAM_Requests(mStream);
    if (state == 0)
        return 1;
    if (state == 1) {
        if (gpSpeechSys->STREAM_Playing(mStream))
        {
            bool soon = static_cast<int>(gpSpeechSys->STREAM_TimeRemaining(mStream)) < 500;
            int result = 0;
            if (soon)
                result = state;
            return result;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", Purge__15cSpeechInstance);
#ifdef SKIP_ASM
void cSpeechInstance::Purge()
{
    gpSpeechSys->STREAM_Purge(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", AddBank__15cSpeechInstancePCciPv);
#ifdef SKIP_ASM
void cSpeechInstance::AddBank(const char* name, int unknown, void* data)
{
    mBanks[mNumBanks] = LoadSpeechBank(name, unknown, data);
    if (mBanks[mNumBanks]) {
        mNumBanks++;
        mNumTotalBanks++;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", GetLanguageFromName__FPCc);
#ifdef SKIP_ASM
int GetLanguageFromName(const char* name)
{
    int language = 0;
    int length = strlen(name);
    if (name[length - 4] == '_') {
        if (name[length - 3] == 'e' && name[length - 2] == 'n' && name[length - 1] == 'g') {
            language = 1;
        } else if (name[length - 3] == 'f' && name[length - 2] == 'r' && name[length - 1] == 'n') {
            language = 2;
        } else if (name[length - 3] == 'g' && name[length - 2] == 'r' && name[length - 1] == 'm') {
            language = 3;
        } else if (name[length - 3] == 's' && name[length - 2] == 'p') {
            language = 4;
            if (name[length - 1] != 'n')
                language = 0;
        }
    }
    return language;
}
#endif

INCLUDE_ASM("sound/speechsys", FindBank__15cSpeechInstancei);
#ifdef SKIP_ASM
int cSpeechInstance::FindBank(int unknown)
{
    const SPCHType_SampleRequestData* request = reinterpret_cast<const SPCHType_SampleRequestData*>(unknown);
    int bank = -1;
    if (mBanks[request->bankNum]->IsBank(request->bankNum)) {
        bank = request->bankNum;
    } else {
        for (int i = 0; i < mNumBanks; i++) {
            if (mBanks[i]->IsBank(request->bankNum)) {
                bank = i;
            }
        }
    }
    if (bank >= 0 && gpSpeechSys->SPEECH_PlayEntry(mIndex, request->eventSpec.eventID)) {
        char path[0x100];
        int lang = GetLanguageFromName(mBanks[bank]->mName);
        sprintf(path, D_004832F8, D_004A3590, gpSpeechSys->mBigFiles[lang], mBanks[bank]->mName);
        int identifier = gpSpeechSys->GetSpeechVolumeIdentifier(mIndex, mBanks[bank]->mBaseName);
        int delay = static_cast<int>(gpSpeechSys->STREAM_TimeRemaining(mStream));
        if (gpSpeechSys->STREAM_Requests(mStream)) {
            int handle;
            if (gpSpeechSys->STREAM_Playing(mStream)) {
                handle = gpSpeechSys->PlayPositional(mStream, path, request->sampleOffset, reinterpret_cast<t4Vector*>(mPosition),
                                                  -1, reinterpret_cast<void*>(mPtr), mRadius, mTwoPlayerPan,
                                                  mTwoPlayerSide);
                if (handle >= 0) {
                    gpSpeechSys->MONITOR_Create(
                        delay,
                        SPEECH_CALLBACK(SPEECH_SampleChangeCallback),
                        this, handle, identifier, 0, 0);
                }
                return handle;
            } else {
                handle = gpSpeechSys->PlayPositional(mStream, path, request->sampleOffset, reinterpret_cast<t4Vector*>(mPosition),
                                                  -1, reinterpret_cast<void*>(mPtr), mRadius, mTwoPlayerPan,
                                                  mTwoPlayerSide);
                if (handle >= 0) {
                    gpSpeechSys->MONITOR_Create(
                        200,
                        SPEECH_CALLBACK(SPEECH_StreamEndCallback),
                        this, handle, identifier, 0, 0);
                }
            }
            return handle;
        }
        float* volume = gpSpeechSys->UpdateSpeechVolume(mIndex, identifier, mPtr);
        if (volume) {
            gpSpeechSys->STREAM_SetVolControl(mStream, volume);
        }
        return gpSpeechSys->PlayPositional(mStream, path, request->sampleOffset, reinterpret_cast<t4Vector*>(mPosition),
                                        mPriority, reinterpret_cast<void*>(mPtr), mRadius, mTwoPlayerPan, mTwoPlayerSide);
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", IsPlaying__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::IsPlaying()
{
    return gpSpeechSys->STREAM_Playing(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", SetUnknown8C4__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::SetUnknown8C4(int value)
{
    Unknown8C4 = value;
}
#endif

INCLUDE_ASM("sound/speechsys", SetPriority__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::SetPriority(int value)
{
    mPriority = value;
}
#endif

INCLUDE_ASM("sound/speechsys", __10cSpeechSysiii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cSpeechSys::cSpeechSys(int maxBanks, int numStreams, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode), cStreamSys(maxBanks, numStreams, mode)
{
    mCallbackIndex = -1;
    mBankMem = 0;
    mQueueSpeechCallback = 0;
    gpSpeechSys = this;
    mSpeechInstance = new ("mSpeechInstance", 0, 0) cSpeechInstance*[2];
    for (int i = 0; i < 2; i++) {
        mSpeechInstance[i] = 0;
    }
    SPEECH_ClearEntries();
    strcpy(mBigFiles[0], "audio/speech.big");
    strcpy(mBigFiles[1], "audio/english.big");
    strcpy(mBigFiles[2], "audio/french.big");
    strcpy(mBigFiles[3], "audio/german.big");
    strcpy(mBigFiles[4], "audio/spanish.big");
}
#endif

INCLUDE_ASM("sound/speechsys", _$_10cSpeechSys);
#ifdef SKIP_ASM
cSpeechSys::~cSpeechSys()
{
    delete[] mSpeechInstance;
    gpSpeechSys = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Update__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Update()
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i])
            mSpeechInstance[i]->Update(i);
    }
    SPEECH_UpdateEntries();
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Init__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Init()
{
    int sampleDataRate = SPCH_GetSampleDataRate(0x5622, 0x10, 1);
    int random = SndRand();
    bxLogPrint("SPCH_Init: rNum=%d\n", random);
    SPCH_Init(findSpeechBank, random, sampleDataRate);
    int size = SPCH_GetBankPtrMemSize(500);
    mBankMem = MEM_alloc("bank mem", size, 0);
    SPCH_InitBankMem(500, mBankMem);
    SPCH_GetExtVecs()->spchGetTick = TIMER_gettick;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Deinit__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Deinit()
{
    for (int i = 0; i < 2; i++) {
        delete mSpeechInstance[i];
        mSpeechInstance[i] = 0;
    }
    SPCH_Deinit();
    MEM_free(mBankMem);
    mBankMem = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_IsReady__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_IsReady(int index)
{
    if (mSpeechInstance[index])
        return mSpeechInstance[index]->IsReady();
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_CreateChannel__10cSpeechSysiiiiii);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_CreateChannel(int index, int stream, int unknown1, int unknown2, int unknown3, int unknown4)
{
    mSpeechInstance[index] = new ("SpeechInstance", 0, 0)
        cSpeechInstance(index, stream, unknown1, unknown2, unknown3, unknown4);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_LoadConfig__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_LoadConfig(int index, int unknown)
{
    if (mSpeechInstance[index])
        mSpeechInstance[index]->LoadConfig(index, unknown, 0);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_FindBank__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_FindBank(int unknown)
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            int result = mSpeechInstance[i]->FindBank(unknown);
            if (result >= 0) {
                if (mCallbackIndex == i)
                    mQueueSpeechCallback(result);
                return result;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_SetUnknown8C4__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_SetUnknown8C4(int index, int value)
{
    if (mSpeechInstance[index])
        mSpeechInstance[index]->SetUnknown8C4(value);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_SetPriority__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_SetPriority(int index, int value)
{
    if (mSpeechInstance[index])
        mSpeechInstance[index]->SetPriority(value);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_SetRequest__10cSpeechSysiiPFi_vif);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_SetRequest(int index, int unknown1, void (*callback)(int), int unknown2, float unknown3)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->mPosition = unknown1;
        if (unknown3 > 0.0f)
            mSpeechInstance[index]->mRadius = unknown3;
        mSpeechInstance[index]->mPtr = unknown2;
        if (callback) {
            mQueueSpeechCallback = callback;
            mCallbackIndex = index;
        }
        SPCH_Play(index);
        mCallbackIndex = -1;
        mQueueSpeechCallback = 0;
        mSpeechInstance[index]->mRadius = 0.0f;
        mSpeechInstance[index]->mPosition = 0;
        mSpeechInstance[index]->mPtr = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_ClearRequests__10cSpeechSysi);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_ClearRequests(int index)
{
    if (mSpeechInstance[index]) {
        gSpeechEnabled = 1;
        for (int i = 0; i < 4; i++)
            SPEECH_SetRequest(index, 0, 0, 0, 0.0f);
        gSpeechEnabled = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Purge__FPvi);
#ifdef SKIP_ASM
void SPEECH_Purge(void* speech, int index)
{
    cSpeechSys* sys = static_cast<cSpeechSys*>(speech);
    if (sys->mSpeechInstance[index])
        sys->mSpeechInstance[index]->Purge();
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_IsPlaying__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_IsPlaying(int index)
{
    if (mSpeechInstance[index])
        return mSpeechInstance[index]->IsPlaying();
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_GetStreamHandle__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_GetStreamHandle(int index)
{
    if (mSpeechInstance[index])
        return mSpeechInstance[index]->mStream;
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_ReleaseHoldCallback__10cSpeechSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_ReleaseHoldCallback(cMonitorInstance* instance)
{
    return STREAM_ReleaseHoldCallback(instance);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_SampleChangeCallback__10cSpeechSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_SampleChangeCallback(cMonitorInstance* instance)
{
    cSpeechInstance* channel = static_cast<cSpeechInstance*>(instance->mPtr);
    if (STREAM_GetCurrActiveSampleHandle(gpSpeechSys->SPEECH_GetStreamHandle(channel->mIndex)) != instance->mData1) {
        gpSpeechSys->MONITOR_Create(
            200, SPEECH_CALLBACK(SPEECH_StreamEndCallback),
            instance->mPtr, instance->mData1, instance->mData2, 0, 0);
        return 1;
    }
    if (instance->mData2 != -1) {
        float* volume = UpdateSpeechVolume(channel->mIndex, instance->mData2, channel->mPtr);
        if (volume)
            STREAM_SetVolControl(channel->mStream, volume);
    }
    return SPEECH_ReleaseHoldCallback(instance);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_StreamEndCallback__10cSpeechSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_StreamEndCallback(cMonitorInstance* instance)
{
    cSpeechInstance* channel = static_cast<cSpeechInstance*>(instance->mPtr);
    if (STREAM_Requests(channel->mStream) - 1 > 0) {
        if (STREAM_Playing(channel->mStream) != 0) {
            float remaining = STREAM_TimeRemaining(channel->mStream);
            cBankMonitor& monitor = *gpSpeechSys;
            monitor.MONITOR_Create(
                static_cast<int>(remaining),
                SPEECH_CALLBACK(SPEECH_SampleChangeCallback),
                channel, instance->mData1, instance->mData2, 0, 0);
            return 1;
        }
        int stream = gpSpeechSys->SPEECH_GetStreamHandle(channel->mIndex);
        if (STREAM_GetCurrActiveSampleHandle(stream) != instance->mData1) {
            return 0;
        }
        return SPEECH_SampleChangeCallback(instance);
    }
    return SPEECH_SampleChangeCallback(instance);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_ClearEntries__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_ClearEntries()
{
    for (int i = 9; i >= 0; i--)
        mEntries[i].mActive = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_AddEntry__10cSpeechSysiiiifib);
#ifdef SKIP_ASM
// Adds a speech entry for channel/id in the first free slot (0 if there is none); an entry already there is
// refreshed (its timer reset) when refresh is set.
int cSpeechSys::SPEECH_AddEntry(int channel, int id, int unknown3, int unknown4, float unknown5, int unknown6,
                                     bool refresh)
{
    tSpeechEntry* entries = mEntries;
    int freeIndex = -1;
    for (int i = 0; i < 10; i++) {
        if (mEntries[i].mActive) {
            if (mEntries[i].mChannel == channel && mEntries[i].mEventID == id) {
                if (!refresh) {
                    return 0;
                }
                mEntries[i].mTimer = 180;
                return 1;
            }
        } else if (freeIndex == -1) {
            freeIndex = i;
        }
    }
    if (freeIndex == -1) {
        return 0;
    }
    tSpeechEntry* entry = entries + freeIndex;
    entry->mActive = 1;
    mEntries[freeIndex].mTimer = 180;
    mEntries[freeIndex].mChannel = channel;
    mEntries[freeIndex].mEventID = id;
    mEntries[freeIndex].mRider = reinterpret_cast<cRider*>(unknown3);
    mEntries[freeIndex].mPtr = unknown4;
    mEntries[freeIndex].mRadius = unknown5;
    mEntries[freeIndex].mCallback = reinterpret_cast<void (*)(int)>(unknown6);
    return 1;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_PlayEntry__10cSpeechSysii);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_PlayEntry(int channel, int id)
{
    for (int i = 0; i < 10; i++) {
        if (mEntries[i].mActive && mEntries[i].mChannel == channel && mEntries[i].mEventID == id) {
            const t4Vector* position = 0;
            int human = 0;
            int view = -1;
            if (mEntries[i].mRider) {
                position = &mEntries[i].mRider->getPosition();
                human = mEntries[i].mRider->isHuman();
                view = mEntries[i].mRider->ViewIndex;
            }
            mSpeechInstance[channel]->mPosition = reinterpret_cast<int>(position);
            mSpeechInstance[channel]->mTwoPlayerPan = human;
            mSpeechInstance[channel]->mTwoPlayerSide = view;
            mSpeechInstance[channel]->mRadius = mEntries[i].mRadius;
            mSpeechInstance[channel]->mPtr = mEntries[i].mPtr;
            void (*callback)(int) = mEntries[i].mCallback;
            if (callback) {
                mQueueSpeechCallback = callback;
                mCallbackIndex = channel;
            } else {
                mQueueSpeechCallback = 0;
                mCallbackIndex = -1;
            }
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_RemoveEntry__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_RemoveEntry(int channel, int value)
{
    for (int i = 0; i < 10; i++) {
        if (mEntries[i].mActive && mEntries[i].mChannel == channel && mEntries[i].mEventID == value) {
            mQueueSpeechCallback = 0;
            mCallbackIndex = -1;
            mSpeechInstance[channel]->mRadius = 0;
            mSpeechInstance[channel]->mPosition = 0;
            mSpeechInstance[channel]->mPtr = 0;
            mEntries[i].mActive = 0;
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_UpdateEntries__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_UpdateEntries()
{
    for (int i = 0; i < 10; i++) {
        if (mEntries[i].mActive && --mEntries[i].mTimer <= 0)
            mEntries[i].mActive = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Choose__10cSpeechSysi);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Choose(int index)
{
    mSpeechInstance[index]->Choose(index);
}
#endif

INCLUDE_RODATA("sound/speechsys", D_004832B0);

INCLUDE_RODATA("sound/speechsys", D_004832C0);

INCLUDE_RODATA("sound/speechsys", D_004832D8);

INCLUDE_RODATA("sound/speechsys", D_004832E8);

INCLUDE_RODATA("sound/speechsys", D_004832F8);

INCLUDE_RODATA("sound/speechsys", D_00483308);

INCLUDE_RODATA("sound/speechsys", D_00483318);

INCLUDE_RODATA("sound/speechsys", D_00483330);

INCLUDE_RODATA("sound/speechsys", D_00483348);

INCLUDE_RODATA("sound/speechsys", D_00483360);

INCLUDE_RODATA("sound/speechsys", D_00483378);

INCLUDE_RODATA("sound/speechsys", D_00483390);

INCLUDE_RODATA("sound/speechsys", D_004833A8);

INCLUDE_RODATA("sound/speechsys", D_004833B8);

