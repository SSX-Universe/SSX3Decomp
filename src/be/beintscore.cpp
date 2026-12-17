#include "common.h"
#include "be/beintcharacter.h"
#include "be/beintnewrace.h"
#include "be/be.h"
#include "bx/memman.h"
#include "be/beintscore.h"
#include "be/berules.h"
#include "be/belibrary.h"
#include "be/bedbprofile.h"
#include "realmem.h"
#include "be/beintreward.h"
#include "ai/ridermetrix.h"
#include <string.h>


INCLUDE_ASM("be/beintscore", getThis__17cBEScoreInterface);
#ifdef SKIP_ASM
// The score interface singleton, created on first use. The PSP build also resets m_iBestScoreInEvent,
// which the PS2 class does not have.
cBEScoreInterface* cBEScoreInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BEScoreInt", 0, 0) cBEScoreInterface;
        instance->bIsActive = false;
        instance->bNewHighScore[0] = false;
        instance->bNewHighScore[1] = false;
        instance->mNewTrackHighScoreIndex[0] = -1;
        instance->mNewTrackHighScoreIndex[1] = -1;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintscore", __17cBEScoreInterface);
#ifdef SKIP_ASM
cBEScoreInterface::cBEScoreInterface()
    : cBEInterface(kNoInit)
{
    discard();
}
#endif

INCLUDE_ASM("be/beintscore", submit__17cBEScoreInterface);
#ifdef SKIP_ASM
void cBEScoreInterface::submit() {}
#endif

INCLUDE_ASM("be/beintscore", discard__17cBEScoreInterface);
#ifdef SKIP_ASM
void cBEScoreInterface::discard()
{
    bNewHighScore[0] = false;
    bNewHighScore[1] = false;
    mNewTrackHighScoreIndex[0] = -1;
    mNewTrackHighScoreIndex[1] = -1;
    MEM_fill(LastEventStats, 0, sizeof(LastEventStats));
    for (int i = 0; i < 2; i++) {
        LastEventStats[i].rank = -1;
    }
}
#endif

INCLUDE_ASM("be/beintscore", processRiderStats__17cBEScoreInterfaceiPC11tRiderStats);
#ifdef SKIP_ASM
// Records the stats in the rider's bests: only for the first two profiles, and only on game path 0.
void cBEScoreInterface::processRiderStats(int iRider, const tRiderStats* riderStat)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    if (cBELibrary::raceDB.cGamePath == kGAMEPATH_WORLDCIRCUIT && profile < 2)
    {
        processRiderBest(iRider, riderStat, -1, -1);
    }
}
#endif

INCLUDE_ASM("be/beintscore", processEventRiderStats__17cBEScoreInterfaceiPC11tRiderStatsUi);
#ifdef SKIP_ASM
// Records a rider's result in an event: keeps a copy of the stats, enters a high score into the event's
// table and updates the bests. In a race or time trial the score is a time in ticks (lower is better).
void cBEScoreInterface::processEventRiderStats(int iRider, const tRiderStats* pRiderStats, unsigned int uiPoints)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    if (profile < 2) {
        LastEventStats[profile].ridingStats = *pRiderStats;
        LastEventStats[profile].rank = -1;
        int gameEvent;
        cBECharProfileDB* career;
        bool bTimed = false;
        processRiderStats(iRider, pRiderStats);
        cBENewRaceInterface* newRace =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        int character = cBELibrary::getCharacterID(iRider);
        gameEvent = newRace->getGameEvent();
        int location = cBELibrary::locationDB[cBELibrary::raceDB.iLocationIdx].locationID;
        career = reinterpret_cast<cBECharProfileDB*>(&cBELibrary::getCareer(profile, character));
        bNewHighScore[profile] = false;
        mNewTrackHighScoreIndex[profile] = -1;
        if (location == kLOCATION_DEBUG) {
            location = 0;
        }
        if (cBELibrary::raceDB.cGameMode == kGAMEMODE_RACE || cBELibrary::raceDB.cGameMode == kGAMEMODE_TIMECHALLENGE) {
            bTimed = true;
            uiPoints = static_cast<int>(uiPoints * (1.0f / 60.0f));
        }
        if (isEligibleForHighScore(profile)) {
            tBEHighScore* table = cBELibrary::getHighScoreTable(location, gameEvent);
            if (table) {
                for (int i = 0; i < 5; i++) {
                    if (bTimed ? table[i].uiHighScore < uiPoints : uiPoints < table[i].uiHighScore) {
                        continue;
                    }
                    for (int j = 4; j > i; j--) {
                        table[j] = table[j - 1];
                    }
                    table[i].cCharacter = character;
                    table[i].uiHighScore = uiPoints;
                    strcpy(table[i].strUserName,
                           static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                               ->getPlayerName(iRider));
                    mNewTrackHighScoreIndex[profile] = i;
                    // The other player's entry moves down with the rest of the table.
                    if (cBENewRaceInterface::newRace.iNumberHumans >= 2) {
                        int other = 1 - profile;
                        if (mNewTrackHighScoreIndex[other] >= i) {
                            if (++mNewTrackHighScoreIndex[other] >= 5) {
                                mNewTrackHighScoreIndex[other] = -1;
                            }
                        }
                    }
                    break;
                }
            }
        }
        if (bTimed) {
            processRiderBest(iRider, pRiderStats, -1, uiPoints);
        } else {
            processRiderBest(iRider, pRiderStats, uiPoints, -1);
        }
        if (cBELibrary::raceDB.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
            bNewHighScore[profile] = career->updateScoreStats(static_cast<eBELocationID>(location),
                                                           static_cast<eBEGameEvent>(gameEvent), uiPoints);
        }
    }
}
#endif

