#include "common.h"
#include "be/bedbreward.h"

INCLUDE_ASM("be/bedbreward", __11cBERewardDB);
#ifdef SKIP_ASM
cBERewardDB::cBERewardDB()
{
    mRewardFileIndex = -1;
    mpRewardsFile = 0;
    mpTrophies = 0;
    mpMedals = 0;
    mpPeakPasses = 0;
    mpPosters = 0;
    mpTradingCards = 0;
    mpConceptArts = 0;
    mpToys = 0;
    mpVideos = 0;
    mpStrings = 0;
    mNumTrophies = 0;
    mNumMedals = 0;
    mNumPeakPasses = 0;
    mNumPosters = 0;
    mNumTradingCards = 0;
    mNumConceptArts = 0;
    mNumToys = 0;
    mNumVideos = 0;
}
#endif

INCLUDE_ASM("be/bedbreward", func_0015A7D0);

INCLUDE_ASM("be/bedbreward", initRewards__11cBERewardDBPc);

INCLUDE_ASM("be/bedbreward", init__11cBERewardDBb);

INCLUDE_ASM("be/bedbreward", purge__11cBERewardDB);

