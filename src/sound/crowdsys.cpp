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
    mNumEventData = 0;
    for (int i = 4; i >= 0; i--)
        mpData[i] = 0;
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
    if (mNumEventData >= 5 || (mpData[mNumEventData] = static_cast<char*>(FILE_loadz(name, memFlags)), !mpData[mNumEventData]))
        return false;
    mNumEventData++;
    return true;
}
#endif

INCLUDE_ASM("sound/crowdsys", GetRandom__14tCrowdFileList);
#ifdef SKIP_ASM
char* tCrowdFileList::GetRandom()
{
    if (mNumEventData == 0)
        return 0;
    return mpData[BXrand() % mNumEventData];
}
#endif

INCLUDE_ASM("sound/crowdsys", Purge__14tCrowdFileList);
#ifdef SKIP_ASM
void tCrowdFileList::Purge()
{
    for (int i = 0; i < mNumEventData; i++) {
        delete[] mpData[i];
        mpData[i] = 0;
    }
    mNumEventData = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", __14tCrowdInstance);
#ifdef SKIP_ASM
tCrowdInstance::tCrowdInstance()
    : mViewPort(-1), mPosition(0.0f, 0.0f, 0.0f, 0.0f), mNumCrowdObjects(0), mBank(-1)
{
    mHandle = -1;
    mNumCrowdAmbience = 0;
    mVolume = 0;
    mVolControl = 0;
    mState = 0;
    mSwellTime = 0.0f;
    mLevel = 0;
    mAmbientCheerIntensity = keCrowdIntensity_Num;
    for (int i = 0; i < 15; i++) {
        mCrowdObjectsInfo[i].pCrowdObjectPos = 0;
        mCrowdObjectsInfo[i].mVolume = 0;
        mCrowdObjectsInfo[i].pInfo = 0;
    }
    for (int j = 0; j < 3; j++) {
        mCrowdAmbientInfo[j].mIndex = j;
        mCrowdAmbientInfo[j].sampleID = -1;
        mCrowdAmbientInfo[j].handle = -1;
        mCrowdAmbientInfo[j].numObjects = 0;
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
    return ((float*)&v.Vector.X)[i];
}

// Updates a crowd each frame (cCrowdInstance_Update in DevvyDont's decomp; name kept func_): finds the loudness
// weighted centre of the active slots (per sound as well when there are several), moves or restarts the looping
// ambience there, runs the anticipation cheer while a trick is charging, and remembers the centre and volume.
void tCrowdInstance::Update()
{
    if (mNumCrowdObjects == 0) {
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
    tCrowdSlot* pCurrCrowdObjectInfo;
    tCrowdEntry* pCurrAmbientInfo;
    do {
        pCurrCrowdObjectInfo = &mCrowdObjectsInfo[k];
        pCurrAmbientInfo = pCurrCrowdObjectInfo->pInfo;
        k++;
        if (pCurrCrowdObjectInfo->pCrowdObjectPos != 0) {
            break;
        }
    } while (k < 15);
    mean = *pCurrCrowdObjectInfo->pCrowdObjectPos;
    int best = pCurrCrowdObjectInfo->mVolume;
    entryPos[pCurrAmbientInfo->mIndex] = mean;
    entryMax[pCurrAmbientInfo->mIndex] = pCurrCrowdObjectInfo->mVolume;
    for (i = 1; i < mNumCrowdObjects; i++) {
        do {
            pCurrCrowdObjectInfo = &mCrowdObjectsInfo[k];
            pCurrAmbientInfo = pCurrCrowdObjectInfo->pInfo;
            k++;
            if (pCurrCrowdObjectInfo->pCrowdObjectPos != 0) {
                break;
            }
        } while (k < 15);
        float weight = (float)pCurrCrowdObjectInfo->mVolume / (float)(best + pCurrCrowdObjectInfo->mVolume);
        func_unknownComponent(mean, 0) += (func_unknownComponent(*pCurrCrowdObjectInfo->pCrowdObjectPos, 0) - func_unknownComponent(mean, 0)) * weight;
        func_unknownComponent(mean, 1) += (func_unknownComponent(*pCurrCrowdObjectInfo->pCrowdObjectPos, 1) - func_unknownComponent(mean, 1)) * weight;
        func_unknownComponent(mean, 2) += (func_unknownComponent(*pCurrCrowdObjectInfo->pCrowdObjectPos, 2) - func_unknownComponent(mean, 2)) * weight;
        if (best < pCurrCrowdObjectInfo->mVolume) {
            bonus += best >> 2;
            best = pCurrCrowdObjectInfo->mVolume;
        } else {
            bonus += pCurrCrowdObjectInfo->mVolume >> 2;
        }
        if (mNumCrowdAmbience >= 2) {
            weight = (float)pCurrCrowdObjectInfo->mVolume / (float)(entryMax[pCurrAmbientInfo->mIndex] + pCurrCrowdObjectInfo->mVolume);
            func_unknownComponent(entryPos[pCurrAmbientInfo->mIndex], 0) += (func_unknownComponent(*pCurrCrowdObjectInfo->pCrowdObjectPos, 0) - func_unknownComponent(entryPos[pCurrAmbientInfo->mIndex], 0)) * weight;
            func_unknownComponent(entryPos[pCurrAmbientInfo->mIndex], 1) += (func_unknownComponent(*pCurrCrowdObjectInfo->pCrowdObjectPos, 1) - func_unknownComponent(entryPos[pCurrAmbientInfo->mIndex], 1)) * weight;
            func_unknownComponent(entryPos[pCurrAmbientInfo->mIndex], 2) += (func_unknownComponent(*pCurrCrowdObjectInfo->pCrowdObjectPos, 2) - func_unknownComponent(entryPos[pCurrAmbientInfo->mIndex], 2)) * weight;
            if (entryMax[pCurrAmbientInfo->mIndex] < pCurrCrowdObjectInfo->mVolume) {
                entrySum[pCurrAmbientInfo->mIndex] += entryMax[pCurrAmbientInfo->mIndex] >> 2;
                entryMax[pCurrAmbientInfo->mIndex] = pCurrCrowdObjectInfo->mVolume;
            } else {
                entrySum[pCurrAmbientInfo->mIndex] += pCurrCrowdObjectInfo->mVolume >> 2;
            }
        }
    }
    best += bonus;
    if (mNumCrowdAmbience == 1) {
        if (pCurrAmbientInfo->handle >= 0) {
            pCurrAmbientInfo->mPosition = mean;
            cBankMonitorInstance* voice = gpCrowdSys->BANKMONITOR_GetHandle(pCurrAmbientInfo->handle, MONITOR_BANK);
            if (voice == 0) {
                gpCrowdSys->SFX_Begin(mBank, pCurrAmbientInfo->sampleID);
                gpCrowdSys->OPTS_Position(&pCurrAmbientInfo->mPosition);
                gpCrowdSys->OPTS_Vol(best);
                gpCrowdSys->OPTS_VolControl(mVolControl);
                gpCrowdSys->OPTS_ExternalVol(true);
                gpCrowdSys->OPTS_Callback(&cCrowdSys::UpdateSwellCallback);
                gpCrowdSys->OPTS_Ptr(this);
                gpCrowdSys->OPTS_CloseOnEnd(false);
                gpCrowdSys->OPTS_Viewport(mViewPort);
                pCurrAmbientInfo->handle = reinterpret_cast<cSSXAudio*>(gpCrowdSys)->SFX_End();
            } else {
                voice->mBaseVol = best;
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            pCurrAmbientInfo = &mCrowdAmbientInfo[i];
            if (pCurrAmbientInfo->numObjects != 0 && pCurrAmbientInfo->handle >= 0) {
                pCurrAmbientInfo->mPosition = entryPos[pCurrAmbientInfo->mIndex];
                cBankMonitorInstance* voice = gpCrowdSys->BANKMONITOR_GetHandle(pCurrAmbientInfo->handle, MONITOR_BANK);
                if (voice == 0) {
                    gpCrowdSys->SFX_Begin(mBank, pCurrAmbientInfo->sampleID);
                    gpCrowdSys->OPTS_Position(&pCurrAmbientInfo->mPosition);
                    gpCrowdSys->OPTS_Vol(entryMax[pCurrAmbientInfo->mIndex] + entrySum[pCurrAmbientInfo->mIndex]);
                    gpCrowdSys->OPTS_VolControl(mVolControl);
                    gpCrowdSys->OPTS_ExternalVol(true);
                    gpCrowdSys->OPTS_Viewport(mViewPort);
                    gpCrowdSys->OPTS_Callback(&cCrowdSys::UpdateSwellCallback);
                    gpCrowdSys->OPTS_Ptr(this);
                    gpCrowdSys->OPTS_CloseOnEnd(false);
                    pCurrAmbientInfo->handle = reinterpret_cast<cSSXAudio*>(gpCrowdSys)->SFX_End();
                } else {
                    voice->mBaseVol = entryMax[pCurrAmbientInfo->mIndex] + entrySum[pCurrAmbientInfo->mIndex];
                }
            }
        }
    }
    int pitch = 0x1000;
    int volume = 0x1000;
    if (mState != 0) {
        int level = gpCrowdSys->GetCrowdTrickLevel(mViewPort, &pitch, &volume);
        if (level == 1 || level == 2) {
            mLevel = level;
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
                gpCrowdSys->OPTS_Viewport(mViewPort);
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
            mLevel = 0;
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
    if (slot >= 0 && mCrowdObjectsInfo[slot].pCrowdObjectPos)
        mCrowdObjectsInfo[slot].mVolume = value;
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
    int active = mNumCrowdObjects;
    if (active >= 15 || !opts.OPTS_GetPos()) {
        return -1;
    }
    tCrowdSlot* pCurrCrowdObjectInfo = 0;
    int i;
    for (i = 0; i < 15; i++) {
        if (!pCurrCrowdObjectInfo && !mCrowdObjectsInfo[i].pCrowdObjectPos) {
            pCurrCrowdObjectInfo = &mCrowdObjectsInfo[i];
            index = i;
        }
    }
    mNumCrowdObjects++;
    pCurrCrowdObjectInfo->pCrowdObjectPos = opts.OPTS_GetPos();
    pCurrCrowdObjectInfo->mVolume = opts.OPTS_GetVol();
    i = 0;
    do {
        if (mCrowdAmbientInfo[i].sampleID == sound) {
            mCrowdAmbientInfo[i].numObjects++;
            pCurrCrowdObjectInfo->pInfo = &mCrowdAmbientInfo[i];
            break;
        }
        i++;
    } while (i < 3);
    if (mNumCrowdObjects == 1) {
        mViewPort = opts.OPTS_GetViewport();
        mVolControl = opts.OPTS_GetVolControl();
        mPosition = *pCurrCrowdObjectInfo->pCrowdObjectPos;
    }
    if (!pCurrCrowdObjectInfo->pInfo) {
        for (int k = 0; k < 3; k++) {
            if (mCrowdAmbientInfo[k].numObjects == 0) {
                pCurrCrowdObjectInfo->pInfo = &mCrowdAmbientInfo[k];
                mCrowdAmbientInfo[k].sampleID = sound;
                mCrowdAmbientInfo[k].numObjects++;
                mNumCrowdAmbience++;
                break;
            }
        }
        pCurrCrowdObjectInfo->pInfo->mPosition = *pCurrCrowdObjectInfo->pCrowdObjectPos;
        int bank = mBank;
        cCrowdSys* crowd = gpCrowdSys;
        crowd->OPTS_Open();
        crowd->mBank[crowd->mInst] = bank;
        crowd->mPatch[crowd->mInst] = sound;
        gpCrowdSys->OPTS_Position(&pCurrCrowdObjectInfo->pInfo->mPosition);
        gpCrowdSys->OPTS_Vol(pCurrCrowdObjectInfo->mVolume);
        gpCrowdSys->OPTS_VolControl(mVolControl);
        gpCrowdSys->OPTS_ExternalVol(true);
        gpCrowdSys->OPTS_Viewport(mViewPort);
        gpCrowdSys->OPTS_Callback(&cCrowdSys::UpdateSwellCallback);
        gpCrowdSys->OPTS_Ptr(this);
        gpCrowdSys->OPTS_CloseOnEnd(false);
        pCurrCrowdObjectInfo->pInfo->handle = reinterpret_cast<cSSXAudio*>(gpCrowdSys)->SFX_End();
    }
    return index;
}
#endif

INCLUDE_ASM("sound/crowdsys", StopSlot__14tCrowdInstanceif);
#ifdef SKIP_ASM
void tCrowdInstance::StopSlot(int crowdObjectHandle, float fadeTime)
{
    if (crowdObjectHandle >= 0 && mCrowdObjectsInfo[crowdObjectHandle].pCrowdObjectPos) {
        tCrowdEntry* pInfo = mCrowdObjectsInfo[crowdObjectHandle].pInfo;
        mNumCrowdObjects--;
        mCrowdObjectsInfo[crowdObjectHandle].pCrowdObjectPos = 0;
        mCrowdObjectsInfo[crowdObjectHandle].pInfo = 0;
        if (--pInfo->numObjects == 0) {
            if (pInfo->handle >= 0)
                gpCrowdSys->BANKMONITOR_StopHandle(pInfo->handle, fadeTime, MONITOR_BANK);
            pInfo->handle = -1;
            pInfo->sampleID = -1;
            mLevel = 0;
            mNumCrowdAmbience--;
        }
        if (mNumCrowdObjects == 0) {
            if (mSwellTime > 0.25f)
                mSwellTime = 0.25f;
            if (mHandle >= 0) {
                if (fadeTime == 0.0f)
                    gpCrowdSys->BANKMONITOR_StopHandle(mHandle, fadeTime, MONITOR_MIDI);
                mHandle = -1;
                if (mState == 2)
                    mState = 1;
            }
            mVolume = 0;
            mViewPort = -1;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", StopAll__14tCrowdInstancef);
#ifdef SKIP_ASM
void tCrowdInstance::StopAll(float fadeTime)
{
    for (int i = 0; i < 15; i++) {
        if (mCrowdObjectsInfo[i].pCrowdObjectPos)
            StopSlot(i, fadeTime);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", PlayTrick__14tCrowdInstancei);
#ifdef SKIP_ASM
void tCrowdInstance::PlayTrick(int intensity)
{
    StopSwell();
    if (mNumCrowdObjects != 0) {
        mAmbientCheerIntensity = intensity;
        tCrowdLevelData* data = &gpCrowdSys->CrowdData[intensity];
        mSwellTime = data->mAttack + data->mDecay;
        char* name = data->mTrick.GetRandom();
        if (name) {
            gpCrowdSys->MIDI_Open(mBank, name);
            gpCrowdSys->OPTS_Position(&mPosition);
            gpCrowdSys->OPTS_Vol(mVolume);
            gpCrowdSys->OPTS_VolControl(mVolControl);
            gpCrowdSys->OPTS_ExternalVol(true);
            gpCrowdSys->OPTS_Viewport(mViewPort);
            mHandle = gpCrowdSys->MIDI_Play();
            mLevel = intensity + 1;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", PlayFall__14tCrowdInstancei);
#ifdef SKIP_ASM
void tCrowdInstance::PlayFall(int intensity)
{
    StopSwell();
    if (mNumCrowdObjects != 0) {
        mAmbientCheerIntensity = intensity;
        tCrowdLevelData* data = &gpCrowdSys->CrowdData[intensity];
        mSwellTime = data->mAttack + data->mDecay;
        char* name = data->mFall.GetRandom();
        if (name) {
            gpCrowdSys->MIDI_Open(mBank, name);
            gpCrowdSys->OPTS_Position(&mPosition);
            gpCrowdSys->OPTS_Vol(mVolume);
            gpCrowdSys->OPTS_VolControl(mVolControl);
            gpCrowdSys->OPTS_ExternalVol(true);
            gpCrowdSys->OPTS_Viewport(mViewPort);
            mHandle = gpCrowdSys->MIDI_Play();
            mLevel = ~intensity;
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
    if (mSwellTime > 0.25f)
        mSwellTime = 0.25f;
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
    if (mSwellTime <= 0.0f)
        return;
    mSwellTime -= delta;
    tCrowdLevelData* data = &gpCrowdSys->CrowdData[mAmbientCheerIntensity];
    int bend = 64;
    if (mSwellTime > data->mDecay)
        bend = static_cast<int>(data->mMaxBend * (data->mAttack - (mSwellTime - data->mDecay)) / data->mAttack) + 64;
    else if (mSwellTime > 0.0f)
        bend = static_cast<int>(data->mMaxBend * mSwellTime / data->mDecay) + 64;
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
        return mpCrowdInstances[instance].mLevel;
    return 0;
}
#endif
