#include "common.h"
#include "bx/memman.h"
#include "string.h"
#include "sound/icepick/worldtriggermanager.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "sound/bankmanager.h"
#include "sound/crowdsys.h"
#include "object/instancenode.h"
#include "sound/icepick/worldsound.h"
#include "ai/rider.h"
#include "main/game.h"
#include "filesys.h"
#include "realmem.h"

#ifdef SKIP_ASM
cWorldTriggerManager* gWorldTriggerManager; // small data
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", WORLDTRIGGERMANAGER_Init__Fv);
#ifdef SKIP_ASM
void WORLDTRIGGERMANAGER_Init()
{
    if (gWorldTriggerManager == 0) {
        gWorldTriggerManager = new ("WorldTriggerManager", 0, 0) cWorldTriggerManager;
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", WORLDTRIGGERMANAGER_DeInit__Fv);
#ifdef SKIP_ASM
void WORLDTRIGGERMANAGER_DeInit()
{
    delete gWorldTriggerManager;
    gWorldTriggerManager = 0;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", __21cWorldTriggerInstance);
#ifdef SKIP_ASM
cWorldTriggerInstance::cWorldTriggerInstance()
{
    m_bInUse = false;
    m_iObjectRef = 0;
    m_iVolNum = 0;
    m_eAudioTrigger = kAUDIO_TRIGGER_NONE;
    m_fVolume = 0.0f;
    m_bPositional = false;
    m_vPosition.Vector.X = 0.0f;
    m_vPosition.Vector.Y = 0.0f;
    m_vPosition.Vector.Z = 0.0f;
    m_vPosition.Vector.W = 1.0f;
    m_iAudioHandle = -1;
    m_bTouch = false;
    m_bCrowdTrigger = false;
    strcpy(m_iSwapString, "");
    m_iBankReference = 0;
    m_iPatchReference = 0;
    m_iLastAnimFrame = -1.0f;
    m_bLastAnimFrameDecrease = false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", _$_21cWorldTriggerInstance);
#ifdef SKIP_ASM
cWorldTriggerInstance::~cWorldTriggerInstance()
{
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SameTriggerInstance__21cWorldTriggerInstanceiii);
#ifdef SKIP_ASM
bool cWorldTriggerInstance::SameTriggerInstance(int ObjectRef, int VolNum, int ViewPort)
{
    if (ObjectRef == m_iObjectRef && VolNum == m_iVolNum && ViewPort == m_iViewPort) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", Update__21cWorldTriggerInstance);
#ifdef SKIP_ASM
// Starts the trigger's sound once it can play (a swap trigger first attaches its bank), or keeps a playing one up
// to date: restarted on the first frame of a synced animation, its volume otherwise.
void cWorldTriggerInstance::Update()
{
    if (m_iAudioHandle == -1) {
        if (CrowdTrigger(m_eAudioTrigger)) {
            m_bCrowdTrigger = true;
        } else {
            m_bCrowdTrigger = false;
        }
        if (!m_bCrowdTrigger && gWorldTriggerManager->PlayingTriggerInstance(m_iObjectRef, m_iVolNum, this)) {
            Reset();
            return;
        }
        int bank;
        int patch;
        bool flag;
        bool found = TriggerToPatch(m_eAudioTrigger, bank, patch, flag, m_iViewPort, eTriggerToPatchCheck_General);
        m_iBankReference = bank;
        m_iPatchReference = patch;
        if (!found) {
            Reset();
            return;
        }
        if (flag) {
            m_iAudioHandle = -9999;
            return;
        }
        int attached = -1;
        if (bank == 3) {
            if (cAudioInterface::bxAudio()->GetFocusRider(-1)->ViewIndex != m_iViewPort) {
                Reset();
                return;
            }
            if (gWorldTriggerManager->SwapTriggerPlaying(m_eAudioTrigger) > 0) {
                Reset();
                return;
            }
            if (strcmp(m_iSwapString, "") == 0 && !SwapTriggerToString(m_eAudioTrigger, m_iSwapString)) {
                Reset();
                return;
            }
            attached = cAudioInterface::bxAudio()->LoadTriggerBank(m_iSwapString, bank);
        }
        if (!gWorldTriggerManager->AfterCollisionTrigger(m_eAudioTrigger) ||
            gWorldTriggerManager->ObjectHit(m_iObjectRef)) {
            if (bank == 3 && attached != 1) {
                return;
            }
            if (gWorldTriggerManager->SyncToAnimationTrigger(m_eAudioTrigger) &&
                !gWorldTriggerManager->ObjectRefFirstFrame(m_iObjectRef, this)) {
                m_iAudioHandle = -9999;
                return;
            }
            if (m_bCrowdTrigger) {
                reinterpret_cast<cCrowdSys*>(cAudioInterface::bxAudio())->CROWD_Open();
                cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Vol(static_cast<int>(m_fVolume * 127.0f));
                cAudioInterface::bxAudio()->GetStreamSys()->OPTS_VolControl(
                    cAudioInterface::bxAudio()->GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
                if (m_bPositional) {
                    cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Position(&m_vPosition);
                    cAudioInterface::bxAudio()->GetStreamSys()->OPTS_ExternalVol(true);
                    cAudioInterface::bxAudio()->GetStreamSys()->OPTS_CloseOnEnd(false);
                }
                cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Viewport(m_iViewPort);
                m_iAudioHandle = reinterpret_cast<cCrowdSys*>(cAudioInterface::bxAudio())->CROWD_Play(patch);
            } else {
                cAudioInterface::bxAudio()->SFX_Begin(bank, patch);
                cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Vol(static_cast<int>(m_fVolume * 127.0f));
                cAudioInterface::bxAudio()->GetStreamSys()->OPTS_VolControl(
                    cAudioInterface::bxAudio()->GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
                if (m_bPositional) {
                    cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Position(&m_vPosition);
                    cAudioInterface::bxAudio()->GetStreamSys()->OPTS_ExternalVol(true);
                    cAudioInterface::bxAudio()->GetStreamSys()->OPTS_CloseOnEnd(false);
                }
                cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Viewport(m_iViewPort);
                m_iAudioHandle = cAudioInterface::bxAudio()->SFX_End();
            }
        } else {
            Reset();
        }
    } else if (gWorldTriggerManager->SyncToAnimationTrigger(m_eAudioTrigger) &&
               gWorldTriggerManager->ObjectRefFirstFrame(m_iObjectRef, this)) {
        if (m_iAudioHandle != -9999) {
            cAudioInterface::bxAudio()->GetStreamSys()->BANKMONITOR_StopHandle(m_iAudioHandle, 0.1f, MONITOR_BANK);
        }
        cAudioInterface::bxAudio()->SFX_Begin(m_iBankReference, m_iPatchReference);
        cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Vol(static_cast<int>(m_fVolume * 127.0f));
        cAudioInterface::bxAudio()->GetStreamSys()->OPTS_VolControl(
            cAudioInterface::bxAudio()->GetCurrAppliedVolumePtr(keVolumeControl_SFX, 0));
        if (m_bPositional) {
            cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Position(&m_vPosition);
            cAudioInterface::bxAudio()->GetStreamSys()->OPTS_ExternalVol(true);
            cAudioInterface::bxAudio()->GetStreamSys()->OPTS_CloseOnEnd(false);
        }
        cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Viewport(m_iViewPort);
        m_iAudioHandle = cAudioInterface::bxAudio()->SFX_End();
    } else if (m_bCrowdTrigger) {
        if (m_iAudioHandle != -9999) {
            reinterpret_cast<cCrowdSys*>(cAudioInterface::bxAudio())
                ->CROWD_SetVolume(m_iAudioHandle, static_cast<int>(m_fVolume * 127.0f));
        }
    } else if (m_iAudioHandle != -9999) {
        cBankMonitorInstance* instance =
            cAudioInterface::bxAudio()->GetStreamSys()->BANKMONITOR_GetHandle(m_iAudioHandle, MONITOR_BANK);
        if (instance) {
            instance->UpdateVol(static_cast<int>(m_fVolume * 127.0f));
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", Stop__21cWorldTriggerInstance);
#ifdef SKIP_ASM
// Fades the trigger's sound out (crowd sounds have their own stop) and forgets it.
void cWorldTriggerInstance::Stop()
{
    if (m_bCrowdTrigger) {
        if (m_iAudioHandle != -9999) {
            reinterpret_cast<cCrowdSys*>(cAudioInterface::bxAudio())->CROWD_Stop(m_iAudioHandle, 0.25f);
        }
    } else if (m_iAudioHandle != -9999) {
        cAudioInterface::bxAudio()->GetStreamSys()->BANKMONITOR_StopHandle(m_iAudioHandle, 0.25f, MONITOR_BANK);
    }
    m_iAudioHandle = -1;
    strcpy(m_iSwapString, "");
    m_iBankReference = 0;
    m_iPatchReference = 0;
    m_iLastAnimFrame = -1.0f;
    m_bLastAnimFrameDecrease = false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", TriggerToPatch__21cWorldTriggerInstanceiRiT2Rbi20eTriggerToPatchCheck);
#ifdef SKIP_ASM
bool cWorldTriggerInstance::TriggerToPatch(int trigger, int& bank, int& patch, bool& noaudio, int viewport,
                                           eTriggerToPatchCheck check)
{
    return gWorldTriggerManager->TriggerToPatch(trigger, bank, patch, noaudio, viewport, check);
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", CrowdTrigger__21cWorldTriggerInstancei);
#ifdef SKIP_ASM
bool cWorldTriggerInstance::CrowdTrigger(int trigger)
{
    int patch;
    int instance;
    bool flag;
    gWorldTriggerManager->TriggerToPatch(trigger, patch, instance, flag, 0, eTriggerToPatchCheck_Crowd);
    return patch == 5;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SwapTriggerToString__21cWorldTriggerInstanceiPc);
#ifdef SKIP_ASM
bool cWorldTriggerInstance::SwapTriggerToString(int trigger, char* string)
{
    return gWorldTriggerManager->SwapTriggerToString(trigger, string);
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", Reset__21cWorldTriggerInstance);
#ifdef SKIP_ASM
void cWorldTriggerInstance::Reset()
{
    SetInUse(false);
    Touch(false);
    m_iAudioHandle = -1;
    strcpy(m_iSwapString, "");
    m_iBankReference = 0;
    m_iPatchReference = 0;
    m_iLastAnimFrame = -1.0f;
    m_bLastAnimFrameDecrease = false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", __20cWorldTriggerManager);
#ifdef SKIP_ASM
cWorldTriggerManager::cWorldTriggerManager()
{
    mNumHitObjects = 0;
    mLastHitObject = -1;
    mLastHitObjectChecked = -1;
    mLastHitObjectResult = false;
    mMonitorTriggers = true;
    m_aWorldTriggerInstances = new ("m_aWorldTriggerInstances", 0, 0) cWorldTriggerInstance[40];
    m_pcTriggerInfoFile = 0;
    LoadTriggerInfo();
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", _$_20cWorldTriggerManager);
#ifdef SKIP_ASM
cWorldTriggerManager::~cWorldTriggerManager()
{
    delete[] m_aWorldTriggerInstances;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", LoadTriggerInfo__20cWorldTriggerManager);
#ifdef SKIP_ASM
// The trigger settings file's path (see docs/unnamed_symbols.md).
extern const char* kpTriggerInfoFilename;

bool cWorldTriggerManager::LoadTriggerInfo()
{
    if (BXFILE_exists(kpTriggerInfoFilename)) {
        char* file = FILE_loadpack(kpTriggerInfoFilename, 0);
        m_pcTriggerInfoFile = file;
        tTriggerTypeFileHeader* header = reinterpret_cast<tTriggerTypeFileHeader*>(file);
        if (header->m_cEndian != 0) {
            return false;
        }
        // The first two entries have no settings in the file.
        m_iNumTriggers = header->m_iNumInstance + 2;
        m_aTriggerInfo = new ("m_aTriggerInfoInstances", 0, 0) tTriggerTypePointer[m_iNumTriggers];
        char* data = file + sizeof(tTriggerTypeFileHeader);
        for (int i = 2; i < m_iNumTriggers; i++) {
            tTriggerType* type = reinterpret_cast<tTriggerType*>(data);
            m_aTriggerInfo[i].m_TriggerType = type->m_TriggerType;
            m_aTriggerInfo[i].m_pTriggerTypeStruct = type;
            // Each type's settings have their own size.
            if (type->m_TriggerType == eTRIGGERTYPE_Banked) {
                data += 0x18;
            } else if (type->m_TriggerType == eTRIGGERTYPE_Random) {
                data += 0x38;
            } else if (type->m_TriggerType == eTRIGGERTYPE_Swap) {
                data += 0x30;
            } else if (type->m_TriggerType == eTRIGGERTYPE_Advanced) {
                data += 0x10;
            }
        }
    } else {
        m_pcTriggerInfoFile = 0;
        m_iNumTriggers = 0;
        m_aTriggerInfo = 0;
    }
    return true;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", UnloadTriggerInfo__20cWorldTriggerManager);
#ifdef SKIP_ASM
// Frees the trigger settings file and the table built from it.
void cWorldTriggerManager::UnloadTriggerInfo()
{
    if (m_pcTriggerInfoFile != 0) {
        MEM_free(m_pcTriggerInfoFile);
        m_pcTriggerInfoFile = 0;
        if (m_aTriggerInfo != 0) {
            delete[] m_aTriggerInfo;
        }
        m_iNumTriggers = 0;
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", GetFreeInstance__20cWorldTriggerManager);
#ifdef SKIP_ASM
cWorldTriggerInstance* cWorldTriggerManager::GetFreeInstance()
{
    for (int i = 0; i < 40; i++) {
        if (!m_aWorldTriggerInstances[i].InUse()) {
            return &m_aWorldTriggerInstances[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", GetTriggerInstance__20cWorldTriggerManageriii);
#ifdef SKIP_ASM
cWorldTriggerInstance* cWorldTriggerManager::GetTriggerInstance(int ObjectRef, int VolNum, int ViewPort)
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].InUse() &&
            m_aWorldTriggerInstances[i].SameTriggerInstance(ObjectRef, VolNum, ViewPort)) {
            return &m_aWorldTriggerInstances[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", HandleTrigger__20cWorldTriggerManageriiiifbG8t3Vector);
#ifdef SKIP_ASM
// Keeps the trigger's sound instance up to date, starting one for a new trigger.
void cWorldTriggerManager::HandleTrigger(int ObjectRef, int VolNum, int ViewPort, int AudioTrigger, float Volume,
                                         bool Positional, t3Vector Position)
{
    if (mMonitorTriggers) {
        cWorldTriggerInstance* instance = GetTriggerInstance(ObjectRef, VolNum, ViewPort);
        if (instance == 0) {
            t4Vector start;
            start = t4Vector(Position.Vector.X, Position.Vector.Y, Position.Vector.Z, 1.0f);
            instance = GetFreeInstance();
            instance->m_bInUse = true;
            instance->m_iObjectRef = ObjectRef;
            instance->m_iVolNum = VolNum;
            instance->m_iViewPort = ViewPort;
            instance->m_eAudioTrigger = AudioTrigger;
            instance->m_fVolume = Volume;
            instance->m_bPositional = Positional;
            instance->m_vPosition = start;
        } else {
            instance->m_fVolume = Volume;
        }
        instance->Touch(true);
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", Update__20cWorldTriggerManager);
#ifdef SKIP_ASM
// Updates the triggers touched this frame; the others are released.
void cWorldTriggerManager::Update()
{
    if (cAudioInterface::bxAudio()->GetSFXPaused()) {
        return;
    }
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].InUse() == true) {
            if (!m_aWorldTriggerInstances[i].Touched()) {
                if (strcmp(m_aWorldTriggerInstances[i].GetSwapString(), "") != 0) {
                    cAudioInterface::bxAudio()->SwapBankStopped(m_aWorldTriggerInstances[i].GetSwapString());
                }
                m_aWorldTriggerInstances[i].SetInUse(false);
                m_aWorldTriggerInstances[i].Stop();
            } else {
                m_aWorldTriggerInstances[i].Update();
            }
            m_aWorldTriggerInstances[i].Touch(false);
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", StopAllTriggers__20cWorldTriggerManager);
#ifdef SKIP_ASM
void cWorldTriggerManager::StopAllTriggers()
{
    for (int i = 0; i < 40; i++)
    {
        if (m_aWorldTriggerInstances[i].InUse() == true)
        {
            m_aWorldTriggerInstances[i].SetInUse(false);
            m_aWorldTriggerInstances[i].Stop();
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", StopTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Stops every instance playing an audio trigger.
void cWorldTriggerManager::StopTrigger(int audioTrigger)
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].InUse() == true
            && m_aWorldTriggerInstances[i].GetAudioTrigger() == audioTrigger) {
            m_aWorldTriggerInstances[i].SetInUse(false);
            m_aWorldTriggerInstances[i].Stop();
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", HandleCollision__20cWorldTriggerManageriiPC6cRideri);
#ifdef SKIP_ASM
// The bank and patch are copied before OPTS_Open (its stores could reach them through the references).
int cWorldTriggerManager::HandleCollision(int Inst, int AudioTrigger, const cRider* Rider, int Vol)
{
    if (m_aTriggerInfo[AudioTrigger].m_TriggerType == eTRIGGERTYPE_Swap) {
        return -1;
    }
    if (Inst) {
        if (Inst != mLastHitObject && HasAfterCollisionTrigger(Inst)) {
            AddHitObject(Inst);
        }
        mLastHitObject = Inst;
    }
    int bank;
    int patch;
    bool flag;
    if (TriggerToPatch(AudioTrigger, bank, patch, flag, 1, eTriggerToPatchCheck_General) && !flag) {
        cSSXAudio* audio = cAudioInterface::bxAudio();
        int b = bank;
        int p = patch;
        static_cast<cBankSys*>(audio)->OPTS_Open();
        audio->cBankSys::mBank[static_cast<cBankSys*>(audio)->mInst] = b;
        audio->cBankSys::mPatch[static_cast<cBankSys*>(audio)->mInst] = p;
        cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Vol(Vol);
        cAudioInterface::bxAudio()->GetStreamSys()->OPTS_VolControl(
            cAudioInterface::bxAudio()->GetCurrAppliedVolumePtr(keVolumeControl_Collision, 0));
        if (Rider) {
            cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Position(&Rider->Orientation.P);
            cAudioInterface::bxAudio()->GetStreamSys()->OPTS_Viewport(cAudioInterface::bxAudio()->GetClosestCamera(Rider));
            cAudioInterface::bxAudio()->GetStreamSys()->OPTS_StaticPos();
        }
        return cAudioInterface::bxAudio()->SFX_End();
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", TriggerToPatch__20cWorldTriggerManageriRiT2Rbi20eTriggerToPatchCheck);
#ifdef SKIP_ASM
// Gives the patch and instance a trigger plays; false for an unknown trigger. Advanced (and other) triggers
// are only resolved for the general check.
bool cWorldTriggerManager::TriggerToPatch(int trigger, int& bank, int& patch, bool& noaudio, int viewport,
                                          eTriggerToPatchCheck check)
{
    noaudio = false;
    if (trigger >= m_iNumTriggers) {
        bank = 0;
        patch = 0;
        return false;
    }
    bool result = true;
    if (m_aTriggerInfo[trigger].m_TriggerType == eTRIGGERTYPE_Swap) {
        bank = 3;
        patch = 0;
    } else if (m_aTriggerInfo[trigger].m_TriggerType == eTRIGGERTYPE_Banked) {
        bank = static_cast<tBankedTriggerType*>(m_aTriggerInfo[trigger].m_pTriggerTypeStruct)->Patch;
        patch = static_cast<tBankedTriggerType*>(m_aTriggerInfo[trigger].m_pTriggerTypeStruct)->Instance;
    } else if (m_aTriggerInfo[trigger].m_TriggerType == eTRIGGERTYPE_Random) {
        bank = static_cast<tRandomTriggerType*>(m_aTriggerInfo[trigger].m_pTriggerTypeStruct)->Patch;
        int random = cAudioInterface::bxAudio()->GetStreamSys()->SndRand() & 0x7FFF;
        tRandomTriggerType* type =
            static_cast<tRandomTriggerType*>(m_aTriggerInfo[trigger].m_pTriggerTypeStruct);
        int roll = random * type->WeightRange / 0x7FFFu;
        if (roll < type->Weight[0]) {
            patch = type->Instance[0];
        } else if (roll < type->Weight[1] + type->Weight[0]) {
            patch = type->Instance[1];
        } else if (roll < type->Weight[2] + type->Weight[1] + type->Weight[0]) {
            patch = type->Instance[2];
        } else {
            patch = type->Instance[3];
        }
    } else if (check == eTriggerToPatchCheck_General) {
        result = AdvancedTriggerToPatch(trigger, bank, patch, noaudio, viewport);
    }
    return result;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", AdvancedTriggerToPatch__20cWorldTriggerManageriRiT2Rbi);
#ifdef SKIP_ASM
bool cWorldTriggerManager::AdvancedTriggerToPatch(int trigger, int& bank, int& patch, bool& noaudio, int viewport)
{
    bool result = false;
    bank = 0;
    patch = 0;
    noaudio = false;
    if (trigger == kAUDIO_TRIGGER_PA_Trigger) {
        noaudio = true;
        result = cAudioInterface::bxAudio()->FinishPASpeech(0, true, viewport);
    }
    return result;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SwapTriggerToString__20cWorldTriggerManageriPc);
#ifdef SKIP_ASM
// Writes the string a swap or advanced trigger stands for; false for other triggers.
bool cWorldTriggerManager::SwapTriggerToString(int trigger, char* string)
{
    if (trigger < m_iNumTriggers) {
        if (m_aTriggerInfo[trigger].m_TriggerType == eTRIGGERTYPE_Swap) {
            strcpy(string, m_aTriggerInfo[trigger].m_pTriggerTypeStruct->getSwapString());
            return true;
        } else if (m_aTriggerInfo[trigger].m_TriggerType == eTRIGGERTYPE_Advanced) {
            return AdvancedTriggerToString(trigger, string);
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", AdvancedTriggerToString__20cWorldTriggerManageriPc);
#ifdef SKIP_ASM
// No advanced trigger has a text form (the PSP build only asserts on the buffer).
bool cWorldTriggerManager::AdvancedTriggerToString(int trigger, char* string)
{
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SwapTriggerPlaying__20cWorldTriggerManageri);
#ifdef SKIP_ASM
int cWorldTriggerManager::SwapTriggerPlaying(int OtherThan)
{
    int count = 0;
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].InUse() == true
            && strcmp(m_aWorldTriggerInstances[i].GetSwapString(), "") != 0
            && m_aWorldTriggerInstances[i].GetAudioTrigger() != OtherThan) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", PlayingTriggerInstance__20cWorldTriggerManageriiP21cWorldTriggerInstance);
#ifdef SKIP_ASM
// Whether another instance than the skipped one is in use for the same object and volume.
bool cWorldTriggerManager::PlayingTriggerInstance(int ObjectRef, int VolNum, cWorldTriggerInstance* Inst)
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].InUse() == true && &m_aWorldTriggerInstances[i] != Inst
            && m_aWorldTriggerInstances[i].GetObjectRef() == ObjectRef
            && m_aWorldTriggerInstances[i].GetVolNum() == VolNum) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", HasAfterCollisionTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether any of the object's four volume triggers waits for the object to be hit.
bool cWorldTriggerManager::HasAfterCollisionTrigger(int pInst)
{
    int triggers[4];
    cAudioInterface::getGame()->getWorldSound()->GetAudioVolumeTriggers(
        reinterpret_cast<tInstanceRecord*>(pInst), triggers[0], triggers[1], triggers[2], triggers[3]);
    if (AfterCollisionTrigger(triggers[0])) {
        return true;
    }
    if (AfterCollisionTrigger(triggers[1])) {
        return true;
    }
    if (AfterCollisionTrigger(triggers[2])) {
        return true;
    }
    if (AfterCollisionTrigger(triggers[3])) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", AfterCollisionTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether a trigger waits for its object to be hit. Triggers 0 and 1 never do.
bool cWorldTriggerManager::AfterCollisionTrigger(int trigger)
{
    if (trigger == 0 || trigger == 1) {
        return false;
    }
    return m_aTriggerInfo[trigger].m_pTriggerTypeStruct->m_HitObjectTrigger == 1;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", ObjectHit__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether an object has been hit. The last answer is cached.
bool cWorldTriggerManager::ObjectHit(int Inst)
{
    if (Inst == mLastHitObjectChecked) {
        return mLastHitObjectResult;
    }
    mLastHitObjectChecked = Inst;
    for (int i = mNumHitObjects - 1; i >= 0; i--) {
        if (mHitObjects[i] == Inst) {
            mLastHitObjectResult = true;
            return true;
        }
    }
    mLastHitObjectResult = false;
    return false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", AddHitObject__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Remembers an object that has been hit (once; the list holds 200).
void cWorldTriggerManager::AddHitObject(int Inst)
{
    if (!ObjectHit(Inst)) {
        if (mNumHitObjects < 200) {
            mHitObjects[mNumHitObjects] = Inst;
            mNumHitObjects++;
        }
        mLastHitObjectChecked = -1;
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", Reset__20cWorldTriggerManager);
#ifdef SKIP_ASM
void cWorldTriggerManager::Reset()
{
    StopAllTriggers();
    ResetStates();
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", ResetStates__20cWorldTriggerManager);
#ifdef SKIP_ASM
void cWorldTriggerManager::ResetStates()
{
    mNumHitObjects = 0;
    mLastHitObject = -1;
    mLastHitObjectChecked = -1;
    mLastHitObjectResult = false;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SwapTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
// Whether a trigger swaps a sound bank.
bool cWorldTriggerManager::SwapTrigger(int trigger)
{
    int patch;
    int instance;
    bool flag;
    TriggerToPatch(trigger, patch, instance, flag, 0, eTriggerToPatchCheck_Swap);
    return patch == 3;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", MonitorTriggers__20cWorldTriggerManagerbT1);
#ifdef SKIP_ASM
void cWorldTriggerManager::MonitorTriggers(bool monitor, bool delayed)
{
    if (!monitor || !delayed) {
        mMonitorTriggers = monitor;
    } else {
        cAudioInterface::bxAudio()->DelayMonitorTriggers();
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", SyncToAnimationTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
bool cWorldTriggerManager::SyncToAnimationTrigger(int trigger)
{
    if (trigger == 0 || trigger == 1) {
        return false;
    }
    return m_aTriggerInfo[trigger].m_pTriggerTypeStruct->m_SyncToAnimation == 1;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", ObjectRefFirstFrame__20cWorldTriggerManageriP21cWorldTriggerInstance);
#ifdef SKIP_ASM
bool cWorldTriggerManager::ObjectRefFirstFrame(int ObjectRef, cWorldTriggerInstance* Inst)
{
    cInstanceNode* node = reinterpret_cast<tInstanceRecord*>(ObjectRef)->m_pActiveNode;
    if (node == 0) {
        return false;
    }
    float lastFrame = Inst->m_iLastAnimFrame;
    float frame = node->getAnimFrame();
    bool decreasing = frame < lastFrame;
    bool result = Inst->m_bLastAnimFrameDecrease && !decreasing;
    Inst->m_iLastAnimFrame = frame;
    Inst->m_bLastAnimFrameDecrease = decreasing;
    return result;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", DuckAmbientAudioTrigger__20cWorldTriggerManageri);
#ifdef SKIP_ASM
bool cWorldTriggerManager::DuckAmbientAudioTrigger(int trigger)
{
    if (trigger == 0 || trigger == 1) {
        return false;
    }
    return m_aTriggerInfo[trigger].m_pTriggerTypeStruct->m_DuckAmbientAudio == 1;
}
#endif

INCLUDE_ASM("sound/icepick/worldtriggermanager", TouchAllUsed__20cWorldTriggerManager);
#ifdef SKIP_ASM
// Marks every instance in use as touched.
void cWorldTriggerManager::TouchAllUsed()
{
    for (int i = 0; i < 40; i++) {
        if (m_aWorldTriggerInstances[i].InUse() == true) {
            m_aWorldTriggerInstances[i].Touch(true);
        }
    }
}
#endif

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_00483588);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_004835A0);

INCLUDE_RODATA("sound/icepick/worldtriggermanager", D_004835C0);

