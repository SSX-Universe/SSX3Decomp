#ifndef BE_BE_H
#define BE_BE_H

#include "common.h"

// The playable characters. The PSP build's list is SSX On Tour's own riders, so the PS2 values are
// not known yet.
enum eBECharacters {
};

// The medal tiers, best first. The PS2 has four (cUITemplate_MAP::getMedalStr maps 0 to "Platinum" ... 3 to
// "Bronze"; the peak medal tables are [peak][4]); the PSP build's enum, where the names come from, has only
// Gold, Silver and Bronze.
enum eBEMedalID {
    kMEDAL_NONE = -1,
    kMEDAL_PLATINUM = 0,
    kMEDAL_GOLD = 1,
    kMEDAL_SILVER = 2,
    kMEDAL_BRONZE = 3,
    kMEDAL_NUM = 4,
};

enum eBE_Interface {
    kInt_Newrace = 0,
    kInt_Newplayer = 1,
    kInt_Character = 2,
    kInt_Stat = 3,
    kInt_Option = 4,
    kInt_Save = 5,
    kInt_BAGT = 6,
    kInt_Network = 7,
    kInt_Score = 8,
    // The PS2 has one more interface than the PSP build here (the PSP has Mission = 9). Retail passes 10
    // before cBEMissionInterface calls, 11 before cBEEconInterface and 13 before cBERewardInterface. 9 is
    // cBEBoltInterface (be/beintbolt, PS2 only; the enumerator's name isn't known).
    kInt_Unknown9 = 9,
    kInt_Mission = 10,
    kInt_Economy = 11,
    kInt_Aggression = 12,
    kInt_Reward = 13,
    kNum_Interfaces = 14,
};

class cBEInterface;
class cBELibrary;
class cReplayFramePtr;

// Copies a 0x1FE-byte block of each of a profile's ten characters out of the profile library (0x14FC40).
void restoreBAGTChoices(int profile); // copies each character's 0x1FE-byte block; see docs/unnamed_symbols.md

enum eBE_State {
    kBESTATE_PRERACE = 0,
    kBESTATE_RACE = 1,
    kBESTATE_POSTRACE = 2,
    kBESTATE_NUM = 3,
    kBESTATE_NULL = 4,
};

class cBE;

// One state of the back end's game flow. Virtual order from the retail vtables (e.g. _vt$16cBEPostRaceState).
class cBEState {
public:
    /* 0x0 */ int nextState;
    /* 0x4 */ // vtable pointer
    virtual cBEInterface* getInterface(eBE_Interface kind);
    virtual void purgeState(); // slot 2 (PSP name and order)
    virtual void onExit();
    virtual void onEnter();

    static void setBE(cBE* be) { pBE = be; }
    void gotoNextState(); // PSP name: leaves the current state for nextState
    static cBE* pBE;
};

// Set before loading the back end data stored at the start of a replay file (see docs/unnamed_symbols.md).
extern bool gResetProfilesOnGainFocus;

// The back end (career, unlocks, stats). Only the methods decompiled so far are declared.
class cBE {
public:
    static cBE* getBE();
    static bool IsBEInitialized(); // PSP name
    cBEInterface* getInterface(eBE_Interface interfaceType);
    unsigned int getDataSize();
    void writeToData(void* data);
    void readFromData(void* data);
    void newProfile(char index);
    static void setState(int state);
    void reloadData(); // PSP name
    void purgeBE();
    void writeToReplayFrame(cReplayFramePtr* data);
    void readFromReplayFrame(cReplayFramePtr* data);

    static cBELibrary* library;
    static cBE* instance;
    // A bool in the PSP build (psp_class). An int here: EE GCC's bool is already 4 bytes, so the size proves nothing;
    // the evidence is IsBEInitialized's normalising sltu, which returning a stored bool wouldn't need.
    static int BEInitialized;

    static cBEState* aBEState[3];
    static int currentState;

    // The PSP cBE has BoardType, HomoType and BoardTexture; the PS2 keeps one word, which the debug menu sets through
    // the PSP inline setHomoType.
    void setHomoType(int type) { HomoType = type; }

    /* 0x0 */ int HomoType;
};

#endif /* BE_BE_H */
