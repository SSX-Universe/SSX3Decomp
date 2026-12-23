#ifndef BE_BELIBRARY_H
#define BE_BELIBRARY_H

#include "common.h"

// One message of a character's list (no source name): which record of fe/messagecenter's table at 0x004C6C08 it
// shows, and its variant.
struct tMessageEntry {
    /* 0x00 */ int Item;
    /* 0x04 */ unsigned char Variant;
};

// A character's messages and which of them have been read (no source name). Kept in the career record
// (cBEProfileLib::Messages); fe/messagecenter shows them.
struct tMessageList {
    /* 0x00 */ tMessageEntry Entries[25];
    /* 0xC8 */ unsigned int ReadFlags;
    /* 0xCC */ unsigned char Count;
};

enum eBELocationID {
    kLOCATION_ARA1 = 0,
    kLOCATION_BRA2 = 1,
    kLOCATION_CRA3 = 2,
    kLOCATION_DRA4 = 3,
    kLOCATION_ERA5 = 4,
    kLOCATION_ASS1 = 5,
    kLOCATION_DSS2 = 6,
    kLOCATION_ESS3 = 7,
    kLOCATION_ABA1 = 8,
    kLOCATION_CBA2 = 9,
    kLOCATION_EBA3 = 10,
    kLOCATION_BHP1 = 11,
    kLOCATION_CHP2 = 12,
    kLOCATION_EHP3 = 13,
    kLOCATION_ABC1 = 14,
    kLOCATION_DBC2 = 15,
    kLOCATION_EBC3 = 16,
    kLOCATION_HUB_A = 17,
    kLOCATION_HUB_B = 18,
    kLOCATION_HUB_C = 19,
    kLOCATION_HUB_D = 20,
    kLOCATION_HUB_E = 21,
    kLOCATION_DEBUG = 22,
    kMAX_LOCATIONS = 23,
};

enum eBEGamePath {
    kGAMEPATH_NONE = -1,
    kGAMEPATH_WORLDCIRCUIT = 0,
    kGAMEPATH_SINGLEEVENT = 1,
    kGAMEPATH_MULTIPLAYER = 2,
    kGAMEPATH_NUM = 3,
};

// The PS2 numbering: the PSP build has a time trial mode (3) and event (4) that the PS2 game doesn't, so its
// later values are one higher. cSectionMan::eventbegin pairs the modes with their events.
enum eBEGameMode {
    kGAMEMODE_RACE = 0,
    kGAMEMODE_SLOPESTYLE = 1,
    kGAMEMODE_BIGAIR = 2,
    kGAMEMODE_HALFPIPE = 3,
    kGAMEMODE_FREERIDE = 4,
    kGAMEMODE_TIMECHALLENGE = 5,
    kGAMEMODE_PNTSCHALLENGE = 6,
    kGAMEMODE_NUM = 7,
};

enum eBEGameEvent {
    kGAMEEVENT_RACE = 0,
    kGAMEEVENT_SLOPESTYLE = 1,
    kGAMEEVENT_SUPERPIPE = 2,
    kGAMEEVENT_BIGAIR = 3,
    kGAMEEVENT_RIVALTIME = 4,
    kGAMEEVENT_RIVALPOINTS = 5,
    kGAMEEVENT_TIME_PEAK1 = 6,
    kGAMEEVENT_TIME_PEAK2 = 7,
    kGAMEEVENT_TIME_PEAK3 = 8,
    kGAMEEVENT_POINTS_PEAK1 = 9,
    kGAMEEVENT_POINTS_PEAK2 = 10,
    kGAMEEVENT_POINTS_PEAK3 = 11,
    kGAMEEVENT_FREERIDE = 12,
    kGAMEEVENT_MISSION = 13,
    kGAMEEVENT_NUM = 14,
};

// The goal getPlatinumGoal looks up. Its enumerators aren't known: callers pass a game event.
enum eBEEventGoal {
};

// PSP values; the PS2 values haven't been checked one by one.
enum eBETrophyID {
    kTROPHY_NONE = -1,
    kTROPHY_RACE = 0,
    kTROPHY_FREESTYLE = 1,
    kTROPHY_EXPLORE = 2,
    kTROPHY_EARNINGS = 3,
    kTROPHY_NUM = 4,
};

enum eBEPeakID {
    kPEAK_1 = 0,
    kPEAK_2 = 1,
    kPEAK_3 = 2,
    kPEAK_NUM = 3,
};

enum eBELocationType {
    kLOCATIONTYPE_COURSE = 0,
    kLOCATIONTYPE_HUB = 1,
    kLOCATIONTYPE_NUM = 2,
};

