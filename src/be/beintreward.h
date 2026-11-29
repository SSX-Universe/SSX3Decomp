#ifndef BE_BEINTREWARD_H
#define BE_BEINTREWARD_H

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
    void clear();

    // clear() zeroes all of it (the PSP's tUserAwardsData).
    /* 0x000 */ char Unknown000[0x4];
    /* 0x004 */ short iCharBoltID; // -1 when cleared
    /* 0x006 */ char Unknown006[0x16E];
};

// The user awards, and the next medal levels worked out from them (see docs/unnamed_symbols.md).
extern cBEUserAwards D_004C3EF0;
extern int D_004A1260;
extern int D_00440F48[3];
extern int D_00440F58[3];
// [peak][eBEMedalID] big challenge counts needed for each medal.
extern int D_0045B018[][4];

// The reward queries and purchases. Only the members used by decompiled code are declared.
class cBERewardInterface : public cBEInterface {
public:
    static cBERewardDB* getDB();
    static void loadRewards();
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
    // Unnamed (see docs/unnamed_symbols.md).
    void func_00159B08(int rider, int peak);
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
    void func_001597B0(int aiIndex, int cash); // see docs/unnamed_symbols.md
    void awardUserCollectible(int aiIndex, int collectible) const;
};

#endif /* BE_BEINTREWARD_H */
