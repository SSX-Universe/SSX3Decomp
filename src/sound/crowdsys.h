#ifndef SOUND_CROWDSYS_H
#define SOUND_CROWDSYS_H

#include "common.h"

// Crowd intensity levels. No enumerator names are known.
enum eCrowdIntensity {};

// The data for one intensity level. Neither its name nor its members are known; the size is the stride in
// cCrowdSys::CROWD_GetData.
struct tUnknownCrowdData {
    char Unknown00[0x54];
};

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
    ~tUnknownCrowdInstance();
    void func_002A4E88();
    void func_002A5CD8(int slot, int value); // sets an active slot's Unknown4
    void func_002A62F0(int slot, float fadeTime); // stops one slot
    void func_002A6430(float fadeTime);           // stops every active slot
    void func_002A64A0(int intensity);
    void func_002A6648(int intensity);
    void func_002A67F0();
    void func_002A6808();
    void func_002A6848(); // stops the sound in mHandle

    /* 0x000 */ int Unknown000;
    /* 0x004 */ char Unknown004[0x1C];
    /* 0x020 */ tUnknownCrowdSlot mSlots[15];
    /* 0x0D4 */ int mNumActive;
    /* 0x0D8 */ char Unknown0D8[0x98];
    /* 0x170 */ int Unknown170;
    /* 0x174 */ int mHandle;
    /* 0x178 */ int Unknown178;
    /* 0x17C */ char Unknown17C[0x4];
    /* 0x180 */ int mState;
    /* 0x184 */ int mIntensity;
    /* 0x188 */ float Unknown188; // capped at 0.25 when the sound is stopped
    /* 0x18C */ int Unknown18C;
};

class cBankManager;

// The crowd sound system. Only what decompiled code uses is declared.
class cCrowdSys {
public:
    tUnknownCrowdData* CROWD_GetData(eCrowdIntensity intensity);
    void func_002A6D18(); // updates every instance
    void func_002A72C0(int handle, int* instance, int* slot); // splits a crowd handle
    void func_002A7340(int handle, int value);
    void func_002A73A8(int intensity, int instance);
    void func_002A73D8(int intensity, int instance);
    void func_002A7408(int instance);
    void func_002A7438(int instance);

    /* 0x00 */ cBankManager* mBankManager;
    /* 0x04 */ char Unknown04[0x10];
    /* 0x14 */ int mNumInstances;
    /* 0x18 */ tUnknownCrowdInstance* mInstances;
    /* 0x1C */ tUnknownCrowdData CrowdData[1]; // the number of levels is not known
};

// The crowd system (small data).
extern cCrowdSys* D_004A36F8;

#endif /* SOUND_CROWDSYS_H */