enum eBESectionType {
    kSECTIONTYPE_COURSE = 0,
    kSECTIONTYPE_HUB = 1,
    kSECTIONTYPE_SPOKE = 2,
    kSECTIONTYPE_TRANSPORT = 3,
    kSECTIONTYPE_SKY = 4,
    kSECTIONTYPE_NUM = 5,
};

// World sections (PSP debug info).
enum eBESectionID {
    kSECTION_ARA1 = 0,
    kSECTION_BRA2 = 1,
    kSECTION_CRA3 = 2,
    kSECTION_DRA4 = 3,
    kSECTION_ERA5 = 4,
    kSECTION_ASS1 = 5,
    kSECTION_DSS2 = 6,
    kSECTION_ESS3 = 7,
    kSECTION_ABA1 = 8,
    kSECTION_CBA2 = 9,
    kSECTION_EBA3 = 10,
    kSECTION_BHP1 = 11,
    kSECTION_CHP2 = 12,
    kSECTION_EHP3 = 13,
    kSECTION_ABC1 = 14,
    kSECTION_DBC2 = 15,
    kSECTION_EBC3 = 16,
    kSECTION_HUB_A = 17,
    kSECTION_HUB_B = 18,
    kSECTION_HUB_C = 19,
    kSECTION_HUB_D = 20,
    kSECTION_HUB_E = 21,
    kSECTION_EBC3_E = 22,
    kSECTION_E_ERA5 = 23,
    kSECTION_E_ESS3 = 24,
    kSECTION_E_EHP3 = 25,
    kSECTION_E_EBA3 = 26,
    kSECTION_ERA5_C = 27,
    kSECTION_C_CRA3 = 28,
    kSECTION_C_CHP2 = 29,
    kSECTION_C_CBA2 = 30,
    kSECTION_CRA3_D = 31,
    kSECTION_DBC2_D = 32,
    kSECTION_D_DRA4 = 33,
    kSECTION_D_DSS2 = 34,
    kSECTION_DRA4_A = 35,
    kSECTION_ABC1_A = 36,
    kSECTION_A_ARA1 = 37,
    kSECTION_A_ASS1 = 38,
    kSECTION_A_ABA1 = 39,
    kSECTION_ARA1_B = 40,
    kSECTION_B_BRA2 = 41,
    kSECTION_B_BHP1 = 42,
    kSECTION_TRANSPORT = 43,
    kSECTION_SKY_A = 44,
    kSECTION_SKY_B = 45,
    kSECTION_SKY_C = 46,
    kSECTION_SKY_D = 47,
    kSECTION_SKY_E = 48,
    kSECTION_SKY_F = 49,
    kSECTION_SKY_G = 50,
    kSECTION_SKY_H = 51,
    kSECTION_SKY_I = 52,
    kSECTION_SKY_J = 53,
    kSECTION_SKY_K = 54,
    kSECTION_SKY_L = 55,
    kSECTION_SKY_M = 56,
    kSECTION_SKY_N = 57,
    kSECTION_SKY_O = 58,
    kSECTION_DEBUG = 59,
    kMAX_SECTIONS = 60,
};

// One location (course or hub). The PSP build has a 32-character bigfileName, so its later fields are 0x10
// further on. Size 0x64.
struct tBELocationDB {
    /* 0x00 */ eBELocationID locationID;
    /* 0x04 */ char locationName[32];
    /* 0x24 */ char shortName[16];
    /* 0x34 */ char fileName[16];
    /* 0x44 */ char bigfileName[16];
    /* 0x54 */ eBEPeakID segmentID;
    /* 0x58 */ eBELocationType type;
    /* 0x5C */ int scriptID;
    /* 0x60 */ int difficulty; // eLocationDifficulty
};

// One game event (PSP name). Size 0x54.
struct tBEEventDB {
    /* 0x00 */ int iValidMode;
    /* 0x04 */ char strEventName[80];
};

// One world section. Size 0x18.
struct tBESectionDB {
    /* 0x00 */ int sectionID; // eBESectionID
    /* 0x04 */ char fileName[16];
    /* 0x14 */ eBESectionType type;
};

// A race setup. The PS2 build has six riders (the PSP build four), so everything after the arrays is
// 0x10 further on. Only the members used by decompiled code are declared.
class cBERaceDB {
public:
    /* 0x00 */ int playerID[6];
    /* 0x18 */ int riderID[6];
    /* 0x30 */ int iNumberRiders;
    /* 0x34 */ int iNumberHumans;
    /* 0x38 */ int iNumberMissionRiders;
    /* 0x3C */ int iNumberAI;
    /* 0x40 */ int iLocationIdx;
    /* 0x44 */ int iRaceTime;
    /* 0x48 */ char cGameMode;
    /* 0x49 */ char cGamePath; // 0x3D in the PSP build
    /* 0x4A */ char cGameEvent;
};

