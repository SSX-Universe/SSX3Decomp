#ifndef SOUND_ICEPICK_WORLDTRIGGERMANAGER_H
#define SOUND_ICEPICK_WORLDTRIGGERMANAGER_H

#include "common.h"
#include "vector.h"

// World audio triggers (PSP names). The trigger list itself is level data, so only the values the code tests are
// declared: NONE is what a free instance holds, and AdvancedTriggerToPatch hands PA_Trigger (77 in both builds) to
// the speech system. The PSP's other 93 level triggers are not declared (no PS2 evidence).
enum eAudioTrigger {
    kAUDIO_TRIGGER_NONE = 0,
    kAUDIO_TRIGGER_PA_Trigger = 77,
};

enum eTriggerType {
    eTRIGGERTYPE_None = 0,
    eTRIGGERTYPE_Banked = 1,
    eTRIGGERTYPE_Random = 2,
    eTRIGGERTYPE_Swap = 3,
    eTRIGGERTYPE_Advanced = 4,
    eTRIGGERTYPE_Max = 5,
};

// The settings of one trigger type (names from the PSP build). Size 0x10.
struct tTriggerType {
    // A swap trigger's string follows its settings.
    const char* getSwapString() const { return reinterpret_cast<const char*>(this + 1); }

    /* 0x0 */ int m_TriggerType; // eTriggerType
    /* 0x4 */ int m_HitObjectTrigger;
    /* 0x8 */ int m_SyncToAnimation;
    /* 0xC */ int m_DuckAmbientAudio;
};

// A banked trigger's settings (no source name; 0x18 bytes in the file).
struct tUnknownBankedTriggerType : public tTriggerType {
    /* 0x10 */ int Patch;
    /* 0x14 */ int Instance;
};

// A random trigger's settings: one patch and four instances with their weights (no source name; 0x38 bytes
// in the file).
struct tUnknownRandomTriggerType : public tTriggerType {
    /* 0x10 */ int Patch;
    /* 0x14 */ int Instance[4];
    /* 0x24 */ int Weight[4]; // the last one isn't read: the last instance takes what is left
    /* 0x34 */ int WeightRange; // the random roll's range
};

// The start of the trigger settings file; the trigger types follow it (PSP name). Size 0xC.
struct tTriggerTypeFileHeader {
    /* 0x0 */ char m_cEndian; // 0 for a file this build can read
    /* 0x1 */ char m_cPad[3];
    /* 0x4 */ float m_fVersion;
    /* 0x8 */ int m_iNumInstance;
};

// Size 0x8.
struct tTriggerTypePointer {
    /* 0x0 */ int m_TriggerType; // eTriggerType
    /* 0x4 */ tTriggerType* m_pTriggerTypeStruct;
};

// One world sound trigger. Size 0x70. Only the members used by decompiled code are declared.
enum eTriggerToPatchCheck {
    eTriggerToPatchCheck_General = 0,
    eTriggerToPatchCheck_Crowd = 1,
    eTriggerToPatchCheck_Swap = 2,
};

class cWorldTriggerInstance {
public:
    cWorldTriggerInstance();
    ~cWorldTriggerInstance();
    bool TriggerToPatch(int trigger, int& patch, int& instance, bool& flag, int index, eTriggerToPatchCheck check);
    bool InUse() const { return m_bInUse; }
    char* GetSwapString() { return m_iSwapString; }
    bool Touched() const { return m_bTouch; }
    void Update();
    int GetAudioTrigger() const { return m_eAudioTrigger; }
    int GetObjectRef() const { return m_iObjectRef; }
    int GetVolNum() const { return m_iVolNum; }
    bool CrowdTrigger(int trigger);
    void SetInUse(bool inUse) { m_bInUse = inUse; }
    void Touch(bool touch) { m_bTouch = touch; }
    void Reset();
    void Stop();
    bool SwapTriggerToString(int type, char* text);
    bool SameTriggerInstance(int objectRef, int volNum, int viewPort);

