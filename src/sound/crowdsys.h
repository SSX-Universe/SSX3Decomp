#ifndef SOUND_CROWDSYS_H
#define SOUND_CROWDSYS_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "sound/fileparser.h"
#include "sound/midisys.h"

// Crowd intensity levels. Only the count's name is known (July 17 assert "mAmbientCheerIntensity !=
// keCrowdIntensity_Num", compared with 3).
enum eCrowdIntensity {
    keCrowdIntensity_Num = 3
};

// A list of up to five loaded files, one of which is picked at random (no source name). Size 0x18.
struct tCrowdFileList {
    tCrowdFileList();
    ~tCrowdFileList();
    bool Load(const char* name, int memFlags); // loads a file into the next free slot
    char* GetRandom();                              // a random loaded file, or 0
    void Purge();                               // frees the files

    // July 17 names ("mNumEventData < kCROWDSYS_MAXVARIATIONS_PER_CATEGORY", "mpData[ mNumEventData ] == NULL" in Load).
    /* 0x00 */ int mNumEventData;
    /* 0x04 */ char* mpData[5];
};

// The data for one intensity level (no source name), filled from CROWD.INF. Size 0x54, the stride in
// cCrowdSys::CROWD_GetData. The member names are the CROWD.INF keys.
struct tCrowdLevelData {
    /* 0x00 */ tCrowdFileList mTrick;
    /* 0x18 */ tCrowdFileList mFall;
    /* 0x30 */ tCrowdFileList mAnticipate;
    /* 0x48 */ float mAttack;
    /* 0x4C */ float mDecay;
    /* 0x50 */ float mMaxBend;
};

class cBankMonitorInstance;
class cSndPlayOpts;


// One of an instance's three sounds at 0xE0 (no type name known), shared by the slots that play it. Size 0x30.
// sampleID, handle and numObjects are the July 17 asserts' names ("mCrowdAmbientInfo[ iCount ].handle == -1",
// "mCrowdAmbientInfo[ iCount ].sampleID == -1", "pInfo->numObjects"), at the same offsets there.
struct tCrowdEntry {
    tCrowdEntry() {}
    /* 0x00 */ int sampleID;   // the sound id it plays (AddSound's last argument), -1 when free
    /* 0x04 */ int handle;     // the bank monitor handle, -1 when stopped
    /* 0x08 */ int numObjects; // how many slots use it
    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ t4Vector mPosition; // the playing position, handed to the play options
    /* 0x20 */ int mIndex;
    /* 0x24 */ char Unknown24[0xC];
};

// One of an instance's fifteen sound slots (no type name known). Size 0xC. pCrowdObjectPos and pInfo are the July 17
// asserts' names ("mCrowdObjectsInfo[ crowdObjectHandle ].pCrowdObjectPos != NULL", "pCurrCrowdObjectInfo->pInfo").
struct tCrowdSlot {
    /* 0x0 */ const t4Vector* pCrowdObjectPos; // the play options' position; non-null while the slot is in use
    /* 0x4 */ int mVolume;                     // descriptive name: the play options' volume
    /* 0x8 */ tCrowdEntry* pInfo;
};

// One crowd ("CrowdInstances" is the retail allocation tag of the array). Size 0x190; only what decompiled
// code uses is declared.
struct tCrowdInstance {
    tCrowdInstance();
    ~tCrowdInstance();
    // The crowd loop's pitch-bend swell, called while it plays.
    void UpdateSwell(cBankMonitorInstance* monitor, float delta); // descriptive name
    void Update(); // descriptive name
    // Starts a sound with the current play options; returns its slot, or -1.
    int AddSound(cSndPlayOpts& opts, int sound); // descriptive name
    void SetSlotVolume(int slot, int value); // sets an active slot's mVolume
    void StopSlot(int crowdObjectHandle, float fadeTime); // stops one slot
    void StopAll(float fadeTime);           // stops every active slot
    void PlayTrick(int intensity); // descriptive name
    void PlayFall(int intensity); // descriptive name
    void StartAnticipate(); // descriptive name
    void StopAnticipate(); // descriptive name
    void StopSwell(); // stops the sound in mHandle

