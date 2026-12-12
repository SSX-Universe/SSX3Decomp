#include "common.h"
#include "sound/crowdsys.h"
#include "sound/bankmanager.h"
#include "sound/ssxaudio.h"
#include "stdio.h"
#include "string.h"
#include "bx/bxutil.h"
#include "filesys.h"
#include "sound/bankmonitor.h"

INCLUDE_ASM("sound/crowdsys", __14tCrowdFileList);
#ifdef SKIP_ASM
tCrowdFileList::tCrowdFileList()
{
    mNumFiles = 0;
    for (int i = 4; i >= 0; i--)
        mFiles[i] = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", _$_14tCrowdFileList);
#ifdef SKIP_ASM
tCrowdFileList::~tCrowdFileList()
{
    Purge();
}
#endif

INCLUDE_ASM("sound/crowdsys", Load__14tCrowdFileListPCci);
#ifdef SKIP_ASM
bool tCrowdFileList::Load(const char* name, int memFlags)
{
    // One condition with a comma: separate early returns lay out the two return paths differently.
    if (mNumFiles >= 5 || (mFiles[mNumFiles] = static_cast<char*>(FILE_loadz(name, memFlags)), !mFiles[mNumFiles]))
        return false;
    mNumFiles++;
    return true;
}
#endif

INCLUDE_ASM("sound/crowdsys", GetRandom__14tCrowdFileList);
#ifdef SKIP_ASM
char* tCrowdFileList::GetRandom()
{
    if (mNumFiles == 0)
        return 0;
    return mFiles[BXrand() % mNumFiles];
}
#endif

INCLUDE_ASM("sound/crowdsys", Purge__14tCrowdFileList);
#ifdef SKIP_ASM
void tCrowdFileList::Purge()
{
    for (int i = 0; i < mNumFiles; i++) {
        delete[] mFiles[i];
        mFiles[i] = 0;
    }
    mNumFiles = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", __14tCrowdInstance);
#ifdef SKIP_ASM
tCrowdInstance::tCrowdInstance()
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

INCLUDE_ASM("sound/crowdsys", _$_14tCrowdInstance);
#ifdef SKIP_ASM
tCrowdInstance::~tCrowdInstance()
{
    StopSwell();
    StopAll(0.0f);
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cCrowdSys* gpCrowdSys = 0;
#endif

INCLUDE_ASM("sound/crowdsys", Update__14tCrowdInstance);
#ifdef SKIP_ASM
// A vector component by index (no source name); the plain members compile differently here.
static inline float& func_unknownComponent(const t4Vector& v, int i)
{
    return ((float*)&v.x)[i];
}

// Updates a crowd each frame (cCrowdInstance_Update in DevvyDont's decomp; name kept func_): finds the loudness
// weighted centre of the active slots (per sound as well when there are several), moves or restarts the looping
// ambience there, runs the anticipation cheer while a trick is charging, and remembers the centre and volume.
void tCrowdInstance::Update()
{
    if (mNumActive == 0) {
        return;
    }
    int k = 0;
    int bonus = 0;
    t4Vector mean;
    func_unknownComponent(mean, 0) = 0.0f;
    func_unknownComponent(mean, 1) = 0.0f;
    func_unknownComponent(mean, 2) = 0.0f;
    func_unknownComponent(mean, 3) = 0.0f;
    t4Vector entryPos[3];
    int entryMax[3];
    int entrySum[3];
    int i;
    for (i = 0; i < 3; i++) {
        func_unknownComponent(entryPos[i], 0) = 0.0f;
        func_unknownComponent(entryPos[i], 1) = 0.0f;
        func_unknownComponent(entryPos[i], 2) = 0.0f;
        func_unknownComponent(entryPos[i], 3) = 0.0f;
        entryMax[i] = 0;
        entrySum[i] = 0;
    }
    tCrowdSlot* slot;
    tCrowdEntry* entry;
    do {
        slot = &mSlots[k];
        entry = slot->mSound;
        k++;
        if (slot->mPosition != 0) {
            break;
        }
    } while (k < 15);
    mean = *slot->mPosition;
    int best = slot->Unknown4;
    entryPos[entry->mIndex] = mean;
    entryMax[entry->mIndex] = slot->Unknown4;
    for (i = 1; i < mNumActive; i++) {
        do {
            slot = &mSlots[k];
            entry = slot->mSound;
            k++;
            if (slot->mPosition != 0) {
                break;
            }
        } while (k < 15);
        float weight = (float)slot->Unknown4 / (float)(best + slot->Unknown4);
        func_unknownComponent(mean, 0) += (func_unknownComponent(*slot->mPosition, 0) - func_unknownComponent(mean, 0)) * weight;
        func_unknownComponent(mean, 1) += (func_unknownComponent(*slot->mPosition, 1) - func_unknownComponent(mean, 1)) * weight;
        func_unknownComponent(mean, 2) += (func_unknownComponent(*slot->mPosition, 2) - func_unknownComponent(mean, 2)) * weight;
        if (best < slot->Unknown4) {
            bonus += best >> 2;
            best = slot->Unknown4;
        } else {
            bonus += slot->Unknown4 >> 2;
        }
        if (mNumCrowdAmbience >= 2) {
            weight = (float)slot->Unknown4 / (float)(entryMax[entry->mIndex] + slot->Unknown4);
            func_unknownComponent(entryPos[entry->mIndex], 0) += (func_unknownComponent(*slot->mPosition, 0) - func_unknownComponent(entryPos[entry->mIndex], 0)) * weight;
            func_unknownComponent(entryPos[entry->mIndex], 1) += (func_unknownComponent(*slot->mPosition, 1) - func_unknownComponent(entryPos[entry->mIndex], 1)) * weight;
            func_unknownComponent(entryPos[entry->mIndex], 2) += (func_unknownComponent(*slot->mPosition, 2) - func_unknownComponent(entryPos[entry->mIndex], 2)) * weight;
            if (entryMax[entry->mIndex] < slot->Unknown4) {
                entrySum[entry->mIndex] += entryMax[entry->mIndex] >> 2;
                entryMax[entry->mIndex] = slot->Unknown4;
            } else {
                entrySum[entry->mIndex] += slot->Unknown4 >> 2;
            }
        }
    }
    best += bonus;
    if (mNumCrowdAmbience == 1) {
        if (entry->mHandle >= 0) {
            entry->mPosition = mean;
            cBankMonitorInstance* voice = gpCrowdSys->BANKMONITOR_GetHandle(entry->mHandle, MONITOR_BANK);
            if (voice == 0) {
                gpCrowdSys->SFX_Begin(mBank, entry->Unknown00);
                gpCrowdSys->OPTS_Position(&entry->mPosition);
                gpCrowdSys->OPTS_Vol(best);
                gpCrowdSys->OPTS_VolControl(mVolControl);
                gpCrowdSys->OPTS_ExternalVol(true);
                gpCrowdSys->OPTS_Callback(&cCrowdSys::UpdateSwellCallback);
                gpCrowdSys->OPTS_Ptr(this);
                gpCrowdSys->OPTS_CloseOnEnd(false);
                gpCrowdSys->OPTS_Viewport(Unknown000);
                entry->mHandle = reinterpret_cast<cSSXAudio*>(gpCrowdSys)->SFX_End();
            } else {
                voice->mBaseVol = best;
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            entry = &mEntries[i];
            if (entry->mRefCount != 0 && entry->mHandle >= 0) {
                entry->mPosition = entryPos[entry->mIndex];
                cBankMonitorInstance* voice = gpCrowdSys->BANKMONITOR_GetHandle(entry->mHandle, MONITOR_BANK);
                if (voice == 0) {
                    gpCrowdSys->SFX_Begin(mBank, entry->Unknown00);
                    gpCrowdSys->OPTS_Position(&entry->mPosition);
                    gpCrowdSys->OPTS_Vol(entryMax[entry->mIndex] + entrySum[entry->mIndex]);
                    gpCrowdSys->OPTS_VolControl(mVolControl);
                    gpCrowdSys->OPTS_ExternalVol(true);
                    gpCrowdSys->OPTS_Viewport(Unknown000);
                    gpCrowdSys->OPTS_Callback(&cCrowdSys::UpdateSwellCallback);
                    gpCrowdSys->OPTS_Ptr(this);
                    gpCrowdSys->OPTS_CloseOnEnd(false);
                    entry->mHandle = reinterpret_cast<cSSXAudio*>(gpCrowdSys)->SFX_End();
                } else {
                    voice->mBaseVol = entryMax[entry->mIndex] + entrySum[entry->mIndex];
                }
            }
        }
    }
    int pitch = 0x1000;
    int volume = 0x1000;
    if (mState != 0) {
        int level = gpCrowdSys->GetCrowdTrickLevel(Unknown000, &pitch, &volume);
        if (level == 1 || level == 2) {
            Unknown18C = level;
        }
        if (mState == 1 && level != 3) {
            StopSwell();
            char* name = gpCrowdSys->CrowdData[level].mAnticipate.GetRandom();
            if (name) {
                gpCrowdSys->MIDI_Open(mBank, name);
                gpCrowdSys->OPTS_Position(&mPosition);
                gpCrowdSys->OPTS_Vol(best * volume >> 12);
                gpCrowdSys->OPTS_VolControl(mVolControl);
                gpCrowdSys->OPTS_ExternalVol(true);
                gpCrowdSys->OPTS_Viewport(Unknown000);
                mHandle = gpCrowdSys->MIDI_Play();
                if (mHandle >= 0) {
                    mState = 2;
                }
            }
        }
    }
    if (mHandle >= 0) {
        cBankMonitorInstance* voice = gpCrowdSys->BANKMONITOR_GetHandle(mHandle, MONITOR_MIDI);
        if (voice == 0) {
            StopSwell();
            Unknown18C = 0;
        } else {
            int cheerVolume = best;
            if (mState == 2) {
                voice->PitchUpdate(pitch);
                cheerVolume = best * volume >> 12;
            }
            voice->mBaseVol = cheerVolume;
        }
    }
    mVolume = best;
    mPosition = mean;
}
#endif

INCLUDE_ASM("sound/crowdsys", SetSlotVolume__14tCrowdInstanceii);
#ifdef SKIP_ASM
void tCrowdInstance::SetSlotVolume(int slot, int value)
{
    if (slot >= 0 && mSlots[slot].mPosition)
        mSlots[slot].Unknown4 = value;
}
#endif

INCLUDE_ASM("sound/crowdsys", AddSound__14tCrowdInstanceR12cSndPlayOptsi);
#ifdef SKIP_ASM
// Takes a free slot for a sound positioned by the caller's current play options. The slot shares the instance's
// entry for that sound if one is playing; otherwise the sound is started on a free entry with the crowd
// system's own play options. Returns the slot, or -1.
int tCrowdInstance::AddSound(cSndPlayOpts& opts, int sound)
{
    int index = -1;
    int active = mNumActive;
    if (active >= 15 || !opts.OPTS_GetPos()) {
        return -1;
    }
    tCrowdSlot* slot = 0;
    int i;
    for (i = 0; i < 15; i++) {
        if (!slot && !mSlots[i].mPosition) {
            slot = &mSlots[i];
            index = i;
        }
    }
    mNumActive++;
    slot->mPosition = opts.OPTS_GetPos();
    slot->Unknown4 = opts.OPTS_GetVol();
    i = 0;
    do {
        if (mEntries[i].Unknown00 == sound) {
            mEntries[i].mRefCount++;
            slot->mSound = &mEntries[i];
            break;
        }
        i++;
    } while (i < 3);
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
        gpCrowdSys->OPTS_Callback(&cCrowdSys::UpdateSwellCallback);
        gpCrowdSys->OPTS_Ptr(this);
        gpCrowdSys->OPTS_CloseOnEnd(false);
        slot->mSound->mHandle = reinterpret_cast<cSSXAudio*>(gpCrowdSys)->SFX_End();
    }
    return index;
}
#endif

INCLUDE_ASM("sound/crowdsys", StopSlot__14tCrowdInstanceif);
#ifdef SKIP_ASM
void tCrowdInstance::StopSlot(int slot, float fadeTime)
{
    if (slot >= 0 && mSlots[slot].mPosition) {
        tCrowdEntry* sound = mSlots[slot].mSound;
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

INCLUDE_ASM("sound/crowdsys", StopAll__14tCrowdInstancef);
#ifdef SKIP_ASM
void tCrowdInstance::StopAll(float fadeTime)
{
    for (int i = 0; i < 15; i++) {
        if (mSlots[i].mPosition)
            StopSlot(i, fadeTime);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", PlayTrick__14tCrowdInstancei);
#ifdef SKIP_ASM
void tCrowdInstance::PlayTrick(int intensity)
{
    StopSwell();
    if (mNumActive != 0) {
        mIntensity = intensity;
        tCrowdLevelData* data = &gpCrowdSys->CrowdData[intensity];
        Unknown188 = data->mAttack + data->mDecay;
        char* name = data->mTrick.GetRandom();
        if (name) {
            gpCrowdSys->MIDI_Open(mBank, name);
            gpCrowdSys->OPTS_Position(&mPosition);
            gpCrowdSys->OPTS_Vol(mVolume);
            gpCrowdSys->OPTS_VolControl(mVolControl);
            gpCrowdSys->OPTS_ExternalVol(true);
            gpCrowdSys->OPTS_Viewport(Unknown000);
            mHandle = gpCrowdSys->MIDI_Play();
            Unknown18C = intensity + 1;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", PlayFall__14tCrowdInstancei);
#ifdef SKIP_ASM
void tCrowdInstance::PlayFall(int intensity)
{
    StopSwell();
    if (mNumActive != 0) {
        mIntensity = intensity;
        tCrowdLevelData* data = &gpCrowdSys->CrowdData[intensity];
        Unknown188 = data->mAttack + data->mDecay;
        char* name = data->mFall.GetRandom();
        if (name) {
            gpCrowdSys->MIDI_Open(mBank, name);
            gpCrowdSys->OPTS_Position(&mPosition);
            gpCrowdSys->OPTS_Vol(mVolume);
            gpCrowdSys->OPTS_VolControl(mVolControl);
            gpCrowdSys->OPTS_ExternalVol(true);
            gpCrowdSys->OPTS_Viewport(Unknown000);
            mHandle = gpCrowdSys->MIDI_Play();
            Unknown18C = ~intensity;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", StartAnticipate__14tCrowdInstance);
#ifdef SKIP_ASM
void tCrowdInstance::StartAnticipate()
{
    if (mState == 0)
        mState = 1;
}
#endif

INCLUDE_ASM("sound/crowdsys", StopAnticipate__14tCrowdInstance);
#ifdef SKIP_ASM
void tCrowdInstance::StopAnticipate()
{
    if (mState == 2)
        StopSwell();
    mState = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", StopSwell__14tCrowdInstance);
#ifdef SKIP_ASM
void tCrowdInstance::StopSwell()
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

INCLUDE_ASM("sound/crowdsys", UpdateSwell__14tCrowdInstanceP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void tCrowdInstance::UpdateSwell(cBankMonitorInstance* monitor, float delta)
{
    if (monitor->mHandle < 0) {
        monitor->Reset();
        return;
    }
    if (Unknown188 <= 0.0f)
        return;
    Unknown188 -= delta;
    tCrowdLevelData* data = &gpCrowdSys->CrowdData[mIntensity];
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
    CROWD_Free();
    gpCrowdSys = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_Update__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_Update()
{
    for (int i = 0; i < mNumInstances; i++)
        mpCrowdInstances[i].Update();
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_Init__9cCrowdSysPCcT1ii);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_Init(const char* configName, const char* level, int numInstances, int bank)
{
    mNumInstances = numInstances;
    mpCrowdInstances = new ("CrowdInstances", 0, 0) tCrowdInstance[numInstances];
    clearData();
    for (int i = 0; i < numInstances; i++)
        mpCrowdInstances[i].mBank = bank;
    FileParser file(configName, 0x100);
    file.rewind();
    if (file.FindSection("GLOBAL"))
        CROWD_ReadSection(file);
    file.rewind();
    if (file.FindSection(level))
        CROWD_ReadSection(file);
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_Free__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_Free()
{
    CROWD_StopAll();
    if (mpCrowdInstances) {
        delete[] mpCrowdInstances;
        mpCrowdInstances = 0;
        mNumInstances = 0;
    }
    clearData();
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_ReadSection__9cCrowdSysR10FileParser);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_ReadSection(FileParser& file)
{
    char value[0x200];
    while (!file.IsEOF()) {
        char* key = file.GetName();
        for (int i = 0; i < 3; i++) {
            char name[0x200];
            sprintf(name, "TRICK%d", i + 1);
            if (strcasecmp(key, name) == 0) {
                file.AssignString(key, value);
                CrowdData[i].mTrick.Load(value, 0);
                break;
            }
            sprintf(name, "FALL%d", i + 1);
            if (strcasecmp(key, name) == 0) {
                file.AssignString(key, value);
                CrowdData[i].mFall.Load(value, 0);
                break;
            }
            sprintf(name, "ANTICIPATE%d", i + 1);
            if (strcasecmp(key, name) == 0) {
                file.AssignString(key, value);
                CrowdData[i].mAnticipate.Load(value, 0);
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

INCLUDE_ASM("sound/crowdsys", CROWD_SplitHandle__9cCrowdSysiPiT2);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_SplitHandle(int handle, int* instance, int* slot)
{
    *instance = handle & 0xFF;
    *slot = handle >> 8;
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_Stop__9cCrowdSysif);
#ifdef SKIP_ASM
// Stops a crowd sound over fadeTime.
void cCrowdSys::CROWD_Stop(int handle, float fadeTime)
{
    if (handle >= 0 && mpCrowdInstances) {
        int instance;
        int slot;
        CROWD_SplitHandle(handle, &instance, &slot);
        mpCrowdInstances[instance].StopSlot(slot, fadeTime);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_SetVolume__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_SetVolume(int handle, int value)
{
    if (handle >= 0 && mpCrowdInstances) {
        int instance;
        int slot;
        CROWD_SplitHandle(handle, &instance, &slot);
        mpCrowdInstances[instance].SetSlotVolume(slot, value);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_PlayTrick__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_PlayTrick(int intensity, int instance)
{
    if (mpCrowdInstances)
        mpCrowdInstances[instance].PlayTrick(intensity);
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_PlayFall__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_PlayFall(int intensity, int instance)
{
    if (mpCrowdInstances)
        mpCrowdInstances[instance].PlayFall(intensity);
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_StartAnticipate__9cCrowdSysi);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_StartAnticipate(int instance)
{
    if (mpCrowdInstances)
        mpCrowdInstances[instance].StartAnticipate();
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_StopAnticipate__9cCrowdSysi);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_StopAnticipate(int instance)
{
    if (mpCrowdInstances)
        mpCrowdInstances[instance].StopAnticipate();
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_Open__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_Open()
{
    OPTS_Open();
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_Play__9cCrowdSysi);
#ifdef SKIP_ASM
int cCrowdSys::CROWD_Play(int unknown)
{
    if (!mpCrowdInstances)
        return -1;
    int slot = mpCrowdInstances[OPTS_GetViewport()].AddSound(*this, unknown);
    if (slot >= 0)
        slot = (slot << 8) | OPTS_GetViewport();
    OPTS_Close();
    return slot;
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_StopAll__9cCrowdSys);
#ifdef SKIP_ASM
// Stops every instance, then the bank monitor's crowd swell callbacks.
void cCrowdSys::CROWD_StopAll()
{
    for (int i = 0; i < mNumInstances; i++)
        mpCrowdInstances[i].StopAll(0.0f);
    BANKMONITOR_DestroyAll(&cCrowdSys::UpdateSwellCallback);
}
#endif

INCLUDE_RODATA("sound/crowdsys", D_00483108);

INCLUDE_RODATA("sound/crowdsys", D_00483118);

INCLUDE_RODATA("sound/crowdsys", D_00483128);

INCLUDE_RODATA("sound/crowdsys", D_00483138);

INCLUDE_ASM("sound/crowdsys", UpdateSwellCallback__9cCrowdSysP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cCrowdSys::UpdateSwellCallback(cBankMonitorInstance* monitor, float delta)
{
    static_cast<tCrowdInstance*>(monitor->GetPtr())->UpdateSwell(monitor, delta);
}
#endif

INCLUDE_ASM("sound/crowdsys", GetInstanceIntensity__9cCrowdSysi);
#ifdef SKIP_ASM
int cCrowdSys::GetInstanceIntensity(int instance)
{
    if (instance < mNumInstances)
        return mpCrowdInstances[instance].Unknown18C;
    return 0;
}
#endif