// A player's settings. The PS2 record is much smaller than the PSP build's (0x3C): a 12-character name, and
// one more flag bit in front of iIsMissionMan. Size 0x1C. Only the members used by decompiled code are
// declared.
class cBEPlayerDB {
public:
    /* 0x00 */ char strUserName[12];
    /* 0x0C */ int iControllerID;
    /* 0x10 */ unsigned int iHumanID : 1; // a full int in the PSP build
    /* 0x10 */ unsigned int iUseDualShock : 1;
    /* 0x10 */ unsigned int iIsMissionMan : 1;
    /* 0x10 */ unsigned int iIsHelpDone : 1;
    /* 0x11 */ char cCharacterID;
    /* 0x12 */ char cCheatCharacterID;
    /* 0x13 */ char cControlMap;
    /* 0x14 */ int iCamera;
    /* 0x18 */ int Unknown18;
};

// One mission of the back-end library: 0x24 bytes on the PS2 (the PSP build's tBEMissionInfoDB is 0x4C and
// holds strings where the PS2 has hashes). Only the members used by decompiled code are declared.
struct tBEMissionInfoDB {
    /* 0x00 */ unsigned int uiMissionID;
    /* 0x04 */ unsigned int uiMissionNameHash; // string hashes where the PSP build has 16-char names
    /* 0x08 */ unsigned int uiMissionShortDescHash;
    /* 0x0C */ unsigned int uiMissionLongDescHash;
    /* 0x10 */ int iLocationID;
    /* 0x14 */ int iPoints;
    /* 0x18 */ short iDiffLevel;
    /* 0x1A */ char bStartLocked;
    /* 0x1B */ char bStartShowIcon;
    /* 0x1C */ unsigned int uiNextMissionID;
    /* 0x20 */ short iSessionID;
    /* 0x22 */ short iAudioType;
};

// One game path. Size 0x43 on PS2 (the PSP's has an 8-byte cModes, size 0x44).
struct tBEPathDB {
    /* 0x00 */ char cModes[7];
    /* 0x07 */ char strPathName[60];
};

// The back end's static game data tables. Only the tables used by decompiled code are declared.
// A location's map picture and its session count (same layout as the PSP build).
struct tBEPictureDB {  // size 0x2C
    /* 0x00 */ int iLocationID;
    /* 0x04 */ char strFileName[20];
    /* 0x18 */ int numSessionPoints;
    /* 0x1C */ float world_topleft_x;
    /* 0x20 */ float world_topleft_y;
    /* 0x24 */ float world_bottomright_x;
    /* 0x28 */ float world_bottomright_y;
};

// One character. Size 0x88, same as the PSP build. Only the members used by decompiled code are declared.
struct tBECharacterDB {
    /* 0x00 */ char cName[32];
    /* 0x20 */ char cShortName[16];
    /* 0x30 */ char cNickName[16];
    /* 0x40 */ int iWeight;
    /* 0x44 */ int bIsGoofyFoot;
    /* 0x48 */ int fScale; // in hundredths
    /* 0x4C */ char cBloodType[16];
    /* 0x5C */ int bIsFemale;
    /* 0x60 */ int iAge;
    /* 0x64 */ char cHeight[16];
    /* 0x74 */ char cNationality[16];
    /* 0x84 */ int iVoiceID;
};

// A mission's progress in a profile. On the PS2 a mission's record is just these flags (the PSP's
// tBEMissionDB adds medal bits).
struct tBEMissionFlags {
    unsigned int bIsLocked : 1;
    unsigned int bIsReady : 1;
    unsigned int bIsAvailable : 1;
    unsigned int bIsCompleted : 1;
    unsigned int bIsShowIcon : 1;
};

// A rider attribute (PSP names). getStatFromProfile and buyAttribute switch on it, in this order, to the
// tBEStatDB fields.
enum eBEAttributes {
    kATTRIB_SPEED = 0,
    kATTRIB_ACCEL = 1,
    kATTRIB_TRICK = 2,
    kATTRIB_EDGING = 3,
    kATTRIB_SPIN = 4,
    kATTRIB_TOUGH = 5,
    kATTRIB_STAB = 6,
    kATTRIB_NUM = 7,
};

