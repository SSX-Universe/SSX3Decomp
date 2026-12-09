#ifndef BE_BEINTREWARD_H
#define BE_BEINTREWARD_H

#pragma interface

#include "common.h"
#include "be/beintplayer.h"
#include "be/bedbreward.h"
#include "be/be.h"

// One event that counts towards a peak trophy (see docs/unnamed_symbols.md). No source name.
struct tUnknownTrophyEvent {
    /* 0x0 */ signed char Track; // negative ends the list
    /* 0x1 */ signed char Kind;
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
    void setBit(int bit, unsigned char* bits) const;
    bool isBitSet(int bit, const unsigned char* bits) const;
    int getTotalNumAwards() const;
    int getNumAwards(int group, int kind) const;
    void setAward(int award, int kind, int value); // notes one thing an award gave
    unsigned char* getAwardBits(int index) const; // the bit set of an award kind
};

// Popups for new awards, in files not identified yet (see docs/unnamed_symbols.md).
void func_001E1C10(int peak);
void func_001E1DD0(int peak, int gameEvent, int unknown);
void func_001E2370(int peak);
void func_001E2428(int peak);
void func_001E2518();
void func_001E2578();
void func_001E38B8(int profile);

// The user awards, and the next medal levels worked out from them (see docs/unnamed_symbols.md).
extern int gNextEarningsLimit;
extern int gNextCollectiblesLimit[3];
extern int gNextBigChallengesLimit[3];
// [peak][eBEMedalID] big challenge counts needed for each medal.
extern int gBigChallengesMedalLevel[][4];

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
    int getTotalNumRewards(int kind) const;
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
    bool func_00157EA0(int profile, int character, int song) const; // tests the 0xF78 play-list bits
    bool isCheatCharOwned(int profile, int character, int cheatChar) const;
    int buyReward(int profile, int character, int kind, int index, bool charge) const;
    int buyVideo(int profile, int character, int video, bool charge) const;
    unsigned long getOwnedSongList(int profile, int character) const;
    unsigned long getPlayList(int profile, int character) const;
    int getNumOwnedSongs(int profile, int character) const;
    int getEarningsTarget(int level);
    int getChallengesMedalTarget(int location, eBEMedalID medal);
    int getCollectibleMedalTarget(int location, eBEMedalID medal);
    static cBERewardInterface* getThis();
    virtual void submit();
    virtual void discard();

    static cBERewardInterface* instance;

    /* 0x10 */ unsigned int mLastEventCashReward;
    /* 0x14 */ eBEMedalID mLastEventMedal; // size 0x18 (getThis allocates that much)
    // Picks a random bolt-on of one category (0-2), or one flagged 0x800, among those the career doesn't
    // have yet; -1 when there is none. See docs/unnamed_symbols.md.
    int func_00156C70(int profile, int character, int category) const;
    int func_00156EE0(int profile, int character) const;
    // A random reward of one kind that isn't owned yet, or -1.
    int getRandomLockedRewardIndex(int profile, int character, int kind) const;
    // Unlocks peak 2 or 3 (3 unlocks both), noting it under the award.
    void awardUserPeakPass(int profile, int character, int award, eBEPeakID peak) const;
    void calculateUserTrackMedalRewards(int profile, int character, eBEGameEvent gameEvent, eBELocationID location,
                                        eBEMedalID medal) const;
    // Which of a peak's trophies the event counts towards.
    eBETrophyID getTrackTrophyID(eBEGameEvent gameEvent, eBELocationID location) const;
    void awardUserBigChallenge(int aiIndex, int peak) const;
    // -1 when there is no medal.
    int getTrackMedal(int rider, int character, int gameEvent, int location) const;
    int getNumOwnedRewards(int profile, int character, int kind) const;
    int getNumOwnedPosters(int profile, int character) const;
    bool isPeakCompleted(int profile, int character, int peak) const;
    bool isPeakConquered(int profile, int character, int peak) const;
    int getCollectiblesMedal(int profile, int character, int peak) const;
    int getBigChallengesMedal(int profile, int character, int peak) const;
    int getEarningsMedal(int profile, int character, int peak) const;
    // Unnamed (see docs/unnamed_symbols.md): the medal won in one event.
    bool isBetterMedal(eBEMedalID medal, eBEMedalID other) const;
    bool isMountainConquered(int profile, int character) const;
    bool isTrophyOwned(int profile, int character, int peak, int trophy) const;
    bool isMountainCompleted(int profile, int character) const;
    int getNumOwnedTradingCards(int profile, int character) const;
    int getNumOwnedConceptArts(int profile, int character) const;
    int getNumOwnedToys(int profile, int character) const;
    int getNumOwnedVideos(int profile, int character) const;
    void markRewardOwned(int index, char* pOwnedBits) const;
    int countOwnedRewards(int count, const char* pOwnedBits) const;
    int getNumOwnedCheatChars(int profile, int character) const;
    void clearUserAwards() const;
    // The first level (0-2) with no medal yet, from that kind's level table.
    int calculateNextEarningsLevel(int profile, int character) const;
    int calculateNextCollectiblesLevel(int profile, int character, int peak) const;
    int calculateNextBigChallengesLevel(int profile, int character, int peak) const;
    // Marks the song bought, charging for it if charge is set; returns the money left.
    int buySong(int profile, int character, int song, bool charge) const;
    int getTotalNumPosters() const;
    int getTotalNumTradingCards() const;
    int getTotalNumConceptArts() const;
    int getTotalNumToys() const;
    // Marks the toy owned, charging for it if charge is set; returns the money left. Owning every toy also
    // gives cheat character 19.
    int buyToy(int profile, int character, int toy, bool charge) const;
    // Marks the concept art owned, charging for it if charge is set; returns the money left. Owning all of
    // them also gives cheat character 22.
    int buyConceptArt(int profile, int character, int art, bool charge) const;
    // Marks the trading card owned, charging for it if charge is set; returns the money left. Owning every
    // card also gives cheat character 17.
    int buyTradingCard(int profile, int character, int card, bool charge) const;
    int buyCheatChar(int profile, int character, int cheatChar, bool charge) const;
    // Marks the poster owned, charging for it if charge is set; returns the money left. Owning every poster
    // also gives cheat character 20.
    int buyPoster(int profile, int character, int poster, bool charge) const;
    int getRadioMode(int profile, int character) const;
    int getNumSongsInPlayList(int profile, int character) const;
    void awardUserCollectible(int aiIndex, int collectible) const;
    void setRadioMode(int profile, int character, int mode) const;
    void setOwnedSongList(int profile, int character, unsigned long songs) const;
    void setPlayList(int profile, int character, unsigned long songs) const;
    int calculateCollectibleMedal(int peak, int count) const;
    int calculateBigChallengeMedal(int peak, int count) const;
    int calculateEarningMedal(int peak, unsigned int earned) const;
    unsigned int getTrackHighScore(int profile, int character, int gameEvent, int location) const;
    const cBEUserAwards* getUserAwards() const;
    int getTotalNumUserAwards() const;
    unsigned int getAwardedCash() const;
    bool isAwardReceived(int profile, int character, int award) const;
    bool isBitSet(int bit, const unsigned char* bits) const;
    void setBit(int bit, unsigned char* bits) const;
    eBEPeakID getTrackPeakID(int location) const;
    void awardUserCash(int aiIndex, unsigned int cash) const;
    void awardUser(int aiIndex, int award) const;
    void awardUserCash(int profile, int character, unsigned int cash) const;
    void awardUser(int profile, int character, int award) const;
    int getAwardTrophyCategory(int profile, int character, eBEPeakID peak, eBETrophyID trophy) const;
    void awardUserTrophy(int profile, int character, eBEPeakID peak, eBETrophyID trophy) const;
};


// Out-of-line copies in inline/beintreward_15BB00 (#pragma implementation).

inline void cBERewardInterface::submit()
{
}

inline void cBERewardInterface::discard()
{
}

#endif /* BE_BEINTREWARD_H */
