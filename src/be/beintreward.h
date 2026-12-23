#ifndef BE_BEINTREWARD_H
#define BE_BEINTREWARD_H

#pragma interface

#include "common.h"
#include "be/beintplayer.h"
#include "be/bedbreward.h"
#include "be/be.h"

// One event that counts towards a peak trophy: a game event at a location (PSP name and members; the element of
// gMedalsInfo).
struct tEventLocationInfo {
    /* 0x0 */ signed char mGameEvent; // negative ends the list
    /* 0x1 */ signed char mLocationID;
};

// The awards a rider has won (PSP name). Only what decompiled code uses is declared.
class cBEUserAwards {
public:
    cBEUserAwards();
    void clear();

    // clear() zeroes all of it (the PSP's tUserAwardsData).
    /* 0x000 */ unsigned int mCash;
    /* 0x004 */ short iCharBoltID; // -1 when cleared
    /* 0x006 */ signed char mAwards[32][10];
    /* 0x146 */ unsigned char bTrophies[1];
    /* 0x147 */ unsigned char bPosters[6];
    /* 0x14D */ unsigned char bTradingCards[15];
    /* 0x15C */ unsigned char bConceptArts[13];
    /* 0x169 */ unsigned char bToys[4];
    /* 0x16D */ unsigned char bCheatChars[3];
    /* 0x170 */ unsigned char bPeakPasses[1];
    /* 0x174 */ unsigned char* mpAwardBits[10]; // by award kind; past what clear() zeroes
    int coutBits(int count, const unsigned char* bits) const;
    void setBit(int bitIndex, unsigned char* pBitsArray) const;
    bool isBitSet(int bitIndex, const unsigned char* pBitsArray) const;
    int getTotalNumAwards() const;
    int getNumAwards(int awardCategory, int rewardType) const;
    void setAward(int awardCategory, int rewardType, int index); // notes one thing an award gave
    unsigned char* getAwardBits(int rewardType) const; // the bit set of an award kind
};

// Popups for new awards, in files not identified yet (see docs/unnamed_symbols.md).
void postPeakForeshadowMessage(int peak);
void flagPeakEventMessage(int peak, int gameEvent, int unknown);
void setPeakForeshadowFlags(int peak);
void postPeakCompleteMessage(int peak);
void postAwardMessage3C();
void postAwardMessage38();
void postPeakTrophyMessages(int profile);

// The user awards, and the next medal levels worked out from them (see docs/unnamed_symbols.md).
extern int gNextEarningsLimit;
extern int gNextCollectiblesLimit[3];
extern int gNextBigChallengesLimit[3];
// [peak][eBEMedalID] big challenge counts needed for each medal.
extern const int gCollectiblesMedalLevel[][4];
extern const int gBigChallengesMedalLevel[][4];
extern const int gEarningsMedalLevel[];
// [peak][trophy] the events that count towards a trophy (mGameEvent and mLocationID).
extern const tEventLocationInfo gMedalsInfo[3][4][5];