// One rider set of attribute levels (PSP layout). Size 0x7.
struct tBEStatDB {
    /* 0x0 */ signed char cSpeed;
    /* 0x1 */ signed char cAccel;
    /* 0x2 */ signed char cTrick;
    /* 0x3 */ signed char cEdging;
    /* 0x4 */ signed char cSpin;
    /* 0x5 */ signed char cToughness;
    /* 0x6 */ signed char cStability;
};

// The attribute levels loadData adds 5 to for each character's start (unnamed; retail .data).
extern tBEStatDB kCharacterStartStatTable[10];

// A character's starting attribute levels and the highest level of each. Size 0xF, same as the PSP build.
struct tBEStatDefault {
    /* 0x0 */ signed char eCharacterID;
    /* 0x1 */ tBEStatDB start;
    /* 0x8 */ signed char cMaxSpeed;
    /* 0x9 */ signed char cMaxAccel;
    /* 0xA */ signed char cMaxTrick;
    /* 0xB */ signed char cMaxEdging;
    /* 0xC */ signed char cMaxSpin;
    /* 0xD */ signed char cMaxToughness;
    /* 0xE */ signed char cMaxStability;
};

// One entry of the profile's 525-slot table.
struct tBEProfileSlot {
    tBEProfileSlot() : BoltID(-1), Flags(0) {} // retail's static initialiser builds the career slots so

    /* 0x0 */ short BoltID; // descriptive: the bolt ID, -1 for none
    /* 0x2 */ short Flags; // descriptive

    bool isEquipped() { return (Flags & 0x10) > 0; } // no source name
    bool isOwned() { return (Flags & 2) > 0; } // no source name
};

// How many entries mpBoltsMap has (see docs/unnamed_symbols.md).
extern int gTotalNumBolts;

// What one career has collected of one kind at one location (PSP names). Size 0xC.
struct tBEProfileCollectBits {
    /* 0x0 */ char cTotalCollected;
    /* 0x4 */ unsigned int uiCollectedBits[2];
    void set(int iIndex) { uiCollectedBits[iIndex / 32] |= 1 << iIndex; }
    bool isSet(int iIndex) const { return (uiCollectedBits[iIndex / 32] & (1 << (iIndex % 32))) != 0; }
    int countSet() const
    {
        int count = 0;
        for (int i = 0; i < 64; i++) {
            if ((uiCollectedBits[i / 32] & (1 << (i % 32))) != 0) {
                count++;
            }
        }
        return count;
    }
};

// One career's trick table choices; its fields aren't known. Size 0x1FE.
struct tBEBAGTData {
    struct tSlot {
        /* 0x0 */ unsigned char UberVar[2]; // [1] is the second uber's
        /* 0x2 */ unsigned short canBuyMask;    // a bit per variant still to buy (July 17 assert names)
        /* 0x4 */ unsigned short canSelectMask; // a bit per variant the menu offers
    } Slots[85];
};

// How angry one character is at another (PSP names). The PS2 code uses the same thresholds: CHASE makes an AI
// rider chase (cAI PissedOff), HARD lets it punch, and MOD or above makes it taunt.
enum eBEAggLevel {
    kAGG_NONE = 0,
    kAGG_MILD = 1,
    kAGG_MOD = 2,
    kAGG_HARD = 3,
    kAGG_CHASE = 4,
    kAGG_NUMLEVELS = 5,
};

// How one character regards another (PSP names): this caps the level in applyAggression and regressAggression, the
// same state machine on both builds. The race rival reads as RIVAL.
enum eBEAggState {
    kAGG_FRIEND = 0,
    kAGG_NEUTRAL = 1,
    kAGG_RIVAL = 2,
    kAGG_ENEMY = 3,
    // The PSP's kAGG_NUMSTATES = 4 has no PS2 use.
};

// How one character feels about another (PSP name).
struct tBERelationDB { // size 0x3
    /* 0x0 */ char aggState;
    /* 0x1 */ char aggLevel;
    /* 0x2 */ char tick;
};

// Main event medals won on one peak (PSP debug layout). Size 0x8.
struct tBEPeakMedals {
    /* 0x0 */ unsigned int uiNumRaceMedals;
    /* 0x4 */ unsigned int uiNumFreeStyleMedals;
};

// A career best and where it was set (no source name). Size 0x8.
struct tBECareerBest {
    /* 0x0 */ int Value;
    /* 0x4 */ int Location; // eBELocationID
};

// A character's career bests (no source name). Size 0x54.
struct tRiderBest {
    /* 0x00 */ tBECareerBest Best[10];
    /* 0x50 */ int LongestCombo;
};

// The best result on one score table slot (PSP debug layout). Size 0x8.
struct tBETrackScore {
    /* 0x0 */ char hasPlayed;
    /* 0x1 */ char BestMedal;
    /* 0x2 */ unsigned short iNumGoldOrPlat;
    /* 0x4 */ unsigned int uiHighScore;
};

