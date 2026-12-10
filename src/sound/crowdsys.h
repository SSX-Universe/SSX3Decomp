#ifndef SOUND_CROWDSYS_H
#define SOUND_CROWDSYS_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "sound/fileparser.h"
#include "sound/midisys.h"

// Crowd intensity levels. No enumerator names are known.
enum eCrowdIntensity {};

// A list of up to five loaded files, one of which is picked at random (no source name). Size 0x18.
struct tUnknownCrowdFileList {
    tUnknownCrowdFileList();
    ~tUnknownCrowdFileList();
    bool func_002A4C28(const char* name, int memFlags); // loads a file into the next free slot
    char* func_002A4CA0();                              // a random loaded file, or 0
    void func_002A4CF8();                               // frees the files

    /* 0x00 */ int mNumFiles;
    /* 0x04 */ char* mFiles[5];
};

// The data for one intensity level (no source name), filled from CROWD.INF. Size 0x54, the stride in
// cCrowdSys::CROWD_GetData. The member names are the CROWD.INF keys.
struct tUnknownCrowdData {
    /* 0x00 */ tUnknownCrowdFileList mTrick;
    /* 0x18 */ tUnknownCrowdFileList mFall;
    /* 0x30 */ tUnknownCrowdFileList mAnticipate;
    /* 0x48 */ float mAttack;
    /* 0x4C */ float mDecay;
    /* 0x50 */ float mMaxBend;
};

class cBankMonitorInstance;
class cSndPlayOpts;


// One of an instance's three sounds at 0xE0 (no source name), shared by the slots that play it. Size 0x30.
struct tUnknownCrowdEntry {
    tUnknownCrowdEntry() {}
    /* 0x00 */ int Unknown00; // the sound id it plays (func_002A5D08's last argument), -1 when free
    /* 0x04 */ int mHandle;   // the bank monitor handle, -1 when stopped
    /* 0x08 */ int mRefCount; // how many slots use it
    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ t4Vector mPosition; // the playing position, handed to the play options
    /* 0x20 */ int mIndex;
    /* 0x24 */ char Unknown24[0xC];
};

// One of an instance's fifteen sound slots (no source name). Size 0xC.
struct tUnknownCrowdSlot {
    /* 0x0 */ const t4Vector* mPosition; // the play options' position; non-null while the slot is in use
    /* 0x4 */ int Unknown4;              // the play options' volume
    /* 0x8 */ tUnknownCrowdEntry* mSound;
};

// One crowd ("CrowdInstances" is the retail allocation tag of the array). Size 0x190; only what decompiled
// code uses is declared.
struct tUnknownCrowdInstance {
    tUnknownCrowdInstance();
    ~tUnknownCrowdInstance();
    // The crowd loop's pitch-bend swell, called while it plays.
    void func_002A68B0(cBankMonitorInstance* monitor, float delta);
    void func_002A4E88();
    // Starts a sound with the current play options; returns its slot, or -1.
    int func_002A5D08(cSndPlayOpts& opts, int sound);
    void func_002A5CD8(int slot, int value); // sets an active slot's Unknown4
    void func_002A62F0(int slot, float fadeTime); // stops one slot
    void func_002A6430(float fadeTime);           // stops every active slot
    void func_002A64A0(int intensity);
    void func_002A6648(int intensity);
    void func_002A67F0();
    void func_002A6808();
    void func_002A6848(); // stops the sound in mHandle

    /* 0x000 */ int Unknown000;
    /* 0x010 */ t4Vector mPosition;
    /* 0x020 */ tUnknownCrowdSlot mSlots[15];
    /* 0x0D4 */ int mNumActive;
    /* 0x0D8 */ int mBank;
    /* 0x0DC */ char Unknown0DC[0x4];
    /* 0x0E0 */ tUnknownCrowdEntry mEntries[3];
    /* 0x170 */ int mNumCrowdAmbience;
    /* 0x174 */ int mHandle;
    /* 0x178 */ int mVolume;
    /* 0x17C */ float* mVolControl;
    /* 0x180 */ int mState;
    /* 0x184 */ int mIntensity;
    /* 0x188 */ float Unknown188; // the swell's time left; capped at 0.25 when the sound is stopped
    /* 0x18C */ int Unknown18C;
};

