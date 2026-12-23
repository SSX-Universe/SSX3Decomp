#ifndef AI_RIDERMETRIX_H
#define AI_RIDERMETRIX_H

#include "common.h"

class cRider;
class cBxReplayFrame;
#include "ai/trickname.h"
// A held-trick bonus level: the time or distance that earns it, and its points.
struct tHoldBonusDB {
    /* 0x0 */ float minTarget;
    /* 0x4 */ float points;
};

// The bonus levels for holding each kind of trick (defined in ai/ai).
extern const tHoldBonusDB kBigAirBonusDB[];
extern const tHoldBonusDB kLongGrabBonusDB[];
extern const tHoldBonusDB kLongPressBonusDB[];
extern const tHoldBonusDB kLongPlantBonusDB[];
extern const tHoldBonusDB kLongRailBonusDB[];

#include "realmem.h"
#include "be/be.h"
#include "be/beintnewrace.h"

enum eHUDFXID {
    kHFX_TrickName = 0,
    kHFX_PotentialPoints = 1,
    kHFX_PotentialBonusPoints = 2,
    kHFX_PotentialComboPoints = 3,
    kHFX_TrickMultiplier = 4,
    kHFX_PotentialPower = 5,
    kHFX_CurrentPower = 6,
    kHFX_TotalPoints = 7,
    kHFX_BuildUber = 8,
    kHFX_UberState = 9,
    kHFX_AirUber = 10,
    kHFX_WipeoutRecover = 11,
    kHFX_StyleMeter = 12,
    kHFX_StylePointer = 13,
    kHFX_StyleLabel = 14,
    kHFX_StyleMultiplier = 15,
    kHFX_StyleZoneR = 16,
    kHFX_StyleZoneUR = 17,
    kHFX_StyleZoneU = 18,
    kHFX_StyleZoneUL = 19,
    kHFX_StyleZoneL = 20,
    kHFX_StyleZoneDL = 21,
    kHFX_StyleZoneD = 22,
    kHFX_StyleZoneDR = 23,
    kHFX_CashOrPointsAdded = 24,
    kHFX_TotalCash = 25,
    kHFX_MissionStart = 26,
    kHFX_MissionSuccess = 27,
    kHFX_EarnAirTimePoints = 28,
    kHFX_EarnLongRailPoints = 29,
    kHFX_EarnLongPressPoints = 30,
    kHFX_EarnLongHandplantPoints = 31,
    kHFX_EarnLongGrabPoints = 32,
    kHFX_EarnWipeoutRecover = 33,
    kHFX_UniqueFXNum = 34,
    kHFX_EarnPoints = 35,
    kHFX_EarnRepeatPoints = 36,
    kHFX_LosePoints = 37,
    kHFX_EarnComboPoints = 38,
    kHFX_LoseComboBonusPoints = 39,
    kHFX_LoseBonusPoints = 40,
    kHFX_CheckpointTime = 41,
    kHFX_SplitTime = 42,
    kHFX_SplitPoints = 43,
    kHFX_Frag = 44,
    kHFX_Death = 45,
    kHFX_EarnBonusCash = 46,
    kHFX_EarnTrickPointCash = 47,
    kHFX_EarnComboCash = 48,
    kHFX_EarnCollectible = 49,
    kHFX_EarnMonsterTrick = 50,
    kHFX_WrongWay = 51,
    kHFX_Null = 52,
};

// Grab tricks. Values from kGrab_FirstTweak up are tweaked grabs, from kGrab_FirstUber up uber grabs.
enum eTrickNameGrab {
    kGrab_None = 0,
    kGrab_FirstTweak = 0x13,
    kGrab_FirstUber = 0x23,
};

// The uber grinds (PSP names; the PSP adds four ski ones after these). kUberGrindAnim gives one per grind.
enum eTrickNameUberGrind {
    kTN_UBERGRIND_NULL = 0,
    kTN_UBERGRIND_1 = 1,
    kTN_UBERGRIND_2 = 2,
    kTN_UBERGRIND_3 = 3,
    kTN_UBERGRIND_4 = 4,
};