// The reward queries and purchases. Only the members used by decompiled code are declared.
class cBERewardInterface : public cBEInterface {
public:
    cBERewardInterface() : cBEInterface(kNoInit) {}
    static cBERewardDB* getDB();
    void loadRewards(); // not static: retail callers pass the object (cFEStateRewardsRoom, cFEStateRewardGalleryBase::loadRewards)
    bool isRewardsLoaded() const;
    const tTrophyInfo* getTrophy(int peak, int trophy) const;
    const tMedalInfo* getMedal(int trophy, int medal) const;
    const tPeakPassInfo* getPeakPass(int peak, int pass) const;
    const tTrophyInfo* getTrophies() const;
    const tMedalInfo* getMedals() const;
    const tPeakPassInfo* getPeakPasses() const;
    const tPosterInfo* getPosters() const;
    const tTradingCardInfo* getTradingCards() const;
    const tConceptArtInfo* getConceptArts() const;
    const tToyInfo* getToys() const;
    const tVideoInfo* getVideos() const;
    // The reward kinds are listed at getNumOwnedRewards.
    int getTotalNumRewards(int rewardType) const;
    int getTotalNumVideos() const;
    int getTotalNumSongs() const;
    int getTotalNumCheatChars() const;
    bool isRewardOwned(int index, const char* pOwnedBits) const;
    bool isRewardOwned(int profile, int character, int kind, int index) const;
    bool isPeakLocked(int rider, int peak) const;
    bool isPeakLocked(int profile, int character, int peak) const;
    bool isPosterOwned(int profile, int character, int index) const;
    bool isTradingCardOwned(int profile, int character, int index) const;
    bool isConceptArtOwned(int profile, int character, int index) const;
    bool isToyOwned(int profile, int character, int index) const;
    bool isVideoOwned(int profile, int character, int index) const;
    bool isSongInPlayList(int profile, int character, int song) const; // tests the 0xF78 play-list bits
    bool isCheatCharOwned(int profile, int character, int cheatChar) const;
    int buyReward(int profile, int character, int kind, int index, bool charge) const;
    int buyVideo(int profile, int character, int video, bool charge) const;
    unsigned long getOwnedSongList(int iProfileIndex, int iCharacterID) const;
    unsigned long getPlayList(int iProfileIndex, int iCharacterID) const;
    int getNumOwnedSongs(int profile, int character) const;
    int getEarningsTarget(int peakID);
    int getChallengesMedalTarget(int peakID, eBEMedalID medal);
    int getCollectibleMedalTarget(int peakID, eBEMedalID medal);
    static cBERewardInterface* getThis();

    static cBERewardInterface* instance;