// The crowd sound system: a cMidiSys (constructor func_002A69A0, which builds cMidiSys at 0 and, when
// in charge, the virtual cSoundSys and cBankManager after its own members). Only what decompiled code uses is
// declared.
class cCrowdSys : public cMidiSys {
public:
    cCrowdSys(int maxBanks, int unknown, eSOUNDDEF_MODE mode);
    ~cCrowdSys();
    // Slot 2 of the primary vtable (0x4837F8), pure here: cSSXAudio::func_00290FD0 is the only override, and
    // cController, between them, shares this vtable. With -fno-rtti this slot is what gives cCrowdSys its own vtable.
    virtual int func_00290FD0(int view, int* pitch, int* volume) = 0;
    void func_002A6F38(); // frees the instances and the loaded files (unnamed)
    void func_002A7718(); // stops every instance, then the crowd swell callbacks (unnamed)
    // The crowd loops' monitor callback (pointer to member D_004A3700): forwards to the instance in the
    // monitor's mPtr. Unnamed.
    void func_002A77A8(cBankMonitorInstance* monitor, float delta);
    tUnknownCrowdData* CROWD_GetData(eCrowdIntensity intensity);
    void func_002A6D18(); // updates every instance
    // Creates the instances and reads the "GLOBAL" and level sections of the config file.
    void func_002A6D78(const char* configName, const char* level, int numInstances, int bank);
    void func_002A7040(FileParser& file); // reads the current section
    void func_002A7468();                         // opens a level of play options
    int func_002A7678(int unknown);               // plays on the options' viewport's instance and closes them
    // Frees the loaded files and clears the intensity levels' numbers.
    void clearData()
    {
        for (int i = 0; i < 3; i++) {
            CrowdData[i].mAttack = 0.0f;
            CrowdData[i].mDecay = 0.0f;
            CrowdData[i].mMaxBend = 0.0f;
            CrowdData[i].mAnticipate.func_002A4CF8();
            CrowdData[i].mFall.func_002A4CF8();
            CrowdData[i].mTrick.func_002A4CF8();
        }
    }
    void func_002A72C0(int handle, int* instance, int* slot); // splits a crowd handle
    void func_002A72D8(int handle, float fadeTime); // stops a crowd sound
    void func_002A7340(int handle, int value);
    void func_002A73A8(int intensity, int instance);
    void func_002A73D8(int intensity, int instance);
    void func_002A7408(int instance);
    void func_002A7438(int instance);
    // An instance's crowd intensity (its Unknown18C), or 0 past the last one; the 2D crowd manager uses it as its
    // level (unnamed).
    int func_002A77C8(int instance);
    void func_002A8450(int bank, char* data); // in _Unknown/func_002A8450
    int func_002A86B8();                      // plays it with the current options (_Unknown/func_002A86B8)
    // The MIDI echo monitor callback (_Unknown/func_002A8B28): plays the monitor sequence again at its volume through
    // gpCrowdSys; this is unused.
    int func_002A8B28(struct tUnknownEchoMonitor* monitor);

    // cMidiSys up to 0x14: cBankSys::mBank and mPatch (per play-options level: the bank and sound id of the
    // sound being started) at 0x4 and 0x8.
    /* 0x14 */ int mNumInstances;
    /* 0x18 */ tUnknownCrowdInstance* mpCrowdInstances;
    /* 0x1C */ tUnknownCrowdData CrowdData[3];
};

// The crowd system (small data).
extern cCrowdSys* gpCrowdSys;

// Inline bodies (their out-of-line copies are in inline/crowdsys_2BAD18).
inline tUnknownCrowdData* cCrowdSys::CROWD_GetData(eCrowdIntensity intensity)
{
    return &CrowdData[intensity];
}

#endif /* SOUND_CROWDSYS_H */