// A character's saved career in one profile. Size 0xF88 on the PS2 (the PSP's cBECharProfileDB is 0xF98, where
// mMissions is at 0x130, mTotalMoneyEarned at 0x2E0 and mCareerHighlights at 0x458). Only the members used by
// decompiled code are declared.
class cBEProfileLib {
public:
    // The character record backupCharProfile saves (PSP name; a cBECharProfileDB there).
    static cBEProfileLib BackupCharProfile;
    cBEProfileLib() { mpBoltsMap = 0; } // as the back end's static initialiser builds the records
    // Frees mpBoltsMap (0x151368; the PSP's cBECharProfileDB has no destructor).
    ~cBEProfileLib();
    // On the PS2 this copies all ten characters of a profile row, starting at this record.
    void copy(const cBEProfileLib* pSrcProfileLib);
    // Save one character's record of this profile row, and put it back (PSP names; the PS2 passes the
    // character to the backup).
    void backupCharProfile(int character);
    void restoreCharProfile();
    // Unnamed (see docs/unnamed_symbols.md): calls init on all ten characters of a profile row.
    void initAll(int unknown); // descriptive name
    // Unnamed (be/bedbprofile; see docs/unnamed_symbols.md): called per character by initAll.
    void init(int character, int unknown);
    bool hasVisitedLocation(eBELocationID location) { return (mVisitLocFlags & (1 << location)) != 0; }
    void setLocationVisited(eBELocationID location, bool visited);
    // Whether a location on the peak has been visited (0x1523E8; see docs/unnamed_symbols.md).
    bool hasVisitedPeak(eBEPeakID peak);

