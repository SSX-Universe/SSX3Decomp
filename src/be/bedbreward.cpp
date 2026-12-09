#include "common.h"
#include "be/beintreward.h"
#include "realmem.h"
#include "be/bedbreward.h"
#include "bx/bx.h"
#include "bx/memman.h"
#include "main/ssxapp.h"
#include "fe/feboltfilemanager.h"
#include "fe/fereal.h"
#include "filesys.h"

INCLUDE_ASM("be/bedbreward", __13cBEUserAwards);
#ifdef SKIP_ASM
cBEUserAwards::cBEUserAwards()
{
    for (int i = 0; i < 10; i++) {
        mpAwardBits[i] = 0;
    }
    mpAwardBits[0] = bTrophies;
    mpAwardBits[2] = bPeakPasses;
    mpAwardBits[3] = bPosters;
    mpAwardBits[4] = bTradingCards;
    mpAwardBits[5] = bConceptArts;
    mpAwardBits[7] = bToys;
    mpAwardBits[8] = bCheatChars;
    clear();
}
#endif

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

INCLUDE_ASM("be/bedbreward", setAward__13cBEUserAwardsiii);
#ifdef SKIP_ASM
// Kinds 0-7 set the bit of the thing given and count it. 8 and 9 record the value itself.
void cBEUserAwards::setAward(int award, int kind, int value)
{
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        setBit(value, mpAwardBits[kind]);
        mAwards[award][kind]++;
        break;
    case 8:
        mAwards[award][kind] = value;
        break;
    case 9:
        mAwards[award][kind] = 1;
        iCharBoltID = value;
        break;
    }
}
#endif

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