    // mViewPort, mCrowdObjectsInfo, mNumCrowdObjects and mCrowdAmbientInfo are the July 17 asserts' names, at the same
    // offsets there ("mViewPort == pOpts->OPTS_GetViewport()", "mNumCrowdObjects > 0").
    /* 0x000 */ int mViewPort; // the play options' viewport (-1 until a sound plays)
    /* 0x010 */ t4Vector mPosition;
    /* 0x020 */ tCrowdSlot mCrowdObjectsInfo[15];
    /* 0x0D4 */ int mNumCrowdObjects;
    /* 0x0D8 */ int mBank;
    /* 0x0DC */ char Unknown0DC[0x4];
    /* 0x0E0 */ tCrowdEntry mCrowdAmbientInfo[3];
    /* 0x170 */ int mNumCrowdAmbience;
    /* 0x174 */ int mHandle;
    /* 0x178 */ int mVolume;
    /* 0x17C */ float* mVolControl;
    /* 0x180 */ int mState;
    /* 0x184 */ int mAmbientCheerIntensity; // July 17 name (at 0x184 there too); keCrowdIntensity_Num when none
    /* 0x188 */ float mSwellTime; // descriptive name: the swell's time left; capped at 0.25 when the sound is stopped
    /* 0x18C */ int mLevel; // descriptive name: the crowd level (GetCrowdTrickLevel's; PlayTrick and PlayFall set it from their intensity)
};

// The crowd sound system: a cMidiSys (constructor cCrowdSys::cCrowdSys, which builds cMidiSys at 0 and, when
// in charge, the virtual cSoundSys and cBankManager after its own members). Only what decompiled code uses is
// declared.
class cCrowdSys : public cMidiSys {
public:
    cCrowdSys(int maxBanks, int unknown, eSOUNDDEF_MODE mode);
    ~cCrowdSys();
    // Slot 2 of the primary vtable (0x4837F8), pure here: cSSXAudio::GetCrowdTrickLevel is the only override, and
    // cController, between them, shares this vtable. With -fno-rtti this slot is what gives cCrowdSys its own vtable.
    virtual int GetCrowdTrickLevel(int view, int* pitch, int* volume) = 0;
    void CROWD_Free(); // frees the instances and the loaded files (unnamed)
    void CROWD_StopAll(); // stops every instance, then the crowd swell callbacks (unnamed)
    // The crowd loops' monitor callback (pointer to member D_004A3700): forwards to the instance in the
    // monitor's mPtr. Unnamed.
    void UpdateSwellCallback(cBankMonitorInstance* monitor, float delta);
    tCrowdLevelData* CROWD_GetData(eCrowdIntensity intensity);
    void CROWD_Update(); // updates every instance
    // Creates the instances and reads the "GLOBAL" and level sections of the config file.
    void CROWD_Init(const char* configName, const char* level, int numInstances, int bank); // descriptive name
    void CROWD_ReadSection(FileParser& file); // reads the current section
    void CROWD_Open();                         // opens a level of play options
    int CROWD_Play(int unknown);               // plays on the options' viewport's instance and closes them
    // Frees the loaded files and clears the intensity levels' numbers.
    void clearData()
    {
        for (int i = 0; i < 3; i++) {
            CrowdData[i].mAttack = 0.0f;
            CrowdData[i].mDecay = 0.0f;
            CrowdData[i].mMaxBend = 0.0f;
            CrowdData[i].mAnticipate.Purge(); // descriptive name
            CrowdData[i].mFall.Purge(); // descriptive name
            CrowdData[i].mTrick.Purge(); // descriptive name
        }
    }
    void CROWD_SplitHandle(int handle, int* instance, int* slot); // splits a crowd handle
    void CROWD_Stop(int handle, float fadeTime); // stops a crowd sound
    void CROWD_SetVolume(int handle, int value); // descriptive name
    void CROWD_PlayTrick(int intensity, int instance); // descriptive name
    void CROWD_PlayFall(int intensity, int instance); // descriptive name
    void CROWD_StartAnticipate(int instance); // descriptive name
    void CROWD_StopAnticipate(int instance); // descriptive name
    // An instance's crowd intensity (its mLevel), or 0 past the last one; the 2D crowd manager uses it as its
    // level (unnamed).
    int GetInstanceIntensity(int instance);
    void MIDI_Open(int bank, char* data); // in sound/midisys
    int MIDI_Play();                      // plays it with the current options (sound/midisys)
    // The MIDI echo monitor callback (sound/midisys): plays the monitor sequence again at its volume through
    // gpCrowdSys; this is unused.
    int EchoCallback(struct tEchoMonitor* monitor);

    // cMidiSys up to 0x14: cBankSys::mBank and mPatch (per play-options level: the bank and sound id of the
    // sound being started) at 0x4 and 0x8.
    /* 0x14 */ int mNumInstances;
    /* 0x18 */ tCrowdInstance* mpCrowdInstances;
    /* 0x1C */ tCrowdLevelData CrowdData[3];
};

// The crowd system (small data).
extern cCrowdSys* gpCrowdSys;

// Inline bodies (their out-of-line copies are in inline/crowdsys_2BAD18).
inline tCrowdLevelData* cCrowdSys::CROWD_GetData(eCrowdIntensity intensity)
{
    return &CrowdData[intensity];
}

#endif /* SOUND_CROWDSYS_H */