// PSP names: cHandplantControl starts BAL when it balances and TRANS when it transitions.
enum eTrickNameHandplant {
    kTN_HANDPLANT_NULL = 0,
    kTN_HANDPLANT_BAL = 1,
    kTN_HANDPLANT_TRANS = 2,
    kTN_HANDPLANT_Num = 3,
};

// Why cash was earned.
enum eRiderMetrixCashSource {
    kCashSource_TrickPoints = 0,
    kCashSource_Points = 1,
    kCashSource_Combo = 2,
    kCashSource_Collectible = 3,
    kCashSource_Mission = 4,
};

// One heads-up display effect (trick name, points popup, ...). Size 0x9C.
class cHUDFX {
public:
    cHUDFX();
    bool isFree() const { return ID == kHFX_Null; }
    void set(eHUDFXID id, const char* displayStr, float decayTime, int data);
    void set(eHUDFXID id, int displayInt, float decayTime, int data);
    void setAsync(eHUDFXID id, const char* text, float decay, int data);
    void setAsync(eHUDFXID id, int displayInt, float animPercent, int data);
    void update();
    void expire() { ID = kHFX_Null; }
    void setSlotID(int slotID) { SlotID = slotID; }
    void copyDispStr(const char* s);
    float getAnimPercent() const { return CurDecay / MaxDecay; } // PSP inline
    // PSP inlines.
    eHUDFXID getID() const { return ID; }
    int getData() const { return Data; }
    int getAdditionalData() const { return AdditionalData; }
    int getDisplayInt() const { return DisplayInt; }
    const char* getDisplayStr() const { return DisplayStr; }

    /* 0x00 */ eHUDFXID ID;
    /* 0x04 */ float MaxDecay;
    /* 0x08 */ float CurDecay;
    /* 0x0C */ int Data;
    /* 0x10 */ int AdditionalData;
    /* 0x14 */ int DisplayInt;
    /* 0x18 */ char DisplayStr[128];
    /* 0x98 */ int SlotID;
};

// A rider's running statistics. The PS2 build's BestTrick is 4 bytes smaller than the PSP's, so the members
// after it are 4 bytes lower. Size 0xAC.
struct tRiderStats {
    /* 0x00 */ int SpinDegs;
    /* 0x04 */ int FlipDegs;
    /* 0x08 */ int NumGrabs;
    /* 0x0C */ int NumHandplants;
    /* 0x10 */ int NumRails;
    /* 0x14 */ int NumTricksLanded;
    /* 0x18 */ int NumUberTricks;
    /* 0x1C */ int NumSuperUberTricks;
    /* 0x20 */ int NumUberGrindTricks;
    /* 0x24 */ int NumResets;
    /* 0x28 */ int NumWipeouts;
    /* 0x2C */ int NumFrags;
    /* 0x30 */ int NumDeaths;
    /* 0x34 */ int NumMultipliers;
    /* 0x38 */ int NumComboChainLinks;
    /* 0x3C */ int NumPerfectLandingBonus;
    /* 0x40 */ int NumLastSecondLandingBonus;
    /* 0x44 */ float AirTime;
    /* 0x48 */ float GrabTime;
    /* 0x4C */ float RailDist;
    /* 0x50 */ float BiggestAirTime;
    /* 0x54 */ float BiggestGrabTime;
    /* 0x58 */ float BiggestRailDist;
    /* 0x5C */ float BiggestHandplantTime;
    /* 0x60 */ float MaxSpeedCPS;
    /* 0x64 */ float MaxAvgSpeedCPS;
    /* 0x68 */ float SumSpeedCPS;
    /* 0x6C */ float SumTick;
    /* 0x70 */ int TricksAtLevel[6];
    /* 0x88 */ int LongestCombo;
    /* 0x8C */ int BestComboPoints;
    /* 0x90 */ int BestTrickPoints;
    /* 0x94 */ tTrickNameDef BestTrick;
    /* 0x9C */ int TotalPoints;     // PSP 0xA0
    /* 0xA0 */ int TotalStylePoints;
    /* 0xA4 */ int TotalPointsLostToWipeouts;
    /* 0xA8 */ int TotalPointsLostToResets;
};