INCLUDE_ASM("be/beintscore", processRiderRanking__17cBEScoreInterfaceiiUi);
#ifdef SKIP_ASM
// A rider's finishing rank: posts the career messages and awards the event's medal.
void cBEScoreInterface::processRiderRanking(int iRider, int iRanking, unsigned int uiPoints)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    if (profile < 2) {
        LastEventStats[profile].rank = iRanking;
        cBENewRaceInterface* newRace =
            static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        int character = cBELibrary::getCharacterID(iRider);
        int gameEvent = newRace->getGameEvent();
        int location = cBELibrary::locationDB[cBELibrary::raceDB.iLocationIdx].locationID;
        if (location == kLOCATION_DEBUG) {
            location = 0;
        }
        int medal = convertRankToMedal(iRanking);
        if (gameEvent == kGAMEEVENT_RIVALTIME || gameEvent == kGAMEEVENT_RIVALPOINTS) {
            medal = iRanking == 0 ? 1 : -1;
        }
        if (cBELibrary::raceDB.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
            postRankMessage(gameEvent, location, iRanking);
        }
        if (medal != kMEDAL_NONE) {
            if (cBELibrary::raceDB.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
                postFlaggedPeakMessages();
            }
            if (cBELibrary::raceDB.cGamePath == kGAMEPATH_WORLDCIRCUIT && gameEvent != kGAMEEVENT_RIVALTIME && gameEvent != kGAMEEVENT_RIVALPOINTS) {
                postRivalMessages();
            }
            cBERewardInterface* reward =
                static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
            if (cBELibrary::raceDB.cGamePath == kGAMEPATH_WORLDCIRCUIT && cBELibrary::raceDB.cGameMode != kGAMEMODE_FREERIDE) {
                int platinum = newRace->getPlatinumGoal(static_cast<eBELocationID>(location),
                                                        static_cast<eBEEventGoal>(gameEvent));
                if (platinum != -1) {
                    // Timed events have their goal in seconds and the score in ticks.
                    if (gameEvent == kGAMEEVENT_RACE || gameEvent == kGAMEEVENT_RIVALTIME) {
                        if (platinum * 60 >= static_cast<int>(uiPoints)) {
                            medal = kMEDAL_PLATINUM;
                        }
                    } else if (static_cast<int>(uiPoints) >= platinum) {
                        medal = kMEDAL_PLATINUM;
                    }
                }
                reward->calculateUserTrackMedalRewards(profile, character, static_cast<eBEGameEvent>(gameEvent),
                                                       static_cast<eBELocationID>(location),
                                                       static_cast<eBEMedalID>(medal));
            }
        }
    }
}
#endif