    /* 0x000 */ bool bFirstTimeWorldCircuit; // PSP 0x19 (cBECharProfileDB)
    /* 0x004 */ tBEProfileCollectBits mCollectibles[23][1]; // by location; there is one kind
    /* 0x118 */ tBEMissionFlags mMissions[88];
    /* 0x278 */ unsigned int bPeak1RivalPtsChallengePlayed : 1;
    /* 0x278 */ unsigned int bPeak2RivalPtsChallengePlayed : 1;
    /* 0x278 */ unsigned int bPeak3RivalPtsChallengePlayed : 1;
    /* 0x278 */ unsigned int bPeak1RivalTimeChallengePlayed : 1;
    /* 0x278 */ unsigned int bPeak2RivalTimeChallengePlayed : 1;
    /* 0x278 */ unsigned int bPeak3RivalTimeChallengePlayed : 1;
    /* 0x278 */ unsigned int bPeak1TimeRCLocked : 1;
    /* 0x278 */ unsigned int bPeak2TimeRCLocked : 1;
    /* 0x278 */ unsigned int bPeak3TimeRCLocked : 1;
    /* 0x278 */ unsigned int bPeak1FreeRCLocked : 1;
    /* 0x278 */ unsigned int bPeak2FreeRCLocked : 1;
    /* 0x278 */ unsigned int bPeak3FreeRCLocked : 1;
    /* 0x278 */ unsigned int bPeak2Locked : 1;
    /* 0x278 */ unsigned int bPeak3Locked : 1;
    /* 0x278 */ unsigned int bPeak1TCLocked : 1;
    /* 0x278 */ unsigned int bPeak2TCLocked : 1;
    /* 0x278 */ unsigned int bPeak3TCLocked : 1;
    /* 0x278 */ unsigned int bPeak1FCLocked : 1;
    /* 0x278 */ unsigned int bPeak2FCLocked : 1;
    /* 0x278 */ unsigned int bPeak3FCLocked : 1;
    /* 0x27C */ eBELocationID locLastHub;
    /* 0x280 */ short RaceDifficulty; // cBENewPlayerInterface::getDifficultyLevel(true) (descriptive name)
    /* 0x282 */ short RaceDifference; // setDifficultyLevel clears it (PSP mDifference)
    /* 0x284 */ short FreestyleDifficulty; // getDifficultyLevel(false) (descriptive name)
    /* 0x286 */ short FreestyleDifference; // as RaceDifference
    // Descriptive names (the PSP record keeps its unlocks in other tables).
    /* 0x288 */ short* mpBoltsMap; // maps a bolt ID back to its slot in mSlots; each record keeps its own
    /* 0x28C */ int mNumSlots; // entries of mSlots in use, by its use
    /* 0x290 */ tBEProfileSlot mSlots[525];
    tBEProfileSlot* getSlot(int id) { return &mSlots[mpBoltsMap[id]]; } // no source name
    tBEProfileSlot* getSlotAt(int index) { return &mSlots[index]; } // no source names
    int getSlotIndex(int id) { return mpBoltsMap[id]; } // no source name; the slot of an ID, or -1
    tBEProfileSlot* getSlots() { return mSlots; }
    int getNumSlots() { return mNumSlots; }
    // getSlot for an ID that may have no slot (no source name).
    tBEProfileSlot* findSlot(int id)
    {
        short index = mpBoltsMap[id];
        if (index >= 0)
            return &mSlots[index];
        return 0;
    }
    /* 0xAC4 */ int mMoney;
    /* 0xAC8 */ unsigned int mTotalMoneyEarned;
    /* 0xACC */ unsigned int mVisitLocFlags; // a bit per eBELocationID (PSP name, cBECharProfileDB)
    /* 0xAD0 */ tBETrackScore mScoreStats[26]; // PSP name (cBECharProfileDB)
    /* 0xBA0 */ tBEPeakMedals mPeakMainEventMedals[3];
    /* 0xBB8 */ char mCareerHighlights[8];
    /* 0xBC0 */ char mCharacterID; // descriptive: the character of the record (init sets it)
    /* 0xBC1 */ tBERelationDB mAggression[10]; // toward each character (PSP: cBEAggressionInterface, [4][4])
    /* 0xBDF */ tBEStatDB statDB; // PSP 0x460
    /* 0xBE6 */ tBEBAGTData mBAGTData; // descriptive: cBEBAGTInterface::submit stores it
    /* 0xDE4 */ tRiderBest mCareerBests; // written by cBEScoreInterface::processRiderBest
    /* 0xE38 */ tMessageList Messages; // the character's message list
    /* 0xF08 */ int mMessageFlags[8]; // descriptive: a bit per flag, set from fe/messagecenter
    // No source names. The pointer locals give retail's code.
    bool getFlag(int flag)
    {
        int mask = 1 << (flag % 32);
        return (mMessageFlags[flag / 32] & mask) != 0;
    }
    void setFlag(int flag, bool value)
    {
        int word = flag / 32;
        int bit = flag - word * 32;
        int* flags = mMessageFlags;
        if (value) {
            int* slot = &flags[word];
            *slot |= 1 << bit;
        } else {
            int* slot = &flags[word];
            *slot &= ~(1 << bit);
        }
    }
    // A bit per award received (PSP name; unsigned char[4] there, and the PS2's init clears only 4 bytes).
    /* 0xF28 */ unsigned char mAwardsReceived[8];
    /* 0xF30 */ char bPosters[6]; // owned bits
    /* 0xF36 */ char bTradingCards[15];
    /* 0xF45 */ char bConceptArts[13];
    /* 0xF52 */ char bVideos[1];
    /* 0xF53 */ char bToys[4];
    /* 0xF57 */ char bCheatChars[3]; // owned bits, in tRewardBits in the PSP build
    // The song bits, PSP names (tRewardBits); the PSP's bPlayList ends at the same place.
    /* 0xF5A */ char bOwnedSongList[8];
    /* 0xF62 */ char bPlayList[8];
    /* 0xF6A */ char UnknownF6A[0x6];
    /* 0xF70 */ unsigned long iOwnedSongList; // a bit per song bought (64-bit on the EE)
    /* 0xF78 */ char iPlayList[0x8]; // a bit per song in the playlist (an unsigned long long in the PSP build)
    /* 0xF80 */ int mRadioMode; // cBERewardInterface::getRadioMode
    /* 0xF84 */ char UnknownF84[0x4];
    void restoreEquipped(); // descriptive name
    void resetSlotFlags();
    int getSlotBoltID(int slot); // descriptive name
    void setBoltOwned(int id, bool value); // descriptive name
    int isBoltEquipped(int id); // descriptive name
    int hasSlotFlags(int id, int mask); // descriptive name
    void initAllAggression(); // descriptive name
    void initAggression(int character); // descriptive name
    // be/bedbprofile, unnamed (see docs/unnamed_symbols.md).
    void equipDefaultBolts(); // equips the character's default bolts
    void initSlots(int character); // builds the slot table from the character's bolts
    int setBoltEquipped(int boltID, bool equip); // equips or removes a bolt; 0 on failure
    int checkBoltRules(int boltID, int equip); // applies the bolt's equip rules
    int checkRuleBolts(int* found); // descriptive name
    int equipMissingDefaults(); // descriptive name
};

// The points a grab trick earns.
struct tBEGrabPointsDB { // size 0x8
    /* 0x0 */ int pointsPerGrab;
    /* 0x4 */ int pointsPerSec;
};