// The scoring state of a rider's current trick and combo. The PS2 layout differs from the PSP build (4-byte
// bools move the combo fields 8 bytes further on; Totals is 0x20 earlier). Size 0x1AC.
class cRiderMetrixState {
public:
    /* 0x000 */ bool InitTrickIsFakie;
    /* 0x004 */ bool InitTrickIsPipe;
    /* 0x008 */ bool InitTrickIsLateSpin;
    /* 0x00C */ int InitTrickRailslideMode;
    /* 0x010 */ int InitTrickPressMode;
    /* 0x014 */ float CurTrickPower;
    /* 0x018 */ float CurTrickPointMult;
    /* 0x01C */ float CurTrickStylePower;
    /* 0x020 */ int CurTrickRailslideMode;
    /* 0x024 */ float CurTrickRailslideDist;
    /* 0x028 */ int CurTrickPressMode;
    /* 0x02C */ float CurTrickPressSec;
    /* 0x030 */ float CurTrickAirSec;
    /* 0x034 */ float CurTrickSpinAng;
    /* 0x038 */ float CurTrickFlipAng;
    /* 0x03C */ float CurGrabPowerPerTick;
    /* 0x040 */ float CurGrabHoldSec;
    /* 0x044 */ float CurTrickTotalGrabHoldSec;
    /* 0x048 */ float CurTrickMaxGrabHoldSec;
    /* 0x04C */ int CurTrickNumGrabs;
    /* 0x050 */ int CurTrickNumTweaks;
    /* 0x054 */ int CurTrickNumUbers;
    /* 0x058 */ int CurTrickNumSuperUbers;
    /* 0x05C */ bool CurTrickIsUber;
    /* 0x060 */ eTrickNameGrab CurTrickGrabList[3];
    /* 0x06C */ float CurTrickUberGrindHoldSec;
    /* 0x070 */ eTrickNameUberGrind CurTrickUberGrind;
    /* 0x074 */ int CurTrickNumUberGrinds;
    /* 0x078 */ float CurTrickHandplantHoldSec;
    /* 0x07C */ eTrickNameHandplant CurTrickHandplant;
    /* 0x080 */ int CurTrickNumHandplants;
    /* 0x084 */ int CurTrickBonusPoints;
    /* 0x088 */ int CurTrickBigAirBonusLevel;
    /* 0x08C */ int CurTrickLongGrabBonusLevel;
    /* 0x090 */ int CurTrickLongPressBonusLevel;
    /* 0x094 */ int CurTrickLongPlantBonusLevel;
    /* 0x098 */ int CurTrickLongRailBonusLevel;
    /* 0x09C */ int NumCombos;
    /* 0x0A0 */ int ComboPoints;
    /* 0x0A4 */ float ComboResetDelay;
    /* 0x0A8 */ tTrickNameDef TrickHistory[10];
    /* 0x0F8 */ int TrickHistoryPtr;
    /* 0x0FC */ tRiderStats Totals;
    const tRiderStats& getTotals() const { return Totals; }
    /* 0x1A8 */ float CurAvgSpeedCPS;
};

