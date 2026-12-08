#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festaterewards.h"
#endif
#include "fe/festaterewards.h"

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getStoreNum__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
int cFEStateRewardGalleryBase::getStoreNum()
{
    return mStoreNum;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", isInStore__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
bool cFEStateRewardGalleryBase::isInStore()
{
    return mStoreNum >= 0;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getIconsFileName__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryBase::getIconsFileName()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", isIconsLoaded__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
bool cFEStateRewardGalleryBase::isIconsLoaded()
{
    return (mLoadingState >> 3) & 1;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getIconID__31cFEStateRewardGalleryCheatCharsi);
#ifdef SKIP_ASM
int cFEStateRewardGalleryCheatChars::getIconID(int index) {
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getTextureElement__32cFEStateRewardGalleryConceptArtsi);
#ifdef SKIP_ASM
const cTextureElement* cFEStateRewardGalleryConceptArts::getTextureElement(int index)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", isRewardsLoaded__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
bool cFEStateRewardGalleryBase::isRewardsLoaded()
{
    return (mLoadingState >> 1) & 1;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", allocRewards__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
// Empty in the base; each gallery overrides it.
void cFEStateRewardGalleryBase::allocRewards() {}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", purgeRewards__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
// Empty in the base; each gallery overrides it.
void cFEStateRewardGalleryBase::purgeRewards() {}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getReward__25cFEStateRewardGalleryBasei);
#ifdef SKIP_ASM
// The base has no rewards; each gallery overrides these four.
const void* cFEStateRewardGalleryBase::getReward(int index)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardCost__25cFEStateRewardGalleryBasePCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryBase::getRewardCost(const void* reward)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardStoreNum__25cFEStateRewardGalleryBasePCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryBase::getRewardStoreNum(const void* reward)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardName__25cFEStateRewardGalleryBasePCv);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryBase::getRewardName(const void* reward)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", __28cFEStateRewardGalleryPosters);

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", _$_28cFEStateRewardGalleryPosters);
#ifdef SKIP_ASM
cFEStateRewardGalleryPosters::~cFEStateRewardGalleryPosters()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getReward__28cFEStateRewardGalleryPostersi);
#ifdef SKIP_ASM
const void* cFEStateRewardGalleryPosters::getReward(int index)
{
    return mpPosters[index];
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardCost__28cFEStateRewardGalleryPostersPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryPosters::getRewardCost(const void* reward)
{
    return static_cast<const tPosterInfo*>(reward)->getCost();
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardStoreNum__28cFEStateRewardGalleryPostersPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryPosters::getRewardStoreNum(const void* reward)
{
    return static_cast<const tPosterInfo*>(reward)->mStoreNum;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardName__28cFEStateRewardGalleryPostersPCv);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryPosters::getRewardName(const void* reward)
{
    return static_cast<const tPosterInfo*>(reward)->mNameStringID;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", __33cFEStateRewardGalleryTradingCards);

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", _$_33cFEStateRewardGalleryTradingCards);
#ifdef SKIP_ASM
cFEStateRewardGalleryTradingCards::~cFEStateRewardGalleryTradingCards()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getReward__33cFEStateRewardGalleryTradingCardsi);
#ifdef SKIP_ASM
const void* cFEStateRewardGalleryTradingCards::getReward(int index)
{
    return mpTradingCards[index];
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardCost__33cFEStateRewardGalleryTradingCardsPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryTradingCards::getRewardCost(const void* reward)
{
    return static_cast<const tTradingCardInfo*>(reward)->getCost();
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardStoreNum__33cFEStateRewardGalleryTradingCardsPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryTradingCards::getRewardStoreNum(const void* reward)
{
    return static_cast<const tTradingCardInfo*>(reward)->mStoreNum;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardName__33cFEStateRewardGalleryTradingCardsPCv);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryTradingCards::getRewardName(const void* reward)
{
    return static_cast<const tTradingCardInfo*>(reward)->mNameStringID;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", __32cFEStateRewardGalleryConceptArts);

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", _$_32cFEStateRewardGalleryConceptArts);
#ifdef SKIP_ASM
cFEStateRewardGalleryConceptArts::~cFEStateRewardGalleryConceptArts()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getReward__32cFEStateRewardGalleryConceptArtsi);
#ifdef SKIP_ASM
const void* cFEStateRewardGalleryConceptArts::getReward(int index)
{
    return mpConceptArts[index];
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardCost__32cFEStateRewardGalleryConceptArtsPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryConceptArts::getRewardCost(const void* reward)
{
    return static_cast<const tConceptArtInfo*>(reward)->getCost();
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardStoreNum__32cFEStateRewardGalleryConceptArtsPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryConceptArts::getRewardStoreNum(const void* reward)
{
    return static_cast<const tConceptArtInfo*>(reward)->mStoreNum;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardName__32cFEStateRewardGalleryConceptArtsPCv);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryConceptArts::getRewardName(const void* reward)
{
    return static_cast<const tConceptArtInfo*>(reward)->mNameStringID;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", __27cFEStateRewardGalleryVideos);

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", _$_27cFEStateRewardGalleryVideos);
#ifdef SKIP_ASM
cFEStateRewardGalleryVideos::~cFEStateRewardGalleryVideos()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getReward__27cFEStateRewardGalleryVideosi);
#ifdef SKIP_ASM
const void* cFEStateRewardGalleryVideos::getReward(int index)
{
    return mpVideos[index];
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardCost__27cFEStateRewardGalleryVideosPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryVideos::getRewardCost(const void* reward)
{
    return static_cast<const tVideoInfo*>(reward)->getCost();
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardStoreNum__27cFEStateRewardGalleryVideosPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryVideos::getRewardStoreNum(const void* reward)
{
    return static_cast<const tVideoInfo*>(reward)->mStoreNum;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardName__27cFEStateRewardGalleryVideosPCv);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryVideos::getRewardName(const void* reward)
{
    return static_cast<const tVideoInfo*>(reward)->mNameStringID;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", __25cFEStateRewardGalleryToys);

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", _$_25cFEStateRewardGalleryToys);
#ifdef SKIP_ASM
cFEStateRewardGalleryToys::~cFEStateRewardGalleryToys()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getReward__25cFEStateRewardGalleryToysi);
#ifdef SKIP_ASM
const void* cFEStateRewardGalleryToys::getReward(int index)
{
    return mpToys[index];
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardCost__25cFEStateRewardGalleryToysPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryToys::getRewardCost(const void* reward)
{
    return static_cast<const tToyInfo*>(reward)->getCost();
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardStoreNum__25cFEStateRewardGalleryToysPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryToys::getRewardStoreNum(const void* reward)
{
    return static_cast<const tToyInfo*>(reward)->mStoreNum;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardName__25cFEStateRewardGalleryToysPCv);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryToys::getRewardName(const void* reward)
{
    return static_cast<const tToyInfo*>(reward)->mNameStringID;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", __31cFEStateRewardGalleryCheatChars);

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", _$_31cFEStateRewardGalleryCheatChars);
#ifdef SKIP_ASM
cFEStateRewardGalleryCheatChars::~cFEStateRewardGalleryCheatChars()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getReward__31cFEStateRewardGalleryCheatCharsi);
#ifdef SKIP_ASM
const void* cFEStateRewardGalleryCheatChars::getReward(int index)
{
    return mpCheatChars[index];
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardCost__31cFEStateRewardGalleryCheatCharsPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryCheatChars::getRewardCost(const void* reward)
{
    return static_cast<const tCheatCharInfo*>(reward)->getCost();
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardStoreNum__31cFEStateRewardGalleryCheatCharsPCv);
#ifdef SKIP_ASM
int cFEStateRewardGalleryCheatChars::getRewardStoreNum(const void* reward)
{
    return static_cast<const tCheatCharInfo*>(reward)->mStoreNum;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateRewardGallery", getRewardName__31cFEStateRewardGalleryCheatCharsPCv);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryCheatChars::getRewardName(const void* reward)
{
    return static_cast<const tCheatCharInfo*>(reward)->mNameStringID;
}
#endif