    /* 0x00 */ bool m_bInUse;
    /* 0x04 */ int m_iObjectRef;
    /* 0x08 */ int m_iVolNum;
    /* 0x0C */ int m_eAudioTrigger;
    /* 0x10 */ float m_fVolume;
    /* 0x14 */ bool m_bPositional;
    /* 0x20 */ t4Vector m_vPosition;
    /* 0x30 */ int m_iAudioHandle;
    /* 0x34 */ bool m_bTouch;
    /* 0x38 */ bool m_bCrowdTrigger;
    /* 0x3C */ int m_iViewPort; // PSP 0x38
    /* 0x40 */ char m_iSwapString[31]; // PSP 0x3C
    /* 0x60 */ int m_iBankReference;
    /* 0x64 */ int m_iPatchReference;
    /* 0x68 */ float m_iLastAnimFrame;
    /* 0x6C */ bool m_bLastAnimFrameDecrease;
};

// Tracks which world sound triggers the camera is in. Size 0x344. Same layout as the PSP build, with 4-byte bools.
// Only the members used by decompiled code are named.
class cWorldTriggerManager {
public:
    bool TriggerToPatch(int trigger, int& patch, int& instance, bool& flag, int index, eTriggerToPatchCheck check);
    cWorldTriggerManager();
    ~cWorldTriggerManager();
    bool LoadTriggerInfo();
    bool AdvancedTriggerToPatch(int trigger, int& patch, int& instance, bool& flag, int viewPort);
    cWorldTriggerInstance* GetFreeInstance();
    cWorldTriggerInstance* GetTriggerInstance(int objectRef, int volNum, int viewPort);
    bool PlayingTriggerInstance(int objectRef, int volNum, cWorldTriggerInstance* skip);
    void HandleTrigger(int objectRef, int volNum, int viewPort, int audioTrigger, float volume, bool positional,
                       t3Vector position);
    bool AfterCollisionTrigger(int trigger);
    bool HasAfterCollisionTrigger(int objectRef);
    bool ObjectHit(int objectRef);
    void AddHitObject(int objectRef);
    void Reset();
    void Update();
    void StopAllTriggers();
    void TouchAllUsed();
    void ResetStates();
    // Plays a collision sound for an instance; returns its handle, or a negative value (PSP name).
    int HandleCollision(int instance, int sound, const class cRider* rider, int vol);
    void UnloadTriggerInfo();
    void StopTrigger(int audioTrigger);
    // Whether a trigger swaps a sound bank.
    bool SwapTrigger(int trigger);
    // Turning monitoring on can be delayed (see cSSXAudio::DelayMonitorTriggers).
    void MonitorTriggers(bool monitor, bool delayed);
    bool DuckAmbientAudioTrigger(int trigger);
    bool AdvancedTriggerToString(int type, char* text);
    bool SyncToAnimationTrigger(int type);
    bool SwapTriggerToString(int type, char* text);
    // How many playing swap sounds belong to another audio trigger.
    int SwapTriggerPlaying(int trigger);
    // objectRef is the instance record's address. True when its animation stops running backwards.
    bool ObjectRefFirstFrame(int objectRef, cWorldTriggerInstance* instance);

    /* 0x000 */ cWorldTriggerInstance* m_aWorldTriggerInstances;
    /* 0x004 */ int mHitObjects[200];
    /* 0x324 */ int mNumHitObjects;
    /* 0x328 */ int mLastHitObject;
    /* 0x32C */ int mLastHitObjectChecked;
    /* 0x330 */ bool mLastHitObjectResult;
    /* 0x334 */ bool mMonitorTriggers;
    /* 0x338 */ char* m_pcTriggerInfoFile;
    /* 0x33C */ tTriggerTypePointer* m_aTriggerInfo;
    /* 0x340 */ int m_iNumTriggers;
};

// Creates the world trigger manager if it does not exist yet.
void WORLDTRIGGERMANAGER_Init();
// Deletes the world trigger manager.
void WORLDTRIGGERMANAGER_DeInit();

// The one world trigger manager.
extern cWorldTriggerManager* gWorldTriggerManager;

#endif /* SOUND_ICEPICK_WORLDTRIGGERMANAGER_H */