// Scores a rider's tricks and drives the trick HUD. Members 0x24 lower than the PSP build.
class cRiderMetrix : public cRiderMetrixState {
public:
    cRiderMetrix();
    ~cRiderMetrix();
    void linkToRider(cRider* rider);
    void reset();
    void resetTotals();
    void update();
    void resetHUDfx();
    int getNumHUDfx() const { return NumHUDfx; } // PSP inline
    cHUDFX* getHUDfx(int id) // PSP inline
    {
        cHUDFX* fx = 0;
        if (HUDfx) {
            fx = &HUDfx[id];
        }
        return fx;
    }
    bool hasActiveHUDfx(eHUDFXID hudFXID);
    void removeHUDfx(eHUDFXID hfx);
    int allocHUDfx(eHUDFXID hfx);
    int addHUDfx(eHUDFXID hfx, const char* displayStr, float decayTime, int data);
    int addHUDfx(eHUDFXID hfx, int displayInt, float decayTime, int data);
    void resetCurTrick();
    void addTrick(const tTrickNameDef* td, bool isRepeat);
    void addGrab(eTrickNameGrab grabID);
    int addToHistory(const tTrickNameDef* tn);
    int updateBonusLevelAndCalcPoints(int& curBonusLevel, float curMeasure, const tHoldBonusDB* pBonusDB, eHUDFXID hfxAdvance);
    int calcTrickLevel(int trickPoints) const;
    float evTakeoff(bool isFakieTakeoff, bool isPipeTakeoff);
    float evLand(bool isFakieLand, bool isPipeLand, int rsmLand, int pressLand);
    float evReset(bool isUserReset);
    float evWipeout(bool isFrag);
    float evWipeoutRecover(bool isUserRecover);
    float evFinishRace();
    float evGrabHold(eTrickNameGrab grabID);
    float evReleaseGrab(eTrickNameGrab grabID);
    float evSpin(float rad);
    float evFlip(float rad);
    float evRailSpin(float rad, int rsm);
    float evLateSpin(bool isFakieInit);
    float evUberGrindStart(eTrickNameUberGrind grindID, int rsm);
    float evUberGrindEnd(int rsm);
    float evHandplantStart(eTrickNameHandplant plant);
    float evHandplantEnd();
    float evPressStart(int pressMode);
    float evPressEnd();
    float evPressPivot(int pressMode);
    float evFrag();
    float evCollectMultiplier(float factor);
    float evCheckpoint(int sec);
    float evSplitTime(int sec);
    float evSplitPoints(int points);
    float evAddPoints(int trickPoints);
    float evAddCash(eRiderMetrixCashSource source, int money);
    float evAutoResetSurface();
    float evDangerLevelChange(int newDangerLevel);
    float evDangerFail(); // PS2 only, between evDangerLevelChange and evMissionStart; returns 0
    float evMissionStart();
    float evMissionSuccess(int money, int ML);
    void earnName(bool isFakieLand, bool isPipeLand, int rsmLand, int pressLand);
    float earnNameAndPoints(bool isFakieLand, bool isPipeLand, int rsmLand, int pressLand, bool isTakeoff);
    int losePoints();
    bool buildTrickName(tTrickNameDef& tn, bool isFakieLand, bool isPipeLand, int rsmLand, int pressLand);
    int checkForMonsterTrick(tTrickNameDef& tn);
    void resetComboChain();
    void addToComboChain(int points);
    void cancelComboChainReset();
    void delayComboChainReset(float delaySec);
    void earnComboChain();
    float getCurTrickPower() const;
    int getCurTrickPoints() const;
    int getCurTrickPointsWithMult() const;
    int getCurTrickStyleSubPoints() const;
    void updateStaticHUD();
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);
    void setInitialPointsTotal(int pointsTotal);

    /* 0x1AC */ cRider* Rider;
    /* 0x1B0 */ cHUDFX* HUDfx;
    /* 0x1B4 */ int NumHUDfx;
    /* 0x1B8 */ unsigned int ActiveFXListCache[2];
    /* 0x1C0 */ bool IsActiveFXListCacheInvalid;
    /* 0x1C4 */ float mPointsMultiplier;
    /* 0x1C8 */ int mPointsTotalInitial;
};

#ifdef SKIP_ASM
// gDoCashAward and gPointsToCash in the PSP build; inlined on PS2. In game mode 4 on path 0, points pay cash.
static inline bool gDoCashAward()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    bool cash = false;
    if (cBENewRaceInterface::newRace.cGameMode == kGAMEMODE_FREERIDE)
    {
        cash = cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_WORLDCIRCUIT;
    }
    return cash;
}

static inline int gPointsToCash(int points)
{
    int Cash = points / 500;
    return Cash > 20 ? 20 : Cash;
}
#endif

// "Air" (ai/ridermetrix; declared without a size so it isn't small data, see ai/ai's MotionStateNames).
extern char D_004A0FD8[];

#endif /* AI_RIDERMETRIX_H */
