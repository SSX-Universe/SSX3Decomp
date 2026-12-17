#ifndef BE_BEINTSCORE_H
#define BE_BEINTSCORE_H

#pragma interface

#include "common.h"
#include "be/beintplayer.h"
#include "ai/ridermetrix.h"

class cReplayFramePtr;
// The name used when there is no high score table (see docs/unnamed_symbols.md).
extern char* kpEmptyScoreName;
class cBECharProfileDB;
struct tRiderBest;

// The career message checks run after an event (unnamed; see docs/unnamed_symbols.md).
void postRankMessage(int gameEvent, int location, int rank);
void postFlaggedPeakMessages();
void postRivalMessages();

// The categories of career highlight (PSP values).
enum eBEChallengeType {
    kRailHighlight = 0,
    kHandplantHighlight = 1,
    kAirtimeHighlight = 2,
    kKOHighlight = 3,
    kUberGrindHighlight = 4,
    kSuperUberHighlight = 5,
    kPointHighlight = 6,
    kComboHighlight = 7,
    kMaxChallenges = 8,
};

// A rider's result in the last event. Size 0xB0 on PS2 (0xB4 on PSP).
struct tLastEventRiderStats {
    /* 0x00 */ tRiderStats ridingStats;
    /* 0xAC */ int rank;
};

// The back end's view of the current score. Retail vtable _vt$17cBEScoreInterface.
// Only what decompiled code uses is declared.
class cBEScoreInterface : public cBEInterface {
public:
    cBEScoreInterface();
    static cBEScoreInterface* getThis();
    virtual void submit();
    virtual void discard();
    static void processRiderStats(int iRider, const tRiderStats* riderStat);
    // iScore and iTime are -1 when the event doesn't have one.
    static void processRiderBest(int iRider, const tRiderStats* riderStat, int iScore, int iTime);
    virtual void writeToReplayFrame(cReplayFramePtr* data);
    virtual void readFromReplayFrame(cReplayFramePtr* data);
    int getCurrentHighlightLevel(int Highlight);
    // PSP names, in the PSP declaration order (the constness of the first two is a guess).
    bool isNewPersonalHighScore();
    bool isNewTrackHighScore(); // a rider's mNewTrackHighScoreIndex is -1 when there is none
    int GetRiderNewTrackHighScoreIndex(int iProfileIndex) const; // PSP name
    void processEventRiderStats(int iRider, const tRiderStats* pRiderStats, unsigned int uiPoints);
    void processRiderRanking(int iRider, int iRanking, unsigned int uiPoints);
    int convertRankToMedal(int Rank);
    tLastEventRiderStats* getPlayerLastCompletedEventStats(int rider);
    // The career bests of a character in a profile (the PSP getPlayerBestStats, by its call from setupRidersBest;
    // kept unnamed, see docs/unnamed_symbols.md). Ignores this.
    tRiderBest* getPlayerBestStats(int profile, int character);
    int isBetterMedal(int first, int second); // -1 is "none" for either
    // The best medal the player has on a track (0-2 medals, 3 none).
    int getBestMedalOnTrack(int iRider, eBELocationID iLocation, eBEGameEvent iEvent);
    static void processHighlight(cBECharProfileDB* profile, eBEChallengeType type, int value);
    bool isEligibleForHighScore(int rider);
    // How many golds or platinums the player's character has in an event.
    int getNumberOfWinsOnTrack(int player, eBELocationID location, eBEGameEvent gameEvent);

    static cBEScoreInterface* instance;

    /* 0x010 */ bool bNewHighScore[2];
    /* 0x018 */ int mNewTrackHighScoreIndex[2];
    /* 0x020 */ tLastEventRiderStats LastEventStats[2]; // PSP has 4
    /* 0x180 */ char Unknown180[0xB0]; // getThis allocates 0x230; discard() clears only two LastEventStats
    static void purgeInterface();
    static void setScoreActive(bool value);
    int getHighScore(int index, int location, int gameEvent); // descriptive name
    int getCurrentHighScore(int index); // descriptive name
    const char* getCurrentHighScoreCharName(int index); // descriptive name
    const char* getCurrentHighScoreUserName(int index); // descriptive name
    // Stores a medal in the rider's character's record for an event at a location (devvy: setBestMedalOnTrack).
    void setBestMedalOnTrack(int rider, eBELocationID location, eBEGameEvent gameEvent, int medal);
};


// Out-of-line copies in inline/beintscore_15C738 (#pragma implementation).

inline void cBEScoreInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}


inline void cBEScoreInterface::setScoreActive(bool value)
{
    instance->bIsActive = value;
}


inline bool cBEScoreInterface::isNewPersonalHighScore()
{
    return bNewHighScore[0] || bNewHighScore[1];
}

inline bool cBEScoreInterface::isNewTrackHighScore()
{
    return mNewTrackHighScoreIndex[0] >= 0 || mNewTrackHighScoreIndex[1] >= 0;
}

inline int cBEScoreInterface::GetRiderNewTrackHighScoreIndex(int iProfileIndex) const
{
    return mNewTrackHighScoreIndex[iProfileIndex];
}

#endif /* BE_BEINTSCORE_H */
