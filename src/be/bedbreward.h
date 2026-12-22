#ifndef BE_BEDBREWARD_H
#define BE_BEDBREWARD_H

#include "common.h"

// The trophy, medal and peak pass pictures (PSP layouts).
struct tTrophyInfo {
    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
    /* 0x8 */ char* mpIconName;
};

struct tMedalInfo {
    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
    /* 0x8 */ char* mpIconName;
};

struct tPeakPassInfo {
    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
};

// One unlockable poster (PSP layout). Size 0x10.
struct tPosterInfo {
    // Costs are stored in tens.
    int getCost() const
    {
        int cost = mCost;
        if (cost > 0) {
            cost *= 10;
        }
        return cost;
    }

    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
    /* 0x8 */ char* mpIconName;
    /* 0xC */ short mCost;
    /* 0xE */ char mStoreNum;
    /* 0xF */ char _mPad;
};

// The other unlockable pictures (PSP layouts, the same as tPosterInfo). Size 0x10 each.
struct tTradingCardInfo {
    // Costs are stored in tens.
    int getCost() const
    {
        int cost = mCost;
        if (cost > 0) {
            cost *= 10;
        }
        return cost;
    }

    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
    /* 0x8 */ char* mpIconName;
    /* 0xC */ short mCost;
    /* 0xE */ char mStoreNum;
    /* 0xF */ char _mPad;
};

struct tConceptArtInfo {
    // Costs are stored in tens.
    int getCost() const
    {
        int cost = mCost;
        if (cost > 0) {
            cost *= 10;
        }
        return cost;
    }

    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
    /* 0x8 */ char* mpIconName;
    /* 0xC */ short mCost;
    /* 0xE */ char mStoreNum;
    /* 0xF */ char _mPad;
};

struct tToyInfo {
    // Costs are stored in tens.
    int getCost() const
    {
        int cost = mCost;
        if (cost > 0) {
            cost *= 10;
        }
        return cost;
    }

    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
    /* 0x8 */ char* mpIconName;
    /* 0xC */ short mCost;
    /* 0xE */ char mStoreNum;
    /* 0xF */ char _mPad;
};

// One unlockable video (PSP layout). Size 0x10.
struct tVideoInfo {
    // Costs are stored in tens.
    int getCost() const
    {
        int cost = mCost;
        if (cost > 0) {
            cost *= 10;
        }
        return cost;
    }

    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpVideoFileName;
    /* 0x8 */ char* mpIconName;
    /* 0xC */ short mCost;
    /* 0xE */ char mStoreNum;
    /* 0xF */ char _mPad;
};

// One unlockable cheat character (PSP layout). Size 0x10.
struct tCheatCharInfo {
    // Costs are stored in tens.
    int getCost() const
    {
        int cost = mCost;
        if (cost > 0) {
            cost *= 10;
        }
        return cost;
    }

    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpIconName;
    /* 0x8 */ char* mpHelpStringID;
    /* 0xC */ short mCost;
    /* 0xE */ char mStoreNum;
    /* 0xF */ char mCheatCharID;
};

// The rewards file's name (see docs/unnamed_symbols.md).
// The rewards file's name; its string is be/beintreward's .rodata (D_0045AAC0).
extern const char* gRewardsFileName;
extern const char D_0045AAC0[];

// The reward database loaded from the rewards file. Names from the PSP build.
class cBERewardDB {
public:
    cBERewardDB();
    ~cBERewardDB();
    void init(bool async);
    void initRewards(char* pFileData);
    void purge();
    // Unnamed (see docs/unnamed_symbols.md): once the front end's file manager has loaded the rewards file
    // that init(true) queued, reads it and frees the slot.
    void update();
    tTrophyInfo* getTrophy(int index) const { return &mpTrophies[index]; }
    tMedalInfo* getMedal(int index) const { return &mpMedals[index]; }
    tPeakPassInfo* getPeakPass(int index) const { return &mpPeakPasses[index]; }
    tPosterInfo* getPoster(int index) const { return &mpPosters[index]; }
    tTradingCardInfo* getTradingCard(int index) const { return &mpTradingCards[index]; }
    tConceptArtInfo* getConceptArt(int index) const { return &mpConceptArts[index]; }
    tVideoInfo* getVideo(int index) const { return &mpVideos[index]; }
    tToyInfo* getToy(int index) const { return &mpToys[index]; }
    tCheatCharInfo* getCheatChar(int index) const { return &mpCheatChars[index]; }
    // The name of an entry of one reward kind (0-9), or 0.
    const char* getRewardName(int kind, int index) const; // PSP name

    /* 0x00 */ int mRewardFileIndex;
    /* 0x04 */ char* mpRewardsFile;
    /* 0x08 */ tTrophyInfo* mpTrophies;
    /* 0x0C */ tMedalInfo* mpMedals;
    /* 0x10 */ tPeakPassInfo* mpPeakPasses;
    /* 0x14 */ tPosterInfo* mpPosters;
    /* 0x18 */ tTradingCardInfo* mpTradingCards;
    /* 0x1C */ tConceptArtInfo* mpConceptArts;
    /* 0x20 */ tToyInfo* mpToys;
    /* 0x24 */ tVideoInfo* mpVideos;
    /* 0x28 */ tCheatCharInfo* mpCheatChars; // the constructor leaves it alone
    /* 0x2C */ char* mpStrings;
    /* 0x30 */ int mNumTrophies;
    /* 0x34 */ int mNumMedals;
    /* 0x38 */ int mNumPeakPasses;
    /* 0x3C */ int mNumPosters;
    /* 0x40 */ int mNumTradingCards;
    /* 0x44 */ int mNumConceptArts;
    /* 0x48 */ int mNumToys;
    /* 0x4C */ int mNumVideos;
    /* 0x50 */ int mNumCheatChars;
};

// The reward database (see docs/unnamed_symbols.md).

#endif /* BE_BEDBREWARD_H */
