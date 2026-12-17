#include "common.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "bx/memman.h"
#include "main/gamemode.h"

// The most AI riders allowed, by game path and game mode (the PSP table has eight modes; its name is unknown).
unsigned int uiAI[3][7] = {
    { 5, 0, 0, 0, 0, 1, 1 },
    { 5, 0, 0, 0, 0, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0 },
};

INCLUDE_ASM("be/beintnewrace", getThis__19cBENewRaceInterface);
#ifdef SKIP_ASM
// The singleton, created on first use (bIsActive cleared as in the PSP build).
cBENewRaceInterface* cBENewRaceInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BENewRaceInt", 0, 0) cBENewRaceInterface;
        instance->bIsActive = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintnewrace", submit__19cBENewRaceInterface);
#ifdef SKIP_ASM
void cBENewRaceInterface::submit()
{
    cBELibrary::raceDB = newRace;
}
#endif

INCLUDE_ASM("be/beintnewrace", discard__19cBENewRaceInterface);
#ifdef SKIP_ASM
void cBENewRaceInterface::discard()
{
    newRace = cBELibrary::raceDB;
}
#endif

INCLUDE_ASM("be/beintnewrace", setNumberHumans__19cBENewRaceInterfacei);
#ifdef SKIP_ASM
void cBENewRaceInterface::setNumberHumans(int var)
{
    newRace.iNumberHumans = var;
    newRace.iNumberRiders = var + newRace.iNumberAI + newRace.iNumberMissionRiders;
    for (int i = 0; i < 6; i++)
    {
        newRace.playerID[i] = i;
        newRace.riderID[i] = i;
    }
}
#endif

INCLUDE_ASM("be/beintnewrace", setNumberMission__19cBENewRaceInterfacei);
#ifdef SKIP_ASM
void cBENewRaceInterface::setNumberMission(int var)
{
    newRace.iNumberMissionRiders = var;
    newRace.iNumberRiders = newRace.iNumberHumans + newRace.iNumberAI + var;
}
#endif

