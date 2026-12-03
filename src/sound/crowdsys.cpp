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
    Unknown170 = 0;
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
        tUnknownCrowdEntry& entry = mEntries[j];
        entry.mIndex = j;
        entry.Unknown00 = -1;
        entry.mHandle = -1;
        entry.mRefCount = 0;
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
                Unknown170++;
                break;
            }
        }
        slot->mSound->mPosition = *slot->mPosition;
        int bank = mBank;
        cCrowdSys* crowd = D_004A36F8;
        crowd->mBankManager->OPTS_Open();
        crowd->Unknown04[crowd->mBankManager->mInst] = bank;
        crowd->Unknown08[crowd->mBankManager->mInst] = sound;
        D_004A36F8->mBankManager->OPTS_Position(&slot->mSound->mPosition);
        D_004A36F8->mBankManager->OPTS_Vol(slot->Unknown4);
        D_004A36F8->mBankManager->OPTS_VolControl(mVolControl);
        D_004A36F8->mBankManager->OPTS_ExternalVol(true);
        D_004A36F8->mBankManager->OPTS_Viewport(Unknown000);
        D_004A36F8->mBankManager->OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&tUnknownCrowdInstance::func_002A68B0));
        D_004A36F8->mBankManager->OPTS_Ptr(this);
        D_004A36F8->mBankManager->OPTS_CloseOnEnd(false);
        slot->mSound->mHandle = reinterpret_cast<cSSXAudio*>(D_004A36F8)->func_002906B8();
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
                D_004A36F8->mBankManager->BANKMONITOR_StopHandle(sound->mHandle, fadeTime, MONITOR_BANK);
            sound->mHandle = -1;
            sound->Unknown00 = -1;
            Unknown18C = 0;
            Unknown170--;
        }
        if (mNumActive == 0) {
            if (Unknown188 > 0.25f)
                Unknown188 = 0.25f;
            if (mHandle >= 0) {
                if (fadeTime == 0.0f)
                    D_004A36F8->mBankManager->BANKMONITOR_StopHandle(mHandle, fadeTime, MONITOR_MIDI);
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
        tUnknownCrowdData* data = &D_004A36F8->CrowdData[intensity];
        Unknown188 = data->mAttack + data->mDecay;
        char* name = data->mTrick.func_002A4CA0();
        if (name) {
            D_004A36F8->func_002A8450(mBank, name);
            D_004A36F8->mBankManager->OPTS_Position(&mPosition);
            D_004A36F8->mBankManager->OPTS_Vol(mVolume);
            D_004A36F8->mBankManager->OPTS_VolControl(mVolControl);
            D_004A36F8->mBankManager->OPTS_ExternalVol(true);
            D_004A36F8->mBankManager->OPTS_Viewport(Unknown000);
            mHandle = D_004A36F8->func_002A86B8();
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
        tUnknownCrowdData* data = &D_004A36F8->CrowdData[intensity];
        Unknown188 = data->mAttack + data->mDecay;
        char* name = data->mFall.func_002A4CA0();
        if (name) {
            D_004A36F8->func_002A8450(mBank, name);
            D_004A36F8->mBankManager->OPTS_Position(&mPosition);
            D_004A36F8->mBankManager->OPTS_Vol(mVolume);
            D_004A36F8->mBankManager->OPTS_VolControl(mVolControl);
            D_004A36F8->mBankManager->OPTS_ExternalVol(true);
            D_004A36F8->mBankManager->OPTS_Viewport(Unknown000);
            mHandle = D_004A36F8->func_002A86B8();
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
        D_004A36F8->mBankManager->BANKMONITOR_StopHandle(mHandle, 0.0f, MONITOR_MIDI);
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
    tUnknownCrowdData* data = &D_004A36F8->CrowdData[mIntensity];
    int bend = 64;
    if (Unknown188 > data->mDecay)
        bend = static_cast<int>(data->mMaxBend * (data->mAttack - (Unknown188 - data->mDecay)) / data->mAttack) + 64;
    else if (Unknown188 > 0.0f)
        bend = static_cast<int>(data->mMaxBend * Unknown188 / data->mDecay) + 64;
    SNDSYS_entercritical();
    func_003BC6B8(monitor->mHandle, bend);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A69A0);

INCLUDE_ASM("sound/crowdsys", func_002A6B50);

INCLUDE_ASM("sound/crowdsys", func_002A6D18__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::func_002A6D18()
{
    for (int i = 0; i < mNumInstances; i++)
        mInstances[i].func_002A4E88();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6D78__9cCrowdSysPCcT1ii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A6D78(const char* configName, const char* level, int numInstances, int bank)
{
    mNumInstances = numInstances;
    mInstances = new ("CrowdInstances", 0, 0) tUnknownCrowdInstance[numInstances];
    clearData();
    for (int i = 0; i < numInstances; i++)
        mInstances[i].mBank = bank;
    FileParser file(configName, 0x100);
    file.rewind();
    if (file.FindSection("GLOBAL"))
        func_002A7040(file);
    file.rewind();
    if (file.FindSection(level))
        func_002A7040(file);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A6F38__9cSSXAudio);
#ifdef SKIP_ASM
// cSSXAudio holds the crowd system's members at the same offsets (probably its base class).
void cSSXAudio::func_002A6F38()
{
    func_002A7718(this);
    cCrowdSys* crowd = reinterpret_cast<cCrowdSys*>(this);
    if (crowd->mInstances) {
        delete[] crowd->mInstances;
        crowd->mInstances = 0;
        crowd->mNumInstances = 0;
    }
    crowd->clearData();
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
    if (handle >= 0 && mInstances) {
        int instance;
        int slot;
        func_002A72C0(handle, &instance, &slot);
        mInstances[instance].func_002A62F0(slot, fadeTime);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7340__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7340(int handle, int value)
{
    if (handle >= 0 && mInstances) {
        int instance;
        int slot;
        func_002A72C0(handle, &instance, &slot);
        mInstances[instance].func_002A5CD8(slot, value);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A73A8__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A73A8(int intensity, int instance)
{
    if (mInstances)
        mInstances[instance].func_002A64A0(intensity);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A73D8__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_002A73D8(int intensity, int instance)
{
    if (mInstances)
        mInstances[instance].func_002A6648(intensity);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7408__9cCrowdSysi);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7408(int instance)
{
    if (mInstances)
        mInstances[instance].func_002A67F0();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7438__9cCrowdSysi);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7438(int instance)
{
    if (mInstances)
        mInstances[instance].func_002A6808();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7468__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::func_002A7468()
{
    mBankManager->OPTS_Open();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7678__9cCrowdSysi);
#ifdef SKIP_ASM
int cCrowdSys::func_002A7678(int unknown)
{
    if (!mInstances)
        return -1;
    int slot = mInstances[mBankManager->OPTS_GetViewport()].func_002A5D08(*mBankManager, unknown);
    if (slot >= 0)
        slot = (slot << 8) | mBankManager->OPTS_GetViewport();
    mBankManager->OPTS_Close();
    return slot;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002A7718__FP9cSSXAudio);
#ifdef SKIP_ASM
// Stops every instance, then the bank monitor's crowd swell callbacks.
void func_002A7718(cSSXAudio* audio)
{
    cCrowdSys* crowd = reinterpret_cast<cCrowdSys*>(audio);
    for (int i = 0; i < crowd->mNumInstances; i++)
        crowd->mInstances[i].func_002A6430(0.0f);
    crowd->mBankManager->UnknownSlot3(reinterpret_cast<tSndPlayCallback>(&tUnknownCrowdInstance::func_002A68B0));
}
#endif

INCLUDE_RODATA("sound/crowdsys", D_00483108);

INCLUDE_RODATA("sound/crowdsys", D_00483118);

INCLUDE_RODATA("sound/crowdsys", D_00483128);

INCLUDE_RODATA("sound/crowdsys", D_00483138);