// A 0xAC-byte record the network settings hold two of (no source name; its fields aren't known).
struct tNetworkRecord {
    /* 0x00 */ int Unknown00[0x2B];
};

// The network game's settings (PSP name; the PSP's is 0x330 bytes). Size 0x4B0 on the PS2. The PS2's bools
// are words; the members from nPlayerID to strPassword are at their PSP offsets.
struct tBENetworkDB {
    /* 0x000 */ bool bIsNetworkGame;
    /* 0x004 */ bool bIsRankedGame;
    /* 0x008 */ bool bIsHost; // cBENetworkInterface::getIsHost reads it
    /* 0x00C */ int iPort;
    /* 0x010 */ float fLatency;
    // PSP names by layout (no decompiled code uses them); the PSP's bDisabledPlayers and iClientID that follow
    // them have no room here.
    /* 0x014 */ char strLocalAddr[256];
    /* 0x114 */ char strRemoteAddr[256];
    /* 0x214 */ int nPlayerID;
    /* 0x218 */ char strHostName[120];
    /* 0x290 */ char strGameName[120];
    /* 0x308 */ char strPassword[30];
    /* 0x328 */ int Unknown328;
    /* 0x32C */ int Unknown32C;
    /* 0x330 */ tNetworkRecord Unknown330;
    /* 0x3DC */ tNetworkRecord Unknown3DC;
    /* 0x488 */ char Unknown488[0x10];
    /* 0x498 */ char Unknown498[0x10];
    /* 0x4A8 */ unsigned char oppCharacterAttributes[7];
};

// One entry of a high score table (PSP names; the PS2 name field is 12 bytes, 24 on the PSP). Size 0x14.
struct tBEHighScore {
    /* 0x00 */ unsigned int uiHighScore;
    /* 0x04 */ int cCharacter;
    /* 0x08 */ char strUserName[12];
};

// A character's two rivals (no source name). Size 0xC.
struct tRivalPair {
    /* 0x0 */ int Character;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ int Unknown8;
};
extern tRivalPair kRivalPairs[10]; // descriptive name: each character's starting friend (Unknown4) and enemy (Unknown8)
// The platinum thresholds, four bytes per location (see getPlatinumGoal; PSP's tBEPlatinumDB is six bytes).
struct tBEPlatinumDB {
    /* 0x00 */ short locationID;
    /* 0x02 */ short Value;
};

// The high score tables a new game starts with (PSP name).
extern tBEHighScore kHighScoresDefault[26][5];

// An interface singleton whose class isn't identified yet.
class cBEInterface;

// One peak race's goals (PSP name and layout). Size 0x14.
struct tBEPeakDB {
    /* 0x00 */ short eventID;
    /* 0x02 */ short round; // 1 to 3
    /* 0x04 */ unsigned short goal;      // getPeakGoal
    /* 0x06 */ unsigned short timeLimit; // getPeakTimeLimit, in seconds
    /* 0x08 */ unsigned short splitGoals[5];
    /* 0x12 */ unsigned short prize; // in hundreds
};

// How much of the race HUD shows (PSP names; tBEOptionDB::iHUDDetail). defaultHUD picks MAX. cOVStateHUD1P::onUpdate
// trims the HUD's render flags for MIN, onRender2D hides the HUD for NONE, and the options menu offers NUM choices.
enum eBEHUDDetail {
    kHUDDETAIL_MAX = 0,
    kHUDDETAIL_MIN = 1,
    kHUDDETAIL_NONE = 2,
    kHUDDETAIL_NUM = 3,
};

// The saved options. The PS2 record differs from the PSP build's (tBEOptionDB): its HUD detail is in the top
// two bits of the first word, behind 30 bits of other settings. Only what decompiled code uses is declared.
struct tBEOptionDB {
    // PSP names for the sound settings, which the PS2 keeps in the same order.
    /* 0x00 */ unsigned int iRadioBigVolume : 4;
    /* 0x00 */ unsigned int iCharVolume : 4;
    /* 0x00 */ unsigned int iSFXVolume : 4;
    /* 0x00 */ unsigned int iSoundMode : 2;
    /* 0x00 */ unsigned int iAudioMix : 2;
    /* 0x00 */ unsigned int iUseArcadeSFX : 1;
    /* 0x00 */ unsigned int iUseDJSpeech : 1;
    /* 0x00 */ unsigned int iUseVOIP : 1;
    /* 0x00 */ unsigned int iUseMetricUnits : 1;
    /* 0x00 */ unsigned int iUseWidescreen : 2;
    /* 0x00 */ unsigned int iLanguage : 3;
    /* 0x00 */ unsigned int iBrightness : 4;
    /* 0x00 */ unsigned int iReplayOption : 1;
    /* 0x00 */ unsigned int iHUDDetail : 2;
    /* 0x04 */ unsigned int Unknown04 : 2; // reset with the sound settings
    /* 0x05 */ signed char iVtDelta;
    /* 0x06 */ signed char iHzDelta;
    /* 0x07 */ char QuickKeyMessage[10][64];
    /* 0x287 */ char Unknown287[0x1];
};