INCLUDE_ASM("be/beintnewrace", setDebugLocationFile__19cBENewRaceInterfacePCc);
#ifdef SKIP_ASM
// Points the current location (and the last section) at a debug course file.
void cBENewRaceInterface::setDebugLocationFile(const char* fileName)
{
    strcpy(cBELibrary::locationDB[newRace.iLocationIdx].fileName, fileName);
    strcpy(cBELibrary::locationDB[newRace.iLocationIdx].bigfileName, fileName);
    strcpy(cBELibrary::locationDB[newRace.iLocationIdx].locationName, fileName);
    strcpy(cBELibrary::sectionDB[49].fileName, fileName);
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocation__C19cBENewRaceInterface);
#ifdef SKIP_ASM
const tBELocationDB* cBENewRaceInterface::getLocation() const
{
    return &cBELibrary::locationDB[newRace.iLocationIdx];
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationID__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getLocationID() const
{
    return newRace.iLocationIdx;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationName__C19cBENewRaceInterface);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getLocationName() const
{
    return cBELibrary::locationDB[newRace.iLocationIdx].locationName;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationShortName__C19cBENewRaceInterface);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getLocationShortName() const
{
    return cBELibrary::locationDB[newRace.iLocationIdx].shortName;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationBigFile__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getLocationBigFile(int location) const
{
    return cBELibrary::locationDB[location].bigfileName;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationFile__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getLocationFile(int iLocation) const
{
    return cBELibrary::locationDB[iLocation].fileName;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationName__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getLocationName(int iLocation) const
{
    return cBELibrary::locationDB[iLocation].locationName;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationPeak__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
eBEPeakID cBENewRaceInterface::getLocationPeak(int iLocation) const
{
    return cBELibrary::locationDB[iLocation].segmentID;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationPeak__C19cBENewRaceInterface);
#ifdef SKIP_ASM
eBEPeakID cBENewRaceInterface::getLocationPeak() const
{
    return cBELibrary::locationDB[newRace.iLocationIdx].segmentID;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationType__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
eBELocationType cBENewRaceInterface::getLocationType(int iLocation) const
{
    return cBELibrary::locationDB[iLocation].type;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationIDFromScript__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
eBELocationID cBENewRaceInterface::getLocationIDFromScript(int iScriptID) const
{
    for (int i = 0; i < kMAX_LOCATIONS; i++)
    {
        if (cBELibrary::locationDB[i].scriptID == iScriptID)
        {
            return cBELibrary::locationDB[i].locationID;
        }
    }
    return kLOCATION_DEBUG;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationDifficulty__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
int cBENewRaceInterface::getLocationDifficulty(int location) const
{
    return cBELibrary::locationDB[location].difficulty;
}
#endif

INCLUDE_ASM("be/beintnewrace", getSectionFile__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getSectionFile(int iSection) const
{
    return cBELibrary::sectionDB[iSection].fileName;
}
#endif

INCLUDE_ASM("be/beintnewrace", getSectionType__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
eBESectionType cBENewRaceInterface::getSectionType(int iSection) const
{
    return cBELibrary::sectionDB[iSection].type;
}
#endif

INCLUDE_ASM("be/beintnewrace", assignPlayer__19cBENewRaceInterfaceii);
#ifdef SKIP_ASM
void cBENewRaceInterface::assignPlayer(int iGate, int iPlayer)
{
    newRace.playerID[iGate] = iPlayer;
    newRace.riderID[iPlayer] = iGate;
}
#endif

INCLUDE_ASM("be/beintnewrace", setNumberAI__19cBENewRaceInterfaceUi);
#ifdef SKIP_ASM
// Sets the AI rider count and reports whether it's within the limit for the race type.
bool cBENewRaceInterface::setNumberAI(unsigned int var)
{
    newRace.iNumberAI = var;
    newRace.iNumberRiders = newRace.iNumberHumans + var + newRace.iNumberMissionRiders;
    return var <= uiAI[newRace.cGamePath][newRace.cGameMode];
}
#endif

INCLUDE_ASM("be/beintnewrace", setGameMode__19cBENewRaceInterface11eBEGameMode);
#ifdef SKIP_ASM
// Switches the race to a game mode the path allows, and sets up its riders.
bool cBENewRaceInterface::setGameMode(eBEGameMode var)
{
    tBEPathDB path = cBELibrary::gamePathDB[newRace.cGamePath];
    int humans = 1;
    int ai = 5;
    if (newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
        humans = 2;
        ai = 4;
    }
    if (path.cModes[var] != 1) {
        return false;
    }
    if (var == 4) {
        newRace.cGameMode = var;
        setNumberHumans(1);
        setNumberAI(0);
        setNumberMission(1);
        cBENewPlayerInterface* player = cBENewPlayerInterface::getThis();
        cBENewPlayerInterface::setToMissionMan(1);
        player->submit();
    } else if (newRace.cGameMode == kGAMEMODE_FREERIDE) {
        setNumberHumans(humans);
        setNumberAI(0);
        setNumberMission(0);
        cBENewPlayerInterface* player = cBENewPlayerInterface::getThis();
        if (cBENewPlayerInterface::isMissionMan(1)) {
            player->resetFromMissionMan(1);
            player->submit();
        }
    }
    newRace.cGameMode = var;
    if (var == 3 || var == 5 || var == 6) {
        setNumberHumans(humans);
        if ((newRace.cGameEvent == kGAMEEVENT_RIVALTIME || newRace.cGameEvent == kGAMEEVENT_RIVALPOINTS) && newRace.cGamePath != kGAMEPATH_MULTIPLAYER) {
            setNumberAI(1);
        } else {
            setNumberAI(0);
        }
        setNumberMission(0);
    }
    if (var == 0) {
        setNumberHumans(humans);
        setNumberAI(ai);
        setNumberMission(0);
    }
    if (var == 1) {
        setNumberHumans(humans);
        setNumberAI(1);
        setNumberMission(0);
    }
    if (var == 5) {
        setGameEvent(kGAMEEVENT_RIVALTIME);
    }
    return true;
}
#endif

INCLUDE_ASM("be/beintnewrace", setGamePath__19cBENewRaceInterface11eBEGamePath);
#ifdef SKIP_ASM
// Sets the game path and the rider counts it allows.
void cBENewRaceInterface::setGamePath(eBEGamePath var)
{
    newRace.cGamePath = var;
    switch (var) {
    case kGAMEPATH_WORLDCIRCUIT:
        setNumberHumans(1);
        setNumberAI(0);
        break;
    case kGAMEPATH_SINGLEEVENT:
        setNumberHumans(1);
        if (getAIRiders_Num() < 0) {
            setNumberAI(0);
        }
        if (getAIRiders_Num() >= 6) {
            setNumberAI(5);
        }
        break;
    case kGAMEPATH_MULTIPLAYER:
        setNumberHumans(2);
        setNumberAI(0);
        break;
    }
}
#endif

INCLUDE_ASM("be/beintnewrace", setGameEvent__19cBENewRaceInterface12eBEGameEvent);
#ifdef SKIP_ASM
// The game event table (see docs/unnamed_symbols.md).

bool cBENewRaceInterface::setGameEvent(eBEGameEvent var)
{
    tBEEventDB eventRec = cBELibrary::gameEventDB[var];
    newRace.cGameEvent = var;
    // 4 and 5 are rival time and rival points on the PS2 (the PSP's enum has one more value before them).
    switch (static_cast<int>(var)) {
    case 4:
    case 5:
        if (newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            setNumberAI(0);
        } else {
            setNumberAI(1);
        }
        break;
    }
    return eventRec.iValidMode == newRace.cGameMode;
}
#endif

INCLUDE_ASM("be/beintnewrace", getEventName__C19cBENewRaceInterface);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getEventName() const
{
    return cBELibrary::gameEventDB[newRace.cGameEvent].strEventName;
}
#endif

INCLUDE_ASM("be/beintnewrace", getEventName__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getEventName(int gameEvent) const
{
    return cBELibrary::gameEventDB[gameEvent].strEventName;
}
#endif

INCLUDE_ASM("be/beintnewrace", getPathName__C19cBENewRaceInterface);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getPathName() const
{
    return cBELibrary::gamePathDB[newRace.cGamePath].strPathName;
}
#endif

INCLUDE_ASM("be/beintnewrace", getModeName__C19cBENewRaceInterface);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getModeName() const
{
    return cBELibrary::gameModeDB[newRace.cGameMode];
}
#endif

INCLUDE_ASM("be/beintnewrace", getModeName__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
const char* cBENewRaceInterface::getModeName(int mode) const
{
    return cBELibrary::gameModeDB[mode];
}
#endif

INCLUDE_RODATA("be/beintnewrace", D_0045A0F0);

INCLUDE_ASM("be/beintnewrace", getSimThreshold__19cBENewRaceInterfaceiii);
#ifdef SKIP_ASM
int cBENewRaceInterface::getSimThreshold(int round, int iRider, int difficulty)
{
    float DifficultyMultiplier = 1.0f;
    if (round == 0) {
        round = 1;
    }
    if (difficulty == 0 && iRider != 0) {
        DifficultyMultiplier = 0.9f;
    } else if (difficulty == 2 && iRider != 0) {
        DifficultyMultiplier = 1.2f;
    }
    for (int i = 0; i < 30; i++) {
        if (cBELibrary::simDB[i].Location == newRace.iLocationIdx && cBELibrary::simDB[i].Heat == round) {
            int score = static_cast<int>(static_cast<float>(cBELibrary::simDB[i].Score[iRider] * 100) * DifficultyMultiplier);
            int jitter = static_cast<int>(GMrand() % 200) - 100;
            score += static_cast<int>(static_cast<float>(score * jitter) * 0.0005f);
            return score - score % 20;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintnewrace", getTimeLimit__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
// The peak events keep their limits in a table of their own. Otherwise the limit is looked up by location and
// heat, first for the current location and then for the next one.
int cBENewRaceInterface::getTimeLimit(int round) const
{
    if (newRace.cGameEvent >= 6 && newRace.cGameEvent <= 11) {
        return getPeakTimeLimit(static_cast<eBEGameEvent>(newRace.cGameEvent), round);
    }
    if (round == 0) {
        round = 1;
    }
    for (int i = 0; i < 30; i++) {
        if (cBELibrary::simDB[i].Location == newRace.iLocationIdx && cBELibrary::simDB[i].Heat == round) {
            return cBELibrary::simDB[i].TimeLimit;
        }
    }
    for (int i = 0; i < 30; i++) {
        if (cBELibrary::simDB[i].Location == mNextLocation && cBELibrary::simDB[i].Heat == round) {
            return cBELibrary::simDB[i].TimeLimit;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintnewrace", getPeakGoal__C19cBENewRaceInterface12eBEGameEventi);
#ifdef SKIP_ASM
int cBENewRaceInterface::getPeakGoal(eBEGameEvent eventMode, int round) const
{
    round += (eventMode - 6) * 3;
    return cBELibrary::peakDB[round].goal;
}
#endif

INCLUDE_ASM("be/beintnewrace", getPeakTimeLimit__C19cBENewRaceInterface12eBEGameEventi);
#ifdef SKIP_ASM
int cBENewRaceInterface::getPeakTimeLimit(eBEGameEvent eventMode, int round) const
{
    round += (eventMode - 6) * 3;
    return cBELibrary::peakDB[round].timeLimit;
}
#endif

INCLUDE_ASM("be/beintnewrace", getPeakRewardAmount__19cBENewRaceInterfaceii);
#ifdef SKIP_ASM
int cBENewRaceInterface::getPeakRewardAmount(int gameEvent, int difficulty)
{
    difficulty += (gameEvent - 6) * 3;
    return cBELibrary::peakDB[difficulty].prize * 100;
}
#endif

INCLUDE_ASM("be/beintnewrace", getPeakSplitTimePoints__C19cBENewRaceInterface12eBEGameEventii);
#ifdef SKIP_ASM
// Peak race game events start at 6; there are three difficulties each.
int cBENewRaceInterface::getPeakSplitTimePoints(eBEGameEvent eventMode, int round, int checkpointID) const
{
    round += (eventMode - 6) * 3;
    return cBELibrary::peakDB[round].splitGoals[checkpointID];
}
#endif

INCLUDE_ASM("be/beintnewrace", getPlatinumGoal__C19cBENewRaceInterface13eBELocationID12eBEEventGoal);
#ifdef SKIP_ASM
// The platinum threshold of an event at a location: seconds for races, points (stored x100 for some) for
// freestyle. Peak events have none.
int cBENewRaceInterface::getPlatinumGoal(eBELocationID location, eBEEventGoal goal) const
{
    if (static_cast<unsigned int>(goal - 9) < 3 || goal == 6 || goal == 7 || goal == 8) {
        return -1;
    }
    if (location < kLOCATION_ABC1) {
        if (goal == 0) {
            return cBELibrary::platinumDB[static_cast<short>(location)].Value;
        }
        return cBELibrary::platinumDB[static_cast<short>(location)].Value * 100;
    }
    if (goal == 4) {
        return cBELibrary::platinumDB[static_cast<short>(location)].Value;
    }
    if (goal == 5) {
        // The points goal of these locations is three entries further on.
        return cBELibrary::platinumDB[static_cast<short>(location) + 3].Value * 100;
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintnewrace", getRival__C19cBENewRaceInterface);
#ifdef SKIP_ASM
// The rival of the human rider at this peak.
int cBENewRaceInterface::getRival() const
{
    int charID = cBENewPlayerInterface::getThis()->getRiderCharID(
        cBENewPlayerInterface::getThis()->getHumanRider(false));
    switch (getLocationPeak(newRace.iLocationIdx)) {
    case kPEAK_1:
        return charID == 3 ? 5 : 3;
    case kPEAK_2:
        return charID == 7 ? 4 : 7;
    case kPEAK_3:
        return charID == 8 ? 6 : 8;
    default:
        return 3;
    }
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationPeak__19cBENewRaceInterfacei);
#ifdef SKIP_ASM
// Maps the value to one of 0-4 in blocks (0-4 -> 0, 5-7 -> 1, 8-10 -> 2, 11-13 -> 3, 14-16 -> 4), else 4.
int cBENewRaceInterface::getLocationPeak(int iLocation)
{
    switch (iLocation) {
    case kLOCATION_ABC1:
    case kLOCATION_DBC2:
    case kLOCATION_EBC3:
        return 4;
    case kLOCATION_ARA1:
    case kLOCATION_BRA2:
    case kLOCATION_CRA3:
    case kLOCATION_DRA4:
    case kLOCATION_ERA5:
        return 0;
    case kLOCATION_ASS1:
    case kLOCATION_DSS2:
    case kLOCATION_ESS3:
        return 1;
    case kLOCATION_ABA1:
    case kLOCATION_CBA2:
    case kLOCATION_EBA3:
        return 2;
    case kLOCATION_BHP1:
    case kLOCATION_CHP2:
    case kLOCATION_EHP3:
        return 3;
    }
    return 4;
}
#endif

INCLUDE_ASM("be/beintnewrace", getLocationPeakSlot__19cBENewRaceInterfacei);
#ifdef SKIP_ASM
// Maps the value to one of 0-3 in blocks of three (0-4 -> 0, 5-7 -> 1, 8-10 -> 3, 11-13 -> 2), else 12.
int cBENewRaceInterface::getLocationPeakSlot(int gameEvent)
{
    switch (gameEvent) {
    case 14:
    case 15:
    case 16:
        return 12;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return 0;
    case 5:
    case 6:
    case 7:
        return 1;
    case 8:
    case 9:
    case 10:
        return 3;
    case 11:
    case 12:
    case 13:
        return 2;
    }
    return 12;
}
#endif

INCLUDE_ASM("be/beintnewrace", getDefaultGameMode__C19cBENewRaceInterface12eBEGameEvent);
#ifdef SKIP_ASM
// The game mode an event is played in (PSP name; the same switch as the PSP's, which asserts on a bad event).
eBEGameMode cBENewRaceInterface::getDefaultGameMode(eBEGameEvent gameEvent) const
{
    switch (gameEvent) {
    case kGAMEEVENT_RACE:
        return kGAMEMODE_RACE;
    case kGAMEEVENT_SLOPESTYLE:
        return kGAMEMODE_SLOPESTYLE;
    case kGAMEEVENT_SUPERPIPE:
        return kGAMEMODE_HALFPIPE;
    case kGAMEEVENT_BIGAIR:
        return kGAMEMODE_BIGAIR;
    case kGAMEEVENT_RIVALTIME:
        return kGAMEMODE_TIMECHALLENGE;
    case kGAMEEVENT_RIVALPOINTS:
        return kGAMEMODE_PNTSCHALLENGE;
    case kGAMEEVENT_FREERIDE:
    case kGAMEEVENT_MISSION:
        return kGAMEMODE_FREERIDE;
    }
    return kGAMEMODE_RACE;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cBENewRaceInterface* cBENewRaceInterface::instance = 0;
bool cBENewRaceInterface::bIsBamLocation = true;
int cBENewRaceInterface::mNextLocation = -1;
#endif