    /* 0x10 */ unsigned int mLastEventCashReward;
    /* 0x14 */ eBEMedalID mLastEventMedal; // size 0x18 (getThis allocates that much)
    // Picks a random bolt-on of one category (0-2), or one flagged 0x800, among those the career doesn't
    // have yet; -1 when there is none. See docs/unnamed_symbols.md.
    int pickUnownedBolt(int profile, int character, int category) const;
    int getNumUnownedBolts(int profile, int character) const; // descriptive name
    // A random reward of one kind that isn't owned yet, or -1.
    int getRandomLockedRewardIndex(int iProfileIndex, int iCharacterID, int rewardType) const;
    // Unlocks peak 2 or 3 (3 unlocks both), noting it under the award.
    void awardUserPeakPass(int iProfileIndex, int iCharacterID, int awardCategory, eBEPeakID peakID) const;
    void calculateUserTrackMedalRewards(int profile, int character, eBEGameEvent gameEvent, eBELocationID location,
                                        eBEMedalID medal) const;
    // Which of a peak's trophies the event counts towards.
    eBETrophyID getTrackTrophyID(eBEGameEvent gameEvent, eBELocationID location) const;
    void awardUserBigChallenge(int iRider, int peakID) const;
    // -1 when there is no medal.
    int getTrackMedal(int iProfileIndex, int iCharacterID, int eventID, int location) const;
    int getNumOwnedRewards(int iProfileIndex, int iCharacterID, int rewardType) const;
    int getNumOwnedPosters(int iProfileIndex, int iCharacterID) const;
    bool isPeakCompleted(int iProfileIndex, int iCharacterID, int peakID) const;
    bool isPeakConquered(int iProfileIndex, int iCharacterID, int peakID) const;
    int getCollectiblesMedal(int iProfileIndex, int iCharacterID, int peakID) const;
    int getBigChallengesMedal(int iProfileIndex, int iCharacterID, int peakID) const;
    int getEarningsMedal(int iProfileIndex, int iCharacterID, int peakID) const;
    // Unnamed (see docs/unnamed_symbols.md): the medal won in one event.
    bool isBetterMedal(eBEMedalID oldMedal, eBEMedalID newMedal) const;
    bool isMountainConquered(int iProfileIndex, int iCharacterID) const;
    bool isTrophyOwned(int iProfileIndex, int iCharacterID, int peakID, int trophyID) const;
    bool isMountainCompleted(int iProfileIndex, int iCharacterID) const;
    int getNumOwnedTradingCards(int iProfileIndex, int iCharacterID) const;
    int getNumOwnedConceptArts(int iProfileIndex, int iCharacterID) const;
    int getNumOwnedToys(int iProfileIndex, int iCharacterID) const;
    int getNumOwnedVideos(int iProfileIndex, int iCharacterID) const;
    void markRewardOwned(int rewardIndex, char* flags) const;
    int countOwnedRewards(int nRewards, const char* flags) const;
    int getNumOwnedCheatChars(int iProfileIndex, int iCharacterID) const;
    void clearUserAwards() const;
    // The first level (0-2) with no medal yet, from that kind's level table.
    int calculateNextEarningsLevel(int iProfileIndex, int iCharacterID) const;
    int calculateNextCollectiblesLevel(int iProfileIndex, int iCharacterID, int peakID) const;
    int calculateNextBigChallengesLevel(int iProfileIndex, int iCharacterID, int peakID) const;
    // Marks the song bought, charging for it if charge is set; returns the money left.
    int buySong(int iProfileIndex, int iCharacterID, int songIndex, bool payForIt) const;
    int getTotalNumPosters() const;
    int getTotalNumTradingCards() const;
    int getTotalNumConceptArts() const;
    int getTotalNumToys() const;
    // Marks the toy owned, charging for it if charge is set; returns the money left. Owning every toy also
    // gives cheat character 19.
    int buyToy(int iProfileIndex, int iCharacterID, int rewardIndex, bool payForIt) const;
    // Marks the concept art owned, charging for it if charge is set; returns the money left. Owning all of
    // them also gives cheat character 22.
    int buyConceptArt(int iProfileIndex, int iCharacterID, int rewardIndex, bool payForIt) const;
    // Marks the trading card owned, charging for it if charge is set; returns the money left. Owning every
    // card also gives cheat character 17.
    int buyTradingCard(int iProfileIndex, int iCharacterID, int rewardIndex, bool payForIt) const;
    int buyCheatChar(int iProfileIndex, int iCharacterID, int cheatCharID, bool payForIt) const;
    // Marks the poster owned, charging for it if charge is set; returns the money left. Owning every poster
    // also gives cheat character 20.
    int buyPoster(int iProfileIndex, int iCharacterID, int rewardIndex, bool payForIt) const;
    int getRadioMode(int iProfileIndex, int iCharacterID) const;
    int getNumSongsInPlayList(int iProfileIndex, int iCharacterID) const;
    void awardUserCollectible(int iRider, int peakID) const;
    void setRadioMode(int iProfileIndex, int iCharacterID, int radioMode) const;
    void setOwnedSongList(int iProfileIndex, int iCharacterID, unsigned long iOwnedSongList) const;
    void setPlayList(int iProfileIndex, int iCharacterID, unsigned long iPlayList) const;
    int calculateCollectibleMedal(int peak, int count) const;
    int calculateBigChallengeMedal(int peak, int count) const;
    int calculateEarningMedal(int peak, unsigned int earned) const;
    unsigned int getTrackHighScore(int profile, int character, int gameEvent, int location) const;
    const cBEUserAwards* getUserAwards() const;
    int getTotalNumUserAwards() const;
    unsigned int getAwardedCash() const;
    bool isAwardReceived(int iProfileIndex, int iCharacterID, int awardCategory) const;
    bool isBitSet(int bitIndex, const unsigned char* pBitsArray) const;
    void setBit(int bitIndex, unsigned char* pBitsArray) const;
    eBEPeakID getTrackPeakID(int location) const;
    void awardUserCash(int iRider, unsigned int cash) const;
    void awardUser(int aiIndex, int award) const;
    void awardUserCash(int iProfileIndex, int iCharacterID, unsigned int cash) const;
    void awardUser(int iProfileIndex, int iCharacterID, int awardCategory) const;
    int getAwardTrophyCategory(int iProfileIndex, int iCharacterID, eBEPeakID peakID, eBETrophyID trophyID) const;
    void awardUserTrophy(int iProfileIndex, int iCharacterID, eBEPeakID peakID, eBETrophyID trophyID) const;
};

#endif /* BE_BEINTREWARD_H */
