#ifndef SOUND_CROWDSYS_H
#define SOUND_CROWDSYS_H

#include "common.h"
#include "vector.h"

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

// The reader of CROWD.INF (no source name). Its methods are one-function _Unknown units. The size is only
// an upper bound from cCrowdSys::func_002A6D78's frame.
class tUnknownConfigFile {
public:
    tUnknownConfigFile(const char* name, int unknown);
    ~tUnknownConfigFile();
    bool func_002A7BF8(const char* section);        // finds a section
    char* func_002A7DA0();                          // the next key
    char* func_002A7B08();                          // the next section's name, or 0
    bool func_002A7C68(const char* name);           // finds a section by name
    void func_002A7A20();                           // resets the cursor (unnamed)
    bool func_002A7F90();                           // at the end of the section
    bool func_002A7FF8(const char* key, char* out); // copies a key's string value; false if the key isn't there
    void func_002A8070(const char* key, float* out); // a key's number value
    void func_002A80D8(const char* key, int* out);  // a key's integer value
    void rewind() { mCursor = mStart; }

    /* 0x000 */ int Unknown000;
    /* 0x004 */ char* mStart;
    /* 0x008 */ char* mCursor;
    /* 0x00C */ char Unknown00C[0x804];
};

// One of an instance's three entries at 0xE0 (no source name). Size 0x30.
struct tUnknownCrowdEntry {
    tUnknownCrowdEntry() {}
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ char Unknown0C[0x14];
    /* 0x20 */ int mIndex;
    /* 0x24 */ char Unknown24[0xC];
};

// A loaded sound shared by an instance's slots (no source name). Only what decompiled code uses is declared.
struct tUnknownCrowdSound {
    /* 0x0 */ int Unknown0; // set to -1 once the sound is stopped
    /* 0x4 */ int mHandle;
    /* 0x8 */ int mRefCount;
};

// One of an instance's fifteen sound slots (no source name). Size 0xC.
struct tUnknownCrowdSlot {
    /* 0x0 */ int mActive;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ tUnknownCrowdSound* mSound;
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
    int func_002A5D08(cSndPlayOpts& opts, int unknown);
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
    /* 0x170 */ int Unknown170;
    /* 0x174 */ int mHandle;
    /* 0x178 */ int mVolume;
    /* 0x17C */ float* mVolControl;
    /* 0x180 */ int mState;
    /* 0x184 */ int mIntensity;
    /* 0x188 */ float Unknown188; // the swell's time left; capped at 0.25 when the sound is stopped
    /* 0x18C */ int Unknown18C;
};

class cBankManager;

// The crowd sound system. Only what decompiled code uses is declared.
class cCrowdSys {
public:
    tUnknownCrowdData* CROWD_GetData(eCrowdIntensity intensity);
    void func_002A6D18(); // updates every instance
    // Creates the instances and reads the "GLOBAL" and level sections of the config file.
    void func_002A6D78(const char* configName, const char* level, int numInstances, int bank);
    void func_002A7040(tUnknownConfigFile& file); // reads the current section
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
    void func_002A8450(int bank, char* data); // in _Unknown/func_002A8450
    int func_002A86B8();                      // plays it with the current options (_Unknown/func_002A86B8)

    /* 0x00 */ cBankManager* mBankManager;
    /* 0x04 */ char Unknown04[0x10];
    /* 0x14 */ int mNumInstances;
    /* 0x18 */ tUnknownCrowdInstance* mInstances;
    /* 0x1C */ tUnknownCrowdData CrowdData[3];
};

// The crowd system (small data).
extern cCrowdSys* D_004A36F8;

#endif /* SOUND_CROWDSYS_H */
