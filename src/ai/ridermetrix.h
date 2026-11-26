#ifndef AI_RIDERMETRIX_H
#define AI_RIDERMETRIX_H

#include "common.h"

class cRider;

#include "realmem.h"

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

// One heads-up display effect (trick name, points popup, ...). Size 0x9C.
class cHUDFX {
public:
    cHUDFX();
    bool isFree() const { return ID == kHFX_Null; }
    void set(eHUDFXID id, const char* text, float decay, int data);
    void set(eHUDFXID id, int value, float decay, int data);
    void copyDispStr(const char* text);

    /* 0x00 */ eHUDFXID ID;
    /* 0x04 */ float MaxDecay;
    /* 0x08 */ float CurDecay;
    /* 0x0C */ int Data;
    /* 0x10 */ int AdditionalData;
    /* 0x14 */ int DisplayInt;
    /* 0x18 */ char DisplayStr[128];
    /* 0x98 */ int SlotID;
};

// A rider's running statistics. The PS2 build's BestTrick is 4 bytes smaller, so TotalPoints is at 0x9C (PSP
// 0xA0). Size 0xAC. Only the members used by decompiled code are declared.
struct tRiderStats {
    /* 0x00 */ char Unknown00[0x90];
    /* 0x90 */ int BestTrickPoints;
    /* 0x94 */ char Unknown94[0x8]; // BestTrick
    /* 0x9C */ int TotalPoints;
    /* 0xA0 */ char UnknownA0[0xC];
};

// Which uber grind is being held (PSP name; values not decompiled yet).
enum eTrickNameUberGrind {
    kTrickNameUberGrind_Unknown = 0,
};

// The scoring state of a rider's current trick and combo. The PS2 layout differs from the PSP build (combo
// fields 8 bytes further on, Totals 0x20 earlier). Size 0x1AC. Only the members used by decompiled code are
// declared.
class cRiderMetrixState {
public:
    /* 0x000 */ bool InitTrickIsFakie;
    /* 0x004 */ bool InitTrickIsPipe;
    /* 0x008 */ bool InitTrickIsLateSpin;
    /* 0x00C */ int InitTrickRailslideMode;
    /* 0x010 */ int InitTrickPressMode;
    /* 0x014 */ float CurTrickPower;
    /* 0x018 */ char Unknown018[0x8];
    /* 0x020 */ int CurTrickRailslideMode; // PSP 0x18
    /* 0x024 */ char Unknown024[0x38];
    /* 0x05C */ bool CurTrickIsUber;
    /* 0x060 */ char Unknown060[0xC];
    /* 0x06C */ float CurTrickUberGrindHoldSec;
    /* 0x070 */ eTrickNameUberGrind CurTrickUberGrind;
    /* 0x074 */ char Unknown074[0x28];
    /* 0x09C */ int NumCombos;
    /* 0x0A0 */ int ComboPoints;
    /* 0x0A4 */ float ComboResetDelay;
    /* 0x0A8 */ char TrickHistory[0x50]; // tTrickNameDef[10]: 8 bytes each on PS2 (0xC in the PSP build)
    /* 0x0F8 */ int TrickHistoryPtr;
    /* 0x0FC */ tRiderStats Totals;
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
    void resetHUDfx();
    void removeHUDfx(eHUDFXID id);
    int allocHUDfx(eHUDFXID id);
    int addHUDfx(eHUDFXID id, const char* text, float decay, int data);
    int addHUDfx(eHUDFXID id, int value, float decay, int data);
    void resetCurTrick();
    float evAutoResetSurface();
    float evFinishRace();
    float evSplitTime(int time);
    void earnComboChain();
    float evSpin(float angle);
    float evUberGrindStart(eTrickNameUberGrind uberGrind, int railslideMode);
    float evRailSpin(float angle, int railslideMode);
    float evDangerLevelChange(int level);
    void resetComboChain();
    void cancelComboChainReset();
    void delayComboChainReset(float delay);
    void setInitialPointsTotal(int total);
    float getCurTrickPower() const;

    /* 0x1AC */ cRider* Rider;
    /* 0x1B0 */ cHUDFX* HUDfx;
    /* 0x1B4 */ int NumHUDfx;
    /* 0x1B8 */ unsigned int ActiveFXListCache[2];
    /* 0x1C0 */ bool IsActiveFXListCacheInvalid;
    /* 0x1C4 */ float mPointsMultiplier;
    /* 0x1C8 */ int mPointsTotalInitial;
};

#endif /* AI_RIDERMETRIX_H */