INCLUDE_ASM("be/bedbreward", getAwardBits__C13cBEUserAwardsi);
#ifdef SKIP_ASM
unsigned char* cBEUserAwards::getAwardBits(int index) const
{
    return mpAwardBits[index];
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
#ifdef SKIP_ASM
// The file is nine tables, each with its kind and count first, then the strings. The tables hold their
// strings as offsets from 1 (0 is none).
void cBERewardDB::initRewards(char* data)
{
    mpRewardsFile = data;
    for (int section = 0; section < 9; section++) {
        int kind = *reinterpret_cast<int*>(data);
        data += 4;
        int count = *reinterpret_cast<int*>(data);
        data += 4;
        if (count == 0) {
            continue;
        }
        switch (kind) {
        case 0:
            mpTrophies = reinterpret_cast<tTrophyInfo*>(data);
            mNumTrophies = count;
            data += count * sizeof(tTrophyInfo);
            break;
        case 1:
            mpMedals = reinterpret_cast<tMedalInfo*>(data);
            mNumMedals = count;
            data += count * sizeof(tMedalInfo);
            break;
        case 2:
            mpPeakPasses = reinterpret_cast<tPeakPassInfo*>(data);
            mNumPeakPasses = count;
            data += count * sizeof(tPeakPassInfo);
            break;
        case 3:
            mpPosters = reinterpret_cast<tPosterInfo*>(data);
            mNumPosters = count;
            data += count * sizeof(tPosterInfo);
            break;
        case 4:
            mpTradingCards = reinterpret_cast<tTradingCardInfo*>(data);
            mNumTradingCards = count;
            data += count * sizeof(tTradingCardInfo);
            break;
        case 5:
            mpConceptArts = reinterpret_cast<tConceptArtInfo*>(data);
            mNumConceptArts = count;
            data += count * sizeof(tConceptArtInfo);
            break;
        case 6:
            mpVideos = reinterpret_cast<tVideoInfo*>(data);
            mNumVideos = count;
            data += count * sizeof(tVideoInfo);
            break;
        case 7:
            mpToys = reinterpret_cast<tToyInfo*>(data);
            mNumToys = count;
            data += count * sizeof(tToyInfo);
            break;
        case 8:
            mpCheatChars = reinterpret_cast<tCheatCharInfo*>(data);
            mNumCheatChars = count;
            data += count * sizeof(tCheatCharInfo);
            break;
        }
    }
    data += 4;
    mpStrings = data;
    for (int i = 0; i < mNumTrophies; i++) {
        tTrophyInfo* entry = &mpTrophies[i];
        if (entry->mNameStringID) {
            entry->mNameStringID = mpStrings + (reinterpret_cast<int>(entry->mNameStringID) - 1);
        }
        if (entry->mpTextureFileName) {
            entry->mpTextureFileName = mpStrings + (reinterpret_cast<int>(entry->mpTextureFileName) - 1);
        }
        if (entry->mpIconName) {
            entry->mpIconName = mpStrings + (reinterpret_cast<int>(entry->mpIconName) - 1);
        }
    }
    for (int i = 0; i < mNumMedals; i++) {
        tMedalInfo* entry = &mpMedals[i];
        if (entry->mNameStringID) {
            entry->mNameStringID = mpStrings + (reinterpret_cast<int>(entry->mNameStringID) - 1);
        }
        if (entry->mpTextureFileName) {
            entry->mpTextureFileName = mpStrings + (reinterpret_cast<int>(entry->mpTextureFileName) - 1);
        }
        if (entry->mpIconName) {
            entry->mpIconName = mpStrings + (reinterpret_cast<int>(entry->mpIconName) - 1);
        }
    }
    for (int i = 0; i < mNumPeakPasses; i++) {
        tPeakPassInfo* entry = &mpPeakPasses[i];
        if (entry->mNameStringID) {
            entry->mNameStringID = mpStrings + (reinterpret_cast<int>(entry->mNameStringID) - 1);
        }
        if (entry->mpTextureFileName) {
            entry->mpTextureFileName = mpStrings + (reinterpret_cast<int>(entry->mpTextureFileName) - 1);
        }
    }
    for (int i = 0; i < mNumPosters; i++) {
        tPosterInfo* entry = &mpPosters[i];
        if (entry->mNameStringID) {
            entry->mNameStringID = mpStrings + (reinterpret_cast<int>(entry->mNameStringID) - 1);
        }
        if (entry->mpTextureFileName) {
            entry->mpTextureFileName = mpStrings + (reinterpret_cast<int>(entry->mpTextureFileName) - 1);
        }
        if (entry->mpIconName) {
            entry->mpIconName = mpStrings + (reinterpret_cast<int>(entry->mpIconName) - 1);
        }
    }
    for (int i = 0; i < mNumTradingCards; i++) {
        tTradingCardInfo* entry = &mpTradingCards[i];
        if (entry->mNameStringID) {
            entry->mNameStringID = mpStrings + (reinterpret_cast<int>(entry->mNameStringID) - 1);
        }
        if (entry->mpTextureFileName) {
            entry->mpTextureFileName = mpStrings + (reinterpret_cast<int>(entry->mpTextureFileName) - 1);
        }
        if (entry->mpIconName) {
            entry->mpIconName = mpStrings + (reinterpret_cast<int>(entry->mpIconName) - 1);
        }
    }
    for (int i = 0; i < mNumConceptArts; i++) {
        tConceptArtInfo* entry = &mpConceptArts[i];
        if (entry->mNameStringID) {
            entry->mNameStringID = mpStrings + (reinterpret_cast<int>(entry->mNameStringID) - 1);
        }
        if (entry->mpTextureFileName) {
            entry->mpTextureFileName = mpStrings + (reinterpret_cast<int>(entry->mpTextureFileName) - 1);
        }
        if (entry->mpIconName) {
            entry->mpIconName = mpStrings + (reinterpret_cast<int>(entry->mpIconName) - 1);
        }
    }
    for (int i = 0; i < mNumVideos; i++) {
        tVideoInfo* entry = &mpVideos[i];
        if (entry->mNameStringID) {
            entry->mNameStringID = mpStrings + (reinterpret_cast<int>(entry->mNameStringID) - 1);
        }
        if (entry->mpVideoFileName) {
            entry->mpVideoFileName = mpStrings + (reinterpret_cast<int>(entry->mpVideoFileName) - 1);
        }
        if (entry->mpIconName) {
            entry->mpIconName = mpStrings + (reinterpret_cast<int>(entry->mpIconName) - 1);
        }
    }
    for (int i = 0; i < mNumToys; i++) {
        tToyInfo* entry = &mpToys[i];
        if (entry->mNameStringID) {
            entry->mNameStringID = mpStrings + (reinterpret_cast<int>(entry->mNameStringID) - 1);
        }
        if (entry->mpTextureFileName) {
            entry->mpTextureFileName = mpStrings + (reinterpret_cast<int>(entry->mpTextureFileName) - 1);
        }
        if (entry->mpIconName) {
            entry->mpIconName = mpStrings + (reinterpret_cast<int>(entry->mpIconName) - 1);
        }
    }
    for (int i = 0; i < mNumCheatChars; i++) {
        tCheatCharInfo* entry = &mpCheatChars[i];
        if (entry->mNameStringID) {
            entry->mNameStringID = mpStrings + (reinterpret_cast<int>(entry->mNameStringID) - 1);
        }
        if (entry->mpIconName) {
            entry->mpIconName = mpStrings + (reinterpret_cast<int>(entry->mpIconName) - 1);
        }
        if (entry->mpHelpStringID) {
            entry->mpHelpStringID = mpStrings + (reinterpret_cast<int>(entry->mpHelpStringID) - 1);
        }
    }
}
#endif

INCLUDE_ASM("be/bedbreward", init__11cBERewardDBb);
#ifdef SKIP_ASM
// Either loads the rewards file now, or has the front end's file manager load it.
void cBERewardDB::init(bool bAsync)
{
    if (!bAsync) {
        int size = BXFILE_sizez(gRewardsFileName);
        char* data = new ("Rewards File", 0, 0) char[size];
        FILE_loadatz(gRewardsFileName, data, size);
        initRewards(data);
        mRewardFileIndex = -1;
    } else {
        mRewardFileIndex = SSXApp->m_pAptFE->mBoltFiles.func_0019DA10(0, gRewardsFileName, 10, bAsync, 0);
    }
}
#endif

INCLUDE_ASM("be/bedbreward", purge__11cBERewardDB);
#ifdef SKIP_ASM
void cBERewardDB::purge()
{
    if (mRewardFileIndex >= 0) {
        tUnknownBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
        files->func_0019DC20(0, mRewardFileIndex);
        files->func_0019D4B8(0, mRewardFileIndex);
    }
    if (mpRewardsFile) {
        delete[] mpRewardsFile;
    }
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

INCLUDE_RODATA("be/bedbreward", D_0045AB78);

INCLUDE_ASM("be/bedbreward", func_0015AEC0__11cBERewardDB);
#ifdef SKIP_ASM
void cBERewardDB::func_0015AEC0()
{
    if (mRewardFileIndex >= 0) {
        tUnknownBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
        if (files->func_0019E238(0, mRewardFileIndex)) {
            initRewards((char*)files->func_0019E330(0, mRewardFileIndex));
            files->func_0019DC20(0, mRewardFileIndex);
            mRewardFileIndex = -1;
        }
    }
}
#endif

INCLUDE_ASM("be/bedbreward", getRewardName__C11cBERewardDBii);
#ifdef SKIP_ASM
const char* cBERewardDB::getRewardName(int rewardType, int rewardIndex) const
{
    switch (rewardType) {
    case 0:
        return getTrophy(rewardIndex)->mNameStringID;
    case 1:
        return getMedal(rewardIndex)->mNameStringID;
    case 2:
        return getPeakPass(rewardIndex)->mNameStringID;
    case 3:
        return getPoster(rewardIndex)->mNameStringID;
    case 4:
        return getTradingCard(rewardIndex)->mNameStringID;
    case 5:
        return getConceptArt(rewardIndex)->mNameStringID;
    case 6:
        return getVideo(rewardIndex)->mNameStringID;
    case 7:
        return getToy(rewardIndex)->mNameStringID;
    case 8:
        return getCheatChar(rewardIndex)->mNameStringID;
    case 9:
        break;
    }
    return 0;
}
#endif

