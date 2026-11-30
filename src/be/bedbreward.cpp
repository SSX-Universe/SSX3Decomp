#include "common.h"
#include "be/beintreward.h"
#include "realmem.h"
#include "be/bedbreward.h"

INCLUDE_ASM("be/bedbreward", __13cBEUserAwards);

INCLUDE_ASM("be/bedbreward", clear__13cBEUserAwards);
#ifdef SKIP_ASM
void cBEUserAwards::clear()
{
    MEM_fill(this, 0, 0x174);
    iCharBoltID = -1;
}
#endif

INCLUDE_ASM("be/bedbreward", coutBits__C13cBEUserAwardsiPCUc);
#ifdef SKIP_ASM
int cBEUserAwards::coutBits(int count, const unsigned char* bits) const
{
    int total = 0;
    int i = 0;
    int byte = 0;
    while (i < count) {
        unsigned char value = bits[byte++];
        for (int bit = 0; bit < 8 && i < count; i++, bit++) {
            total += (value >> bit) & 1;
        }
    }
    return total;
}
#endif

INCLUDE_ASM("be/bedbreward", setBit__C13cBEUserAwardsiPUc);
#ifdef SKIP_ASM
void cBEUserAwards::setBit(int bit, unsigned char* bits) const
{
    unsigned int byteIndex = static_cast<unsigned int>(bit) >> 3;
    int shift = bit % 8;
    bits[byteIndex] |= 1 << shift;
}
#endif

INCLUDE_ASM("be/bedbreward", isBitSet__C13cBEUserAwardsiPCUc);
#ifdef SKIP_ASM
bool cBEUserAwards::isBitSet(int bit, const unsigned char* bits) const
{
    unsigned int byteIndex = static_cast<unsigned int>(bit) >> 3;
    int shift = bit % 8;
    return (bits[byteIndex] >> shift) & 1;
}
#endif

INCLUDE_ASM("be/bedbreward", func_0015A628__13cBEUserAwardsiii);

INCLUDE_ASM("be/bedbreward", getTotalNumAwards__C13cBEUserAwards);
#ifdef SKIP_ASM
int cBEUserAwards::getTotalNumAwards() const
{
    int total = 0;
    for (int i = 0; i < 32; i++) {
        for (int j = 0; j < 10; j++) {
            total += mAwards[i][j];
        }
    }
    return total;
}
#endif

INCLUDE_ASM("be/bedbreward", getNumAwards__C13cBEUserAwardsii);
#ifdef SKIP_ASM
int cBEUserAwards::getNumAwards(int group, int kind) const
{
    return mAwards[group][kind];
}
#endif

INCLUDE_ASM("be/bedbreward", func_0015A768__C13cBEUserAwardsi);
#ifdef SKIP_ASM
int cBEUserAwards::func_0015A768(int index) const
{
    return Unknown174[index];
}
#endif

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

INCLUDE_ASM("be/bedbreward", _$_11cBERewardDB);
#ifdef SKIP_ASM
cBERewardDB::~cBERewardDB()
{
    purge();
}
#endif

INCLUDE_ASM("be/bedbreward", initRewards__11cBERewardDBPc);

INCLUDE_ASM("be/bedbreward", init__11cBERewardDBb);

INCLUDE_ASM("be/bedbreward", purge__11cBERewardDB);