INCLUDE_ASM("be/beintscore", getHighScore__17cBEScoreInterfaceiii);
#ifdef SKIP_ASM
int cBEScoreInterface::getHighScore(int index, int location, int gameEvent)
{
    tBEHighScore* table = cBELibrary::getHighScoreTable(location, gameEvent);
    if (table != 0) {
        return table[index].uiHighScore;
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintscore", getCurrentHighScore__17cBEScoreInterfacei);
#ifdef SKIP_ASM
int cBEScoreInterface::getCurrentHighScore(int index)
{
    cBE::getBE()->getInterface(kInt_Newrace); // the result isn't used
    tBEHighScore* table = cBELibrary::getHighScoreTable(cBELibrary::raceDB.iLocationIdx, cBENewRaceInterface::newRace.cGameEvent);
    if (table != 0) {
        return table[index].uiHighScore;
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintscore", getCurrentHighScoreCharName__17cBEScoreInterfacei);
#ifdef SKIP_ASM
const char* cBEScoreInterface::getCurrentHighScoreCharName(int index)
{
    cBE::getBE()->getInterface(kInt_Newrace); // the result isn't used
    tBEHighScore* table = cBELibrary::getHighScoreTable(cBELibrary::raceDB.iLocationIdx, cBENewRaceInterface::newRace.cGameEvent);
    return table != 0 ? cBELibrary::characterDB[table[index].cCharacter].cShortName : kpEmptyScoreName;
}
#endif

INCLUDE_ASM("be/beintscore", getCurrentHighScoreUserName__17cBEScoreInterfacei);
#ifdef SKIP_ASM
const char* cBEScoreInterface::getCurrentHighScoreUserName(int index)
{
    cBE::getBE()->getInterface(kInt_Newrace); // the result isn't used
    tBEHighScore* table = cBELibrary::getHighScoreTable(cBELibrary::raceDB.iLocationIdx, cBENewRaceInterface::newRace.cGameEvent);
    if (table != 0) {
        return table[index].strUserName;
    }
    return kpEmptyScoreName;
}
#endif

INCLUDE_ASM("be/beintscore", getPlayerLastCompletedEventStats__17cBEScoreInterfacei);
#ifdef SKIP_ASM
tLastEventRiderStats* cBEScoreInterface::getPlayerLastCompletedEventStats(int rider)
{
    return &LastEventStats[rider];
}
#endif

INCLUDE_ASM("be/beintscore", getPlayerBestStats__17cBEScoreInterfaceii);
#ifdef SKIP_ASM
tRiderBest* cBEScoreInterface::getPlayerBestStats(int profile, int character)
{
    // Retail adds the row and column offsets together before the base; indexing profileLib adds the row first.
    int offset = profile * sizeof(cBELibrary::profileLib[0]) + character * sizeof(cBEProfileLib);
    cBEProfileLib* career = reinterpret_cast<cBEProfileLib*>(reinterpret_cast<char*>(cBELibrary::profileLib) + offset);
    return &career->mCareerBests;
}
#endif

INCLUDE_ASM("be/beintscore", getCurrentHighlightLevel__17cBEScoreInterfacei);
#ifdef SKIP_ASM
// The level reached in one career highlight (0-7) by the character of rider 0.
int cBEScoreInterface::getCurrentHighlightLevel(int Highlight)
{
    int characterID = cBELibrary::getCharacterID(0);
    return cBELibrary::profileLib[0].charProfile[characterID].mCareerHighlights[Highlight];
}
#endif

INCLUDE_ASM("be/beintscore", isBetterMedal__17cBEScoreInterfaceii);
#ifdef SKIP_ASM
// Whether second beats first (is lower). With no second it never does; with no first it always does.
int cBEScoreInterface::isBetterMedal(int first, int second)
{
    if (second == -1) {
        return 0;
    }
    if (first == -1) {
        return 1;
    }
    return second < first;
}
#endif

INCLUDE_ASM("be/beintscore", convertRankToMedal__17cBEScoreInterfacei);
#ifdef SKIP_ASM
// The medal for a finishing rank (0 is first place). The PS2 values are one above the PSP build's.
int cBEScoreInterface::convertRankToMedal(int Rank)
{
    switch (Rank) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    default:
        return -1;
    }
}
#endif

INCLUDE_ASM("be/beintscore", writeToReplayFrame__17cBEScoreInterfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBEScoreInterface::writeToReplayFrame(cReplayFramePtr *) {}
#endif

INCLUDE_ASM("be/beintscore", readFromReplayFrame__17cBEScoreInterfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBEScoreInterface::readFromReplayFrame(cReplayFramePtr *) {}
#endif

INCLUDE_ASM("be/beintscore", processHighlight__17cBEScoreInterfaceP16cBECharProfileDB16eBEChallengeTypei);
#ifdef SKIP_ASM
// The three value thresholds of each career highlight; see docs/unnamed_symbols.md.

// Raises the highlight's level to the number of thresholds the value has reached, if that's higher.
void cBEScoreInterface::processHighlight(cBECharProfileDB* profile, eBEChallengeType type, int value)
{
    int current = profile->mCareerHighlights[type];
    int level = 0;
    for (int i = 2; i >= 0; i--) {
        if (value >= cBELibrary::highlightLevel[type][i]) {
            level = i + 1;
            break;
        }
    }
    if (current < level) {
        profile->mCareerHighlights[type] = level;
    }
}
#endif

INCLUDE_RODATA("be/beintscore", D_0045A858);

INCLUDE_ASM("be/beintscore", processRiderBest__17cBEScoreInterfaceiPC11tRiderStatsii);
#ifdef SKIP_ASM
// Updates the character's career bests and the highlights they reach (only on game path 0). The first
// eight come from the rider's stats; the last two are the race time and the score.
void cBEScoreInterface::processRiderBest(int iRider, const tRiderStats* riderStat, int iScore, int iTime)
{
    if (cBELibrary::raceDB.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
        int profileIndex = cBELibrary::getProfileIndex(iRider);
        if (static_cast<unsigned int>(profileIndex) < 3) {
            int character = cBELibrary::getCharacterID(iRider);
            cBEProfileLib* career = &cBELibrary::getCareer(profileIndex, character);
            cBECharProfileDB* profile = reinterpret_cast<cBECharProfileDB*>(career);
            int location = cBELibrary::locationDB[cBELibrary::raceDB.iLocationIdx].locationID;
            int gameMode = cBELibrary::raceDB.cGameMode;
            int gameEvent = cBELibrary::raceDB.cGameEvent;
            if (location == kLOCATION_DEBUG) {
                location = 0;
            }
            tRiderBest* bests = &career->mCareerBests;
            int first = 0;
            if (!riderStat || gameEvent == kGAMEEVENT_FREERIDE) {
                first = 8;
            }
            for (int i = first; i < 10; i++) {
                tBECareerBest* best = &bests->Best[i];
                switch (i) {
                case 0: {
                    int value = riderStat->NumFrags;
                    if (value >= best->Value) {
                        best->Value = value;
                        best->Location = location;
                        processHighlight(profile, kKOHighlight, value);
                    }
                    break;
                }
                case 1: {
                    int value = riderStat->NumUberTricks;
                    if (value >= best->Value) {
                        best->Value = value;
                        best->Location = location;
                    }
                    break;
                }
                case 2: {
                    int value = riderStat->NumSuperUberTricks;
                    if (value >= best->Value) {
                        best->Value = value;
                        best->Location = location;
                        processHighlight(profile, kSuperUberHighlight, value);
                    }
                    break;
                }
                case 3: {
                    int value = riderStat->NumUberGrindTricks;
                    if (value >= best->Value) {
                        best->Value = value;
                        best->Location = location;
                        processHighlight(profile, kUberGrindHighlight, value);
                    }
                    break;
                }
                case 4: {
                    int value = riderStat->LongestCombo;
                    if (value >= best->Value) {
                        best->Value = value;
                        best->Location = location;
                        processHighlight(profile, kComboHighlight, value);
                    }
                    break;
                }
                case 5: {
                    int value = static_cast<int>(riderStat->BiggestHandplantTime + 0.5f);
                    if (value >= best->Value) {
                        best->Value = value;
                        best->Location = location;
                        processHighlight(profile, kHandplantHighlight, value);
                    }
                    break;
                }
                case 6: {
                    int value = static_cast<int>(riderStat->BiggestRailDist + 0.5f);
                    if (value >= best->Value) {
                        best->Value = value;
                        best->Location = location;
                        processHighlight(profile, kRailHighlight, value);
                    }
                    break;
                }
                case 7: {
                    int value = static_cast<int>(riderStat->BiggestAirTime + 0.5f);
                    if (value >= best->Value) {
                        best->Value = value;
                        best->Location = location;
                        processHighlight(profile, kAirtimeHighlight, value);
                    }
                    break;
                }
                case 8:
                    if (iTime > 0 && gameEvent == kGAMEEVENT_RACE && (best->Value == 0 || best->Value >= iTime)) {
                        best->Value = iTime;
                        best->Location = location;
                    }
                    break;
                case 9:
                    if (iScore > 0 && ((gameEvent >= kGAMEEVENT_SLOPESTYLE && gameEvent <= kGAMEEVENT_BIGAIR) || gameMode == kGAMEMODE_PNTSCHALLENGE) &&
                        iScore >= best->Value) {
                        best->Value = iScore;
                        best->Location = location;
                        processHighlight(profile, kPointHighlight, iScore / 100);
                    }
                    break;
                }
            }
            if (riderStat && riderStat->LongestCombo >= bests->LongestCombo) {
                bests->LongestCombo = riderStat->LongestCombo;
            }
        }
    }
}
#endif

INCLUDE_ASM("be/beintscore", isEligibleForHighScore__17cBEScoreInterfacei);
#ifdef SKIP_ASM
bool cBEScoreInterface::isEligibleForHighScore(int rider)
{
    if (rider >= 2 || cBERules::hasModifiedRules(0)) {
        return false;
    }
    cBE::getBE()->getInterface(kInt_Newrace); // the result isn't used
    if (cBENewRaceInterface::newRace.iNumberHumans >= 2) {
        return !cBERules::hasModifiedRules(0);
    }
    return true;
}
#endif

INCLUDE_ASM("be/beintscore", getNumberOfWinsOnTrack__17cBEScoreInterfacei13eBELocationID12eBEGameEvent);
#ifdef SKIP_ASM
int cBEScoreInterface::getNumberOfWinsOnTrack(int player, eBELocationID location, eBEGameEvent gameEvent)
{
    if (cBELibrary::raceDB.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
        int profileIndex = cBELibrary::getProfileIndex(player);
        if (static_cast<unsigned int>(profileIndex) < 3) {
            cBECharProfileDB* profile = reinterpret_cast<cBECharProfileDB*>(
                &cBELibrary::getCareer(profileIndex, cBELibrary::getCharacterID(player)));
            tBETrackScore* stats = profile->getScoreStats(location, gameEvent);
            if (stats) {
                return stats->iNumGoldOrPlat;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintscore", getBestMedalOnTrack__17cBEScoreInterfacei13eBELocationID12eBEGameEvent);
#ifdef SKIP_ASM
int cBEScoreInterface::getBestMedalOnTrack(int iRider, eBELocationID iLocation, eBEGameEvent iEvent)
{
    if (cBELibrary::raceDB.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
        int profileIndex = cBELibrary::getProfileIndex(iRider);
        if (static_cast<unsigned int>(profileIndex) < 3) {
            cBECharProfileDB* profile = reinterpret_cast<cBECharProfileDB*>(
                &cBELibrary::getCareer(profileIndex, cBELibrary::getCharacterID(iRider)));
            tBETrackScore* stats = profile->getScoreStats(iLocation, iEvent);
            if (stats) {
                return stats->BestMedal;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintscore", setBestMedalOnTrack__17cBEScoreInterfacei13eBELocationID12eBEGameEventi);
#ifdef SKIP_ASM
// Stores a medal in the rider's character's record for an event at a location; nothing when the race is on a game
// path or the rider's profile is 3 or more (devvy: setBestMedalOnTrack).
void cBEScoreInterface::setBestMedalOnTrack(int rider, eBELocationID location, eBEGameEvent gameEvent, int medal)
{
    if (cBELibrary::raceDB.cGamePath != kGAMEPATH_WORLDCIRCUIT) {
        return;
    }
    int profile = cBELibrary::getProfileIndex(rider);
    if ((unsigned int)profile >= 3) {
        return;
    }
    int character = cBELibrary::getCharacterID(rider);
    reinterpret_cast<cBECharProfileDB*>(&cBELibrary::getCareer(profile, character))->updateMedalStats(location, gameEvent, medal);
}
#endif
