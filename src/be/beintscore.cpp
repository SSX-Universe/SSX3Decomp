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
    if (cBELibrary::raceDB.cGamePath == 0 && profile < 2)
    {
        processRiderBest(iRider, riderStat, -1, -1);
    }
}
#endif

INCLUDE_ASM("be/beintscore", processEventRiderStats__17cBEScoreInterfaceiPC11tRiderStatsUi);

INCLUDE_ASM("be/beintscore", processRiderRanking__17cBEScoreInterfaceiiUi);

INCLUDE_ASM("be/beintscore", func_001550E8__17cBEScoreInterfaceiii);
#ifdef SKIP_ASM
int cBEScoreInterface::func_001550E8(int index, int location, int gameEvent)
{
    tBEHighScore* table = cBELibrary::func_0014AB20(location, gameEvent);
    if (table != 0) {
        return table[index].uiHighScore;
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintscore", func_00155130__17cBEScoreInterfacei);
#ifdef SKIP_ASM
int cBEScoreInterface::func_00155130(int index)
{
    cBE::getBE()->getInterface(kInt_Newrace); // the result isn't used
    tBEHighScore* table = cBELibrary::func_0014AB20(cBELibrary::raceDB.iLocationIdx, cBENewRaceInterface::newRace.cGameEvent);
    if (table != 0) {
        return table[index].uiHighScore;
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintscore", func_00155190__17cBEScoreInterfacei);
#ifdef SKIP_ASM
const char* cBEScoreInterface::func_00155190(int index)
{
    cBE::getBE()->getInterface(kInt_Newrace); // the result isn't used
    tBEHighScore* table = cBELibrary::func_0014AB20(cBELibrary::raceDB.iLocationIdx, cBENewRaceInterface::newRace.cGameEvent);
    return table != 0 ? D_00530990[table[index].cCharacter].Name : D_004A1244;
}
#endif

INCLUDE_ASM("be/beintscore", func_00155208__17cBEScoreInterfacei);
#ifdef SKIP_ASM
const char* cBEScoreInterface::func_00155208(int index)
{
    cBE::getBE()->getInterface(kInt_Newrace); // the result isn't used
    tBEHighScore* table = cBELibrary::func_0014AB20(cBELibrary::raceDB.iLocationIdx, cBENewRaceInterface::newRace.cGameEvent);
    if (table != 0) {
        return table[index].strUserName;
    }
    return D_004A1244;
}
#endif

INCLUDE_ASM("be/beintscore", func_00155270__17cBEScoreInterfacei);
#ifdef SKIP_ASM
tLastEventRiderStats* cBEScoreInterface::func_00155270(int rider)
{
    return &LastEventStats[rider];
}
#endif

INCLUDE_ASM("be/beintscore", func_00155288);

INCLUDE_ASM("be/beintscore", getCurrentHighlightLevel__17cBEScoreInterfacei);
#ifdef SKIP_ASM
// The level reached in one career highlight (0-7) by the character of rider 0.
int cBEScoreInterface::getCurrentHighlightLevel(int highlight)
{
    int characterID = cBELibrary::getCharacterID(0);
    return cBELibrary::profileLib[0][characterID].mCareerHighlights[highlight];
}
#endif

INCLUDE_ASM("be/beintscore", func_001552F8__17cBEScoreInterfaceii);
#ifdef SKIP_ASM
// Whether second beats first (is lower). With no second it never does; with no first it always does.
int cBEScoreInterface::func_001552F8(int first, int second)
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
int cBEScoreInterface::convertRankToMedal(int rank)
{
    switch (rank) {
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
extern short D_00440ED0[kMaxChallenges][3];

// Raises the highlight's level to the number of thresholds the value has reached, if that's higher.
void cBEScoreInterface::processHighlight(cBECharProfileDB* profile, eBEChallengeType type, int value)
{
    int current = profile->mCareerHighlights[type];
    int level = 0;
    for (int i = 2; i >= 0; i--) {
        if (value >= D_00440ED0[type][i]) {
            level = i + 1;
            break;
        }
    }
    if (current < level) {
        profile->mCareerHighlights[type] = level;
    }
}
#endif

INCLUDE_ASM("be/beintscore", processRiderBest__17cBEScoreInterfaceiPC11tRiderStatsii);

INCLUDE_ASM("be/beintscore", isEligibleForHighScore__17cBEScoreInterfacei);
#ifdef SKIP_ASM
bool cBEScoreInterface::isEligibleForHighScore(int rider)
{
    if (rider >= 2 || cBERules::func_0014F810(0)) {
        return false;
    }
    cBE::getBE()->getInterface(kInt_Newrace); // the result isn't used
    if (cBENewRaceInterface::newRace.iNumberHumans >= 2) {
        return !cBERules::func_0014F810(0);
    }
    return true;
}
#endif

INCLUDE_ASM("be/beintscore", getNumberOfWinsOnTrack__17cBEScoreInterfacei13eBELocationID12eBEGameEvent);
#ifdef SKIP_ASM
int cBEScoreInterface::getNumberOfWinsOnTrack(int player, eBELocationID location, eBEGameEvent gameEvent)
{
    if (cBELibrary::raceDB.cGamePath == 0) {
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
int cBEScoreInterface::getBestMedalOnTrack(int player, eBELocationID location, eBEGameEvent gameEvent)
{
    if (cBELibrary::raceDB.cGamePath == 0) {
        int profileIndex = cBELibrary::getProfileIndex(player);
        if (static_cast<unsigned int>(profileIndex) < 3) {
            cBECharProfileDB* profile = reinterpret_cast<cBECharProfileDB*>(
                &cBELibrary::getCareer(profileIndex, cBELibrary::getCharacterID(player)));
            tBETrackScore* stats = profile->getScoreStats(location, gameEvent);
            if (stats) {
                return stats->BestMedal;
            }
        }
    }
    return -1;
}
#endif
