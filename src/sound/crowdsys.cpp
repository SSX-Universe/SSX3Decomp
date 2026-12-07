#include "common.h"
#include "sound/crowdsys.h"
#include "sound/bankmanager.h"
#include "sound/ssxaudio.h"
#include "stdio.h"
#include "string.h"
#include "bx/bxutil.h"
#include "filesys.h"

INCLUDE_ASM("sound/crowdsys", __21tUnknownCrowdFileList);
#ifdef SKIP_ASM
tUnknownCrowdFileList::tUnknownCrowdFileList()
{
    mNumFiles = 0;
    for (int i = 4; i >= 0; i--)
        mFiles[i] = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", _$_21tUnknownCrowdFileList);
#ifdef SKIP_ASM
tUnknownCrowdFileList::~tUnknownCrowdFileList()
{
    func_002A4CF8();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A4C28__21tUnknownCrowdFileListPCci);
#ifdef SKIP_ASM
bool tUnknownCrowdFileList::func_002A4C28(const char* name, int memFlags)
{
    // One condition with a comma: separate early returns lay out the two return paths differently.
    if (mNumFiles >= 5 || (mFiles[mNumFiles] = static_cast<char*>(FILE_loadz(name, memFlags)), !mFiles[mNumFiles]))
        return false;
    mNumFiles++;
    return true;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A4CA0__21tUnknownCrowdFileList);
#ifdef SKIP_ASM
char* tUnknownCrowdFileList::func_002A4CA0()
{
    if (mNumFiles == 0)
        return 0;
    return mFiles[BXrand() % mNumFiles];
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A4CF8__21tUnknownCrowdFileList);
#ifdef SKIP_ASM
void tUnknownCrowdFileList::func_002A4CF8()
{
    for (int i = 0; i < mNumFiles; i++) {
        delete[] mFiles[i];
        mFiles[i] = 0;
    }
    mNumFiles = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", __21tUnknownCrowdInstance);
#ifdef SKIP_ASM
tUnknownCrowdInstance::tUnknownCrowdInstance()
    : Unknown000(-1), mPosition(0.0f, 0.0f, 0.0f, 0.0f), mNumActive(0), mBank(-1)
{
    mHandle = -1;
    mNumCrowdAmbience = 0;
    mVolume = 0;
    mVolControl = 0;
    mState = 0;
    Unknown188 = 0.0f;
    Unknown18C = 0;
    mIntensity = 3;
    for (int i = 0; i < 15; i++) {
        mSlots[i].mPosition = 0;
        mSlots[i].Unknown4 = 0;
        mSlots[i].mSound = 0;
    }
    for (int j = 0; j < 3; j++) {
        mEntries[j].mIndex = j;
        mEntries[j].Unknown00 = -1;
        mEntries[j].mHandle = -1;
        mEntries[j].mRefCount = 0;
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", _$_21tUnknownCrowdInstance);
#ifdef SKIP_ASM
tUnknownCrowdInstance::~tUnknownCrowdInstance()
{
    func_002A6848();
    func_002A6430(0.0f);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A4E88__21tUnknownCrowdInstance);

INCLUDE_ASM("sound/crowdsys", func_002A5CD8__21tUnknownCrowdInstanceii);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A5CD8(int slot, int value)
{
    if (slot >= 0 && mSlots[slot].mPosition)
        mSlots[slot].Unknown4 = value;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A5D08__21tUnknownCrowdInstanceR12cSndPlayOptsi);
#ifdef SKIP_ASM
// Takes a free slot for a sound positioned by the caller's current play options. The slot shares the instance's
// entry for that sound if one is playing; otherwise the sound is started on a free entry with the crowd
// system's own play options. Returns the slot, or -1.
int tUnknownCrowdInstance::func_002A5D08(cSndPlayOpts& opts, int sound)
{
    int index = -1;
    if (mNumActive >= 15 || !opts.OPTS_GetPos()) {
        return -1;
    }
    tUnknownCrowdSlot* slot = 0;
    for (int i = 0; i < 15; i++) {
        if (!slot && !mSlots[i].mPosition) {
            slot = &mSlots[i];
            index = i;
        }
    }
    mNumActive++;
    slot->mPosition = opts.OPTS_GetPos();
    slot->Unknown4 = opts.OPTS_GetVol();
    for (int j = 0; j < 3; j++) {
        if (mEntries[j].Unknown00 == sound) {
            mEntries[j].mRefCount++;
            slot->mSound = &mEntries[j];
            break;
        }
    }
    if (mNumActive == 1) {
        Unknown000 = opts.OPTS_GetViewport();
        mVolControl = opts.OPTS_GetVolControl();
        mPosition = *slot->mPosition;
    }
    if (!slot->mSound) {
        for (int k = 0; k < 3; k++) {
            if (mEntries[k].mRefCount == 0) {
                slot->mSound = &mEntries[k];
                mEntries[k].Unknown00 = sound;
                mEntries[k].mRefCount++;
                mNumCrowdAmbience++;
                break;
            }
        }
        slot->mSound->mPosition = *slot->mPosition;
        int bank = mBank;
        cCrowdSys* crowd = gpCrowdSys;
        crowd->OPTS_Open();
        crowd->mBank[crowd->mInst] = bank;
        crowd->mPatch[crowd->mInst] = sound;
        gpCrowdSys->OPTS_Position(&slot->mSound->mPosition);
        gpCrowdSys->OPTS_Vol(slot->Unknown4);
        gpCrowdSys->OPTS_VolControl(mVolControl);
        gpCrowdSys->OPTS_ExternalVol(true);
        gpCrowdSys->OPTS_Viewport(Unknown000);
        gpCrowdSys->OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&tUnknownCrowdInstance::func_002A68B0));
        gpCrowdSys->OPTS_Ptr(this);
        gpCrowdSys->OPTS_CloseOnEnd(false);
        slot->mSound->mHandle = reinterpret_cast<cSSXAudio*>(gpCrowdSys)->func_002906B8();
    }
    return index;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A62F0__21tUnknownCrowdInstanceif);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A62F0(int slot, float fadeTime)
{
    if (slot >= 0 && mSlots[slot].mPosition) {
        tUnknownCrowdEntry* sound = mSlots[slot].mSound;
        mNumActive--;
        mSlots[slot].mPosition = 0;
        mSlots[slot].mSound = 0;
        if (--sound->mRefCount == 0) {
            if (sound->mHandle >= 0)
                gpCrowdSys->BANKMONITOR_StopHandle(sound->mHandle, fadeTime, MONITOR_BANK);
            sound->mHandle = -1;
            sound->Unknown00 = -1;
            Unknown18C = 0;
            mNumCrowdAmbience--;
        }
        if (mNumActive == 0) {
            if (Unknown188 > 0.25f)
                Unknown188 = 0.25f;
            if (mHandle >= 0) {
                if (fadeTime == 0.0f)
                    gpCrowdSys->BANKMONITOR_StopHandle(mHandle, fadeTime, MONITOR_MIDI);
                mHandle = -1;
                if (mState == 2)
                    mState = 1;
            }
            mVolume = 0;
            Unknown000 = -1;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6430__21tUnknownCrowdInstancef);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A6430(float fadeTime)
{
    for (int i = 0; i < 15; i++) {
        if (mSlots[i].mPosition)
            func_002A62F0(i, fadeTime);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A64A0__21tUnknownCrowdInstancei);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A64A0(int intensity)
{
    func_002A6848();
    if (mNumActive != 0) {
        mIntensity = intensity;
        tUnknownCrowdData* data = &gpCrowdSys->CrowdData[intensity];
        Unknown188 = data->mAttack + data->mDecay;
        char* name = data->mTrick.func_002A4CA0();
        if (name) {
            gpCrowdSys->func_002A8450(mBank, name);
            gpCrowdSys->OPTS_Position(&mPosition);
            gpCrowdSys->OPTS_Vol(mVolume);
            gpCrowdSys->OPTS_VolControl(mVolControl);
            gpCrowdSys->OPTS_ExternalVol(true);
            gpCrowdSys->OPTS_Viewport(Unknown000);
            mHandle = gpCrowdSys->func_002A86B8();
            Unknown18C = intensity + 1;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6648__21tUnknownCrowdInstancei);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A6648(int intensity)
{
    func_002A6848();
    if (mNumActive != 0) {
        mIntensity = intensity;
        tUnknownCrowdData* data = &gpCrowdSys->CrowdData[intensity];
        Unknown188 = data->mAttack + data->mDecay;
        char* name = data->mFall.func_002A4CA0();
        if (name) {
            gpCrowdSys->func_002A8450(mBank, name);
            gpCrowdSys->OPTS_Position(&mPosition);
            gpCrowdSys->OPTS_Vol(mVolume);
            gpCrowdSys->OPTS_VolControl(mVolControl);
            gpCrowdSys->OPTS_ExternalVol(true);
            gpCrowdSys->OPTS_Viewport(Unknown000);
            mHandle = gpCrowdSys->func_002A86B8();
            Unknown18C = ~intensity;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A67F0__21tUnknownCrowdInstance);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A67F0()
{
    if (mState == 0)
        mState = 1;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6808__21tUnknownCrowdInstance);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A6808()
{
    if (mState == 2)
        func_002A6848();
    mState = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6848__21tUnknownCrowdInstance);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A6848()
{
    if (Unknown188 > 0.25f)
        Unknown188 = 0.25f;
    mState = 0;
    if (mHandle >= 0) {
        gpCrowdSys->BANKMONITOR_StopHandle(mHandle, 0.0f, MONITOR_MIDI);
        mHandle = -1;
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A68B0__21tUnknownCrowdInstanceP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void tUnknownCrowdInstance::func_002A68B0(cBankMonitorInstance* monitor, float delta)
{
    if (monitor->mHandle < 0) {
        monitor->Reset();
        return;
    }
    if (Unknown188 <= 0.0f)
        return;
    Unknown188 -= delta;
    tUnknownCrowdData* data = &gpCrowdSys->CrowdData[mIntensity];
    int bend = 64;
    if (Unknown188 > data->mDecay)
        bend = static_cast<int>(data->mMaxBend * (data->mAttack - (Unknown188 - data->mDecay)) / data->mAttack) + 64;
    else if (Unknown188 > 0.0f)
        bend = static_cast<int>(data->mMaxBend * Unknown188 / data->mDecay) + 64;
    SNDSYS_entercritical();
    SNDpitchbend(monitor->mHandle, bend);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/crowdsys", __9cCrowdSysiii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// The crowd system (the third argument is unused); it sets gpCrowdSys to itself.
cCrowdSys::cCrowdSys(int maxBanks, int unknown, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode), cMidiSys(maxBanks, mode), mNumInstances(0), mpCrowdInstances(0)
{
    gpCrowdSys = this;
}
#endif

INCLUDE_ASM("sound/crowdsys", _$_9cCrowdSys);
#ifdef SKIP_ASM
cCrowdSys::~cCrowdSys()
{
    func_002A6F38();
    gpCrowdSys = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6D18__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::func_002A6D18()
{
    for (int i = 0; i < mNumInstances; i++)
        mpCrowdInstances[i].func_002A4E88();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6D78__9cCrowdSysPCcT1ii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A6D78(const char* configName, const char* level, int numInstances, int bank)
{
    mNumInstances = numInstances;
    mpCrowdInstances = new ("CrowdInstances", 0, 0) tUnknownCrowdInstance[numInstances];
    clearData();
    for (int i = 0; i < numInstances; i++)
        mpCrowdInstances[i].mBank = bank;
    FileParser file(configName, 0x100);
    file.rewind();
    if (file.FindSection("GLOBAL"))
        func_002A7040(file);
    file.rewind();
    if (file.FindSection(level))
        func_002A7040(file);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6F38__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::func_002A6F38()
{
    func_002A7718();
    if (mpCrowdInstances) {
        delete[] mpCrowdInstances;
        mpCrowdInstances = 0;
        mNumInstances = 0;
    }
    clearData();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7040__9cCrowdSysR10FileParser);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7040(FileParser& file)
{
    char value[0x200];
    while (!file.IsEOF()) {
        char* key = file.GetName();
        for (int i = 0; i < 3; i++) {
            char name[0x200];
            sprintf(name, "TRICK%d", i + 1);
            if (strcasecmp(key, name) == 0) {
                file.AssignString(key, value);
                CrowdData[i].mTrick.func_002A4C28(value, 0);
                break;
            }
            sprintf(name, "FALL%d", i + 1);
            if (strcasecmp(key, name) == 0) {
                file.AssignString(key, value);
                CrowdData[i].mFall.func_002A4C28(value, 0);
                break;
            }
            sprintf(name, "ANTICIPATE%d", i + 1);
            if (strcasecmp(key, name) == 0) {
                file.AssignString(key, value);
                CrowdData[i].mAnticipate.func_002A4C28(value, 0);
                break;
            }
            sprintf(name, "ATTACK%d", i + 1);
            if (strcasecmp(key, name) == 0) {
                file.AssignFloat(key, &CrowdData[i].mAttack);
                break;
            }
            sprintf(name, "DECAY%d", i + 1);
            if (strcasecmp(key, name) == 0) {
                file.AssignFloat(key, &CrowdData[i].mDecay);
                break;
            }
            sprintf(name, "MAXBEND%d", i + 1);
            if (strcasecmp(key, name) == 0) {
                file.AssignFloat(key, &CrowdData[i].mMaxBend);
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A72C0__9cCrowdSysiPiT2);
#ifdef SKIP_ASM
void cCrowdSys::func_002A72C0(int handle, int* instance, int* slot)
{
    *instance = handle & 0xFF;
    *slot = handle >> 8;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A72D8__9cCrowdSysif);
#ifdef SKIP_ASM
// Stops a crowd sound over fadeTime.
void cCrowdSys::func_002A72D8(int handle, float fadeTime)
{
    if (handle >= 0 && mpCrowdInstances) {
        int instance;
        int slot;
        func_002A72C0(handle, &instance, &slot);
        mpCrowdInstances[instance].func_002A62F0(slot, fadeTime);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7340__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7340(int handle, int value)
{
    if (handle >= 0 && mpCrowdInstances) {
        int instance;
        int slot;
        func_002A72C0(handle, &instance, &slot);
        mpCrowdInstances[instance].func_002A5CD8(slot, value);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A73A8__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A73A8(int intensity, int instance)
{
    if (mpCrowdInstances)
        mpCrowdInstances[instance].func_002A64A0(intensity);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A73D8__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A73D8(int intensity, int instance)
{
    if (mpCrowdInstances)
        mpCrowdInstances[instance].func_002A6648(intensity);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7408__9cCrowdSysi);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7408(int instance)
{
    if (mpCrowdInstances)
        mpCrowdInstances[instance].func_002A67F0();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7438__9cCrowdSysi);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7438(int instance)
{
    if (mpCrowdInstances)
        mpCrowdInstances[instance].func_002A6808();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7468__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7468()
{
    OPTS_Open();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7678__9cCrowdSysi);
#ifdef SKIP_ASM
int cCrowdSys::func_002A7678(int unknown)
{
    if (!mpCrowdInstances)
        return -1;
    int slot = mpCrowdInstances[OPTS_GetViewport()].func_002A5D08(*this, unknown);
    if (slot >= 0)
        slot = (slot << 8) | OPTS_GetViewport();
    OPTS_Close();
    return slot;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7718__9cCrowdSys);
#ifdef SKIP_ASM
// Stops every instance, then the bank monitor's crowd swell callbacks.
void cCrowdSys::func_002A7718()
{
    for (int i = 0; i < mNumInstances; i++)
        mpCrowdInstances[i].func_002A6430(0.0f);
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&tUnknownCrowdInstance::func_002A68B0));
}
#endif

INCLUDE_RODATA("sound/crowdsys", D_00483108);

INCLUDE_RODATA("sound/crowdsys", D_00483118);

INCLUDE_RODATA("sound/crowdsys", D_00483128);

INCLUDE_RODATA("sound/crowdsys", D_00483138);

