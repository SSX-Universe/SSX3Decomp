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

INCLUDE_ASM("sound/speechsys", func_002AF960__FPCciPv);
#ifdef SKIP_ASM
cSpeechBank* func_002AF960(const char* name, int unknown, void* data)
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

INCLUDE_ASM("sound/speechsys", func_002AFA58__11cSpeechBanki);
#ifdef SKIP_ASM
bool cSpeechBank::func_002AFA58(int bank)
{
    return bank == mBank;
}
#endif

INCLUDE_ASM("sound/speechsys", __15cSpeechInstanceiiiiii);
#ifdef SKIP_ASM
cSpeechInstance::cSpeechInstance(int index, int stream, int unknown1, int unknown2, int unknown3, int unknown4)
{
    mStream = stream;
    Unknown900 = 1;
    Unknown008 = unknown4;
    mIndex = index;
    mNumSlots = 0;
    mNumBanks = 0;
    Unknown8C4 = 0;
    Unknown8C8 = 0;
    Unknown8CC = 0;
    Unknown8D0 = 0;
    Unknown8F4 = 0;
    Unknown00C[0] = 0;
    for (int i = 0; i < 4; i++) {
        mSlots[i].mData = 0;
        mSlots[i].mLoaded = 0;
    }
    // unknown2 is the stream's volume control
    D_004A37B4->STREAM_Create(mStream, reinterpret_cast<float*>(unknown2), 0, 0x20000);
    func_002B0088(index, unknown1, unknown3);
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
    D_004A37B8 -= mNumBanks;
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
    D_004A37B4->STREAM_Destroy(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002AFC88__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002AFC88(int index)
{
    if (func_002B0290()) {
        if (Unknown900) {
            D_004A37B4->unknownSlot4();
            if (SPCH_Choose(index))
                Unknown900 = 0;
        } else {
            SPCH_Play(index);
            Unknown900 = 1;
        }
    } else {
        Unknown900 = 1;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_002AFD10__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002AFD10(int value)
{
    if (SPCH_Choose(value))
        Unknown900 = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002AFD40__15cSpeechInstanceiPcii);
#ifdef SKIP_ASM
// 98.33%: two argument set-up orders differ (docs/problematic_functions.md).
int cSpeechInstance::func_002AFD40(int unknown1, char* path, int index, int unknown2)
{
    void* archive = FILE_loadz(path, 0);
    int slot;
    if (unknown1)
        slot = 0;
    else
        slot = 1;
    mSlotData[mNumSlots][slot] = archive;
    if (mSlotData[mNumSlots][slot]) {
        char directory[0x60];
        directory[0] = 0;
        if (unknown1) {
            sprintf(path, "%seventdat\\events.evt", mBasePath);
            const char* file = path;
            int length = strlen(path);
            for (int i = 0; i < length; i++) {
                if (path[i] == '|') {
                    i++;
                    strncpy(directory, path, i);
                    file = path + i;
                    directory[i] = 0;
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
                int length = strlen(bank) - 4;
                bank[length] = 0;
                int end;
                end = length;
                if (end >= 0) {
                    do {
                        if (bank[--end] == '\\')
                            break;
                    } while (end >= 0);
                }
                func_002B0348(bank, reinterpret_cast<int>(bank + end + 1), data);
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

INCLUDE_ASM("sound/speechsys", func_002B0088__15cSpeechInstanceiii);
#ifdef SKIP_ASM
void cSpeechInstance::func_002B0088(int index, int unknown1, int unknown2)
{
    FileParser file(D_004A37B0, 0x100);
    if (file.func_002A7C68(reinterpret_cast<const char*>(unknown1))) {
        file.func_002A7A20();
        char value[0x100];
        char bigFile[0x40];
        char bankPath[0x80];
        char bankName[0x60];
        while (!file.IsEOF()) {
            char* key = file.GetName();
            if (strcasecmp("BIGFILE", key) == 0) {
                file.AssignString("BIGFILE", bigFile);
                D_004A37B4->STREAM_SetBigFile(mStream, bigFile);
            }
            if (strcasecmp("BASEPATH", key) == 0) {
                file.AssignString("BASEPATH", mBasePath);
                sprintf(value, "%sheaders.big", mBasePath);
                if (!func_002AFD40(1, value, index, unknown1))
                    break;
                if (unknown2) {
                    sprintf(value, "%slanghead.big", mBasePath);
                    func_002AFD40(0, value, index, unknown1);
                }
                mNumSlots++;
            }
            if (strcasecmp("BANK", key) == 0) {
                // Retail reads the value into one buffer and formats the other.
                file.AssignString("BANK", value);
                sprintf(bankPath, "%s%s", mBasePath, bankName);
                func_002B0348(bankPath, reinterpret_cast<int>(bankName), 0);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0290__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::func_002B0290()
{
    int state = D_004A37B4->STREAM_Requests(mStream);
    if (state == 0)
        return 1;
    if (state == 1) {
        if (D_004A37B4->STREAM_Playing(mStream))
        {
            bool soon = static_cast<int>(D_004A37B4->STREAM_TimeRemaining(mStream)) < 500;
            int result = 0;
            if (soon)
                result = state;
            return result;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0320__15cSpeechInstance);
#ifdef SKIP_ASM
void cSpeechInstance::func_002B0320()
{
    D_004A37B4->STREAM_Purge(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0348__15cSpeechInstancePCciPv);
#ifdef SKIP_ASM
void cSpeechInstance::func_002B0348(const char* name, int unknown, void* data)
{
    mBanks[mNumBanks] = func_002AF960(name, unknown, data);
    if (mBanks[mNumBanks]) {
        mNumBanks++;
        D_004A37B8++;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B03B8__FPCc);
#ifdef SKIP_ASM
int func_002B03B8(const char* name)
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

INCLUDE_ASM("sound/speechsys", func_002B04D8__15cSpeechInstancei);
#ifdef SKIP_ASM
// Equivalent, 99.12%: same code and size; retail holds the speech pointer in t0 and loads request->sampleOffset
// earlier for the three unknownSlot1 calls, registers and load order only.
int cSpeechInstance::func_002B04D8(int unknown)
{
    int bank = -1;
    const SPCHType_SampleRequestData* request = reinterpret_cast<const SPCHType_SampleRequestData*>(unknown);
    if (mBanks[request->bankNum]->func_002AFA58(request->bankNum)) {
        bank = request->bankNum;
    } else {
        for (int i = 0; i < mNumBanks; i++) {
            if (mBanks[i]->func_002AFA58(request->bankNum)) {
                bank = i;
            }
        }
    }
    if (bank >= 0 && D_004A37B4->func_002B1520(mIndex, request->eventSpec.eventID)) {
        char path[0x100];
        int lang = func_002B03B8(mBanks[bank]->mName);
        sprintf(path, D_004832F8, D_004A3590, D_004A37B4->mBigFiles[lang], mBanks[bank]->mName);
        int identifier = D_004A37B4->GetSpeechVolumeIdentifier(mIndex, mBanks[bank]->mBaseName);
        int delay = static_cast<int>(D_004A37B4->STREAM_TimeRemaining(mStream));
        if (D_004A37B4->STREAM_Requests(mStream)) {
            int handle;
            if (D_004A37B4->STREAM_Playing(mStream)) {
                handle = D_004A37B4->unknownSlot1(mStream, path, request->sampleOffset, reinterpret_cast<t4Vector*>(Unknown8CC),
                                                  -1, reinterpret_cast<void*>(Unknown8D0), Unknown8F4, Unknown8F8,
                                                  Unknown8FC);
                if (handle >= 0) {
                    D_004A37B4->MONITOR_Create(
                        delay,
                        reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSpeechSys::func_002B1268),
                        this, handle, identifier, 0, 0);
                }
                return handle;
            } else {
                handle = D_004A37B4->unknownSlot1(mStream, path, request->sampleOffset, reinterpret_cast<t4Vector*>(Unknown8CC),
                                                  -1, reinterpret_cast<void*>(Unknown8D0), Unknown8F4, Unknown8F8,
                                                  Unknown8FC);
                if (handle >= 0) {
                    D_004A37B4->MONITOR_Create(
                        200,
                        reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSpeechSys::func_002B1348),
                        this, handle, identifier, 0, 0);
                }
            }
            return handle;
        }
        float* volume = D_004A37B4->UpdateSpeechVolume(mIndex, identifier, Unknown8D0);
        if (volume) {
            D_004A37B4->STREAM_SetVolControl(mStream, volume);
        }
        return D_004A37B4->unknownSlot1(mStream, path, request->sampleOffset, reinterpret_cast<t4Vector*>(Unknown8CC),
                                        Unknown8C8, reinterpret_cast<void*>(Unknown8D0), Unknown8F4, Unknown8F8, Unknown8FC);
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B07C0__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::func_002B07C0()
{
    return D_004A37B4->STREAM_Playing(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B07E8__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002B07E8(int value)
{
    Unknown8C4 = value;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B07F0__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002B07F0(int value)
{
    Unknown8C8 = value;
}
#endif

INCLUDE_ASM("sound/speechsys", __10cSpeechSysiii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cSpeechSys::cSpeechSys(int maxBanks, int numStreams, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode), cStreamSys(maxBanks, numStreams, mode)
{
    mCallbackIndex = -1;
    mBankMem = 0;
    mCallback = 0;
    D_004A37B4 = this;
    mChannels = new ("mSpeechInstance", 0, 0) cSpeechInstance*[2];
    for (int i = 0; i < 2; i++) {
        mChannels[i] = 0;
    }
    func_002B1428();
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
    delete[] mChannels;
    D_004A37B4 = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0C78__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::func_002B0C78()
{
    for (int i = 0; i < 2; i++) {
        if (mChannels[i])
            mChannels[i]->func_002AFC88(i);
    }
    func_002B1720();
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0CE0__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::func_002B0CE0()
{
    int sampleDataRate = SPCH_GetSampleDataRate(0x5622, 0x10, 1);
    int random = SndRand();
    bxLogPrint("SPCH_Init: rNum=%d\n", random);
    SPCH_Init(func_002AF8A8, random, sampleDataRate);
    int size = SPCH_GetBankPtrMemSize(500);
    mBankMem = MEM_alloc("bank mem", size, 0);
    SPCH_InitBankMem(500, mBankMem);
    SPCH_GetExtVecs()->spchGetTick = TIMER_gettick;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0DA0__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::func_002B0DA0()
{
    for (int i = 0; i < 2; i++) {
        delete mChannels[i];
        mChannels[i] = 0;
    }
    SPCH_Deinit();
    MEM_free(mBankMem);
    mBankMem = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0E28__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::func_002B0E28(int index)
{
    if (mChannels[index])
        return mChannels[index]->func_002B0290();
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0E60__10cSpeechSysiiiiii);
#ifdef SKIP_ASM
void cSpeechSys::func_002B0E60(int index, int stream, int unknown1, int unknown2, int unknown3, int unknown4)
{
    mChannels[index] = new ("SpeechInstance", 0, 0)
        cSpeechInstance(index, stream, unknown1, unknown2, unknown3, unknown4);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0F10__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::func_002B0F10(int index, int unknown)
{
    if (mChannels[index])
        mChannels[index]->func_002B0088(index, unknown, 0);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0F48__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::func_002B0F48(int unknown)
{
    for (int i = 0; i < 2; i++) {
        if (mChannels[i]) {
            int result = mChannels[i]->func_002B04D8(unknown);
            if (result >= 0) {
                if (mCallbackIndex == i)
                    mCallback(result);
                return result;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B0FE8__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::func_002B0FE8(int index, int value)
{
    if (mChannels[index])
        mChannels[index]->func_002B07E8(value);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1020__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::func_002B1020(int index, int value)
{
    if (mChannels[index])
        mChannels[index]->func_002B07F0(value);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1058__10cSpeechSysiiPFi_vif);
#ifdef SKIP_ASM
void cSpeechSys::func_002B1058(int index, int unknown1, void (*callback)(int), int unknown2, float unknown3)
{
    if (mChannels[index]) {
        mChannels[index]->Unknown8CC = unknown1;
        if (unknown3 > 0.0f)
            mChannels[index]->Unknown8F4 = unknown3;
        mChannels[index]->Unknown8D0 = unknown2;
        if (callback) {
            mCallback = callback;
            mCallbackIndex = index;
        }
        SPCH_Play(index);
        mCallbackIndex = -1;
        mCallback = 0;
        mChannels[index]->Unknown8F4 = 0.0f;
        mChannels[index]->Unknown8CC = 0;
        mChannels[index]->Unknown8D0 = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1128__10cSpeechSysi);
#ifdef SKIP_ASM
void cSpeechSys::func_002B1128(int index)
{
    if (mChannels[index]) {
        D_004A37BC = 1;
        for (int i = 0; i < 4; i++)
            func_002B1058(index, 0, 0, 0, 0.0f);
        D_004A37BC = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B11B0__FPvi);
#ifdef SKIP_ASM
void func_002B11B0(void* speech, int index)
{
    cSpeechSys* sys = static_cast<cSpeechSys*>(speech);
    if (sys->mChannels[index])
        sys->mChannels[index]->func_002B0320();
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B11E8__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::func_002B11E8(int index)
{
    if (mChannels[index])
        return mChannels[index]->func_002B07C0();
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1220__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::func_002B1220(int index)
{
    if (mChannels[index])
        return mChannels[index]->mStream;
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1248__10cSpeechSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cSpeechSys::func_002B1248(cMonitorInstance* instance)
{
    return STREAM_ReleaseHoldCallback(instance);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1268__10cSpeechSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cSpeechSys::func_002B1268(cMonitorInstance* instance)
{
    cSpeechInstance* channel = static_cast<cSpeechInstance*>(instance->mPtr);
    if (STREAM_GetCurrActiveSampleHandle(D_004A37B4->func_002B1220(channel->mIndex)) != instance->mData1) {
        D_004A37B4->MONITOR_Create(
            200, reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSpeechSys::func_002B1268),
            instance->mPtr, instance->mData1, instance->mData2, 0, 0);
        return 1;
    }
    if (instance->mData2 != -1) {
        float* volume = UpdateSpeechVolume(channel->mIndex, instance->mData2, channel->Unknown8D0);
        if (volume)
            STREAM_SetVolControl(channel->mStream, volume);
    }
    return func_002B1248(instance);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1348__10cSpeechSysP16cMonitorInstance);
#ifdef SKIP_ASM
// Equivalent, 98.32%: retail keeps this in s0 and the channel in s1, ours the other way round
// (docs/problematic_functions.md).
int cSpeechSys::func_002B1348(cMonitorInstance* instance)
{
    cSpeechInstance* channel = static_cast<cSpeechInstance*>(instance->mPtr);
    if (STREAM_Requests(channel->mStream) - 1 > 0) {
    if (STREAM_Playing(channel->mStream)) {
        int delay = static_cast<int>(STREAM_TimeRemaining(channel->mStream));
        D_004A37B4->MONITOR_Create(
            delay, reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSpeechSys::func_002B1268),
            channel, instance->mData1, instance->mData2, 0, 0);
        return 1;
    }
    if (STREAM_GetCurrActiveSampleHandle(D_004A37B4->func_002B1220(channel->mIndex)) != instance->mData1)
        return 0;
    }
    return func_002B1268(instance);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1428__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::func_002B1428()
{
    for (int i = 9; i >= 0; i--)
        mEntries[i].mActive = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1458__10cSpeechSysiiiifib);
#ifdef SKIP_ASM
// Adds a speech entry for channel/id in the first free slot (0 if there is none); an entry already there is
// refreshed (its timer reset) when refresh is set. 97.90%: register allocation only (retail: base v1, index a2,
// 180 in t6, walking pointer a1); see docs/problematic_functions.md.
int cSpeechSys::func_002B1458(int channel, int id, int unknown3, int unknown4, float unknown5, int unknown6,
                                     bool refresh)
{
    tUnknownSpeechEntry* entries = mEntries;
    int freeIndex = -1;
    for (int i = 0; i < 10; i++) {
        if (mEntries[i].mActive) {
            if (mEntries[i].mChannel == channel && mEntries[i].Unknown0C == id) {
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
    entries[freeIndex].mActive = 1;
    mEntries[freeIndex].mTimer = 180;
    mEntries[freeIndex].mChannel = channel;
    mEntries[freeIndex].Unknown0C = id;
    mEntries[freeIndex].mRider = reinterpret_cast<cRider*>(unknown3);
    mEntries[freeIndex].Unknown14 = unknown4;
    mEntries[freeIndex].Unknown18 = unknown5;
    mEntries[freeIndex].mCallback = reinterpret_cast<void (*)(int)>(unknown6);
    return 1;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1520__10cSpeechSysii);
#ifdef SKIP_ASM
int cSpeechSys::func_002B1520(int channel, int id)
{
    for (int i = 0; i < 10; i++) {
        if (mEntries[i].mActive && mEntries[i].mChannel == channel && mEntries[i].Unknown0C == id) {
            const t4Vector* position = 0;
            int human = 0;
            int view = -1;
            if (mEntries[i].mRider) {
                position = &mEntries[i].mRider->getPosition();
                human = mEntries[i].mRider->isHuman();
                view = mEntries[i].mRider->ViewIndex;
            }
            mChannels[channel]->Unknown8CC = reinterpret_cast<int>(position);
            mChannels[channel]->Unknown8F8 = human;
            mChannels[channel]->Unknown8FC = view;
            mChannels[channel]->Unknown8F4 = mEntries[i].Unknown18;
            mChannels[channel]->Unknown8D0 = mEntries[i].Unknown14;
            void (*callback)(int) = mEntries[i].mCallback;
            if (callback) {
                mCallback = callback;
                mCallbackIndex = channel;
            } else {
                mCallback = 0;
                mCallbackIndex = -1;
            }
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B16A0__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::func_002B16A0(int channel, int value)
{
    for (int i = 0; i < 10; i++) {
        if (mEntries[i].mActive && mEntries[i].mChannel == channel && mEntries[i].Unknown0C == value) {
            mCallback = 0;
            mCallbackIndex = -1;
            mChannels[channel]->Unknown8F4 = 0;
            mChannels[channel]->Unknown8CC = 0;
            mChannels[channel]->Unknown8D0 = 0;
            mEntries[i].mActive = 0;
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1720__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::func_002B1720()
{
    for (int i = 0; i < 10; i++) {
        if (mEntries[i].mActive && --mEntries[i].mTimer <= 0)
            mEntries[i].mActive = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_002B1758__10cSpeechSysi);
#ifdef SKIP_ASM
void cSpeechSys::func_002B1758(int index)
{
    mChannels[index]->func_002AFD10(index);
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