class cBERewardDB;
class cBEUserAwards;

struct tBESimDB {
    /* 0x00 */ short Location;
    /* 0x02 */ short Heat;
    /* 0x04 */ short Score[5]; // score / 100 for heat 1, heat 2 and the solo final (getSimThreshold)
    /* 0x0E */ short TimeLimit; // seconds
};

// One player's profile row (10 characters on PS2); static destruction runs as 3 rows of 10 in be/all_in_one_be.
struct tBEProfileRow {
    cBEProfileLib charProfile[10];
};

// The price of each attribute level (PSP DWARF name, the type of cBELibrary::attribCost).
struct tBEAttribcostDB {
    /* 0x0 */ int iLevel;
    /* 0x4 */ int iCost;
};

// What each medal is worth at a location, in hundreds (PSP DWARF name, the type of cBELibrary::trackReward). Size 0x14.
struct tBETrackRewardDB {
    /* 0x00 */ int Location;
    /* 0x04 */ int Cash[4];
};

class cBELibrary {
public:
    cBELibrary();
    static void loadData();
    void debugReloadData(); // PSP name
    static void readFromData(void* data);
    static void writeToData(void* data);
    static tBEHighScore highScores[26][5];
    static tBENetworkDB networkDB;
    ~cBELibrary();
    // [profile].charProfile[character] on the PS2 (cBEProfileLib[4] in the PSP).
    static tBEProfileRow profileLib[3];
    void newProfile(char index);
    static cBEProfileLib& getCareer(int profile, int character) { return profileLib[profile].charProfile[character]; }
    static int getCharacterID(int rider);
    static int getCheatCharacterID(int rider);
    static int getProfileIndex(int rider);
    // The score table slot for an event at a location; 26 means it has none.
    static int getScoreType(eBELocationID location, eBEGameEvent event);
    static int getRiderIndex(int profile);

    static tBECharacterDB characterDB[];
    static tBEStatDefault statDefault[10]; // one on PSP
    static cBERaceDB raceDB;
    static cBEPlayerDB playerDB[];
    static tBELocationDB locationDB[kMAX_LOCATIONS];
    static tBEPeakDB peakDB[18];
    static tBESectionDB sectionDB[50];
    static tBEMissionInfoDB missionInfo[88]; // 52 in the PSP build
    static tBEPictureDB pictureDB[22];
    static tBESimDB simDB[30]; // PSP name (heat scores and time limits)
    static tBEPathDB gamePathDB[3];
    static tBEGrabPointsDB grabPointsDB[85];
    // The collectibles on each location, one column per collectible kind (just one so far). The PSP name
    // (cBELibrary::secCollectibles, tBESecCollectInfoDB[23] there; the same getTotalCollectFor* functions read it).
    static signed char secCollectibles[23][1];
    // The price of each attribute level and what each medal is worth at a location (PSP DWARF names; July 17's
    // getCostForNextIncrement asserts "iLevel == cBELibrary::attribCost[iLevel].iLevel").
    static tBEAttribcostDB attribCost[10];
    static tBETrackRewardDB trackReward[17];
    // The static tables below carry their PSP names (SSX On Tour debug map, cBELibrary::); their place in the
    // PSP's table order matches retail's.
    static char gameModeDB[7][0x3C];         // the name of each game mode
    static tBEEventDB gameEventDB[14];        // the game events
    static char cheatCharacterDB[20][8];      // the short names of the cheat characters
    static tBEPlatinumDB platinumDB[20];
    static short highlightLevel[8][3];        // the value each challenge type needs for its three levels
    static tBEOptionDB optionDB;              // the options cBEOptionInterface::submit saves
    static cBERewardDB rewardDB;
    static cBEUserAwards userAwards;
    // The five-entry high score table of an event at a location, or 0 (see docs/unnamed_symbols.md).
    static tBEHighScore* getHighScoreTable(int location, int gameEvent);
};

// The default relation table (be/be; see docs/unnamed_symbols.md).
extern tBERelationDB kDefaultRelation[];

#endif /* BE_BELIBRARY_H */
