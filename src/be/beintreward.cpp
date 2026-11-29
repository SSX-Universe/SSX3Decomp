#include "common.h"
#include "be/bedbprofile.h"
#include "be/beintmission.h"
#include "bx/memman.h"
#include "be/beintecon.h"
#include "be/beintreward.h"
#include "be/belibrary.h"
#include "be/be.h"
#include "be/beintscore.h"

#ifdef SKIP_ASM
// The reward table (see docs/unnamed_symbols.md).
extern cBERewardDB D_004C3E98;

// The medal target tables (see docs/unnamed_symbols.md).
extern int D_0045AFE8[][4];
extern int D_0045B018[][4];
extern int gEarningsMedalLevel[];
#endif

INCLUDE_ASM("be/beintreward", getThis__18cBERewardInterface);
#ifdef SKIP_ASM
// 93.00%: retail stores instance after the constructor's two stores, this before. See docs/problematic_functions.md.
cBERewardInterface* cBERewardInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BERewardInt", 0, 0) cBERewardInterface;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintreward", loadRewards__18cBERewardInterface);
#ifdef SKIP_ASM
void cBERewardInterface::loadRewards()
{
    D_004C3E98.init(true);
}
#endif

INCLUDE_ASM("be/beintreward", isRewardsLoaded__C18cBERewardInterface);
#ifdef SKIP_ASM
bool cBERewardInterface::isRewardsLoaded() const
{
    return D_004C3E98.mRewardFileIndex == -1 && D_004C3E98.mpRewardsFile != 0;
}
#endif

INCLUDE_ASM("be/beintreward", isBetterMedal__C18cBERewardInterface10eBEMedalIDT1);
#ifdef SKIP_ASM
// Gold is the lowest value, so a better medal compares lower; any medal beats none.
bool cBERewardInterface::isBetterMedal(eBEMedalID medal, eBEMedalID other) const
{
    if (other == kMEDAL_NONE) {
        return false;
    }
    if (medal == kMEDAL_NONE) {
        return true;
    }
    return other < medal;
}
#endif

INCLUDE_ASM("be/beintreward", getTrophy__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
const tTrophyInfo* cBERewardInterface::getTrophy(int peak, int trophy) const
{
    return &getDB()->mpTrophies[trophy * 3 + peak];
}
#endif

INCLUDE_ASM("be/beintreward", getMedal__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
const tMedalInfo* cBERewardInterface::getMedal(int trophy, int medal) const
{
    return &getDB()->mpMedals[trophy * 4 + medal];
}
#endif

INCLUDE_ASM("be/beintreward", getPeakPass__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
const tPeakPassInfo* cBERewardInterface::getPeakPass(int peak, int pass) const
{
    return &getDB()->mpPeakPasses[pass * 3 + peak];
}
#endif

INCLUDE_ASM("be/beintreward", getTrophies__C18cBERewardInterface);
#ifdef SKIP_ASM
const tTrophyInfo* cBERewardInterface::getTrophies() const
{
    return getDB()->mpTrophies;
}
#endif

INCLUDE_ASM("be/beintreward", getMedals__C18cBERewardInterface);
#ifdef SKIP_ASM
const tMedalInfo* cBERewardInterface::getMedals() const
{
    return getDB()->mpMedals;
}
#endif

INCLUDE_ASM("be/beintreward", getPeakPasses__C18cBERewardInterface);
#ifdef SKIP_ASM
const tPeakPassInfo* cBERewardInterface::getPeakPasses() const
{
    return getDB()->mpPeakPasses;
}
#endif

INCLUDE_ASM("be/beintreward", getPosters__C18cBERewardInterface);
#ifdef SKIP_ASM
const tPosterInfo* cBERewardInterface::getPosters() const
{
    return getDB()->mpPosters;
}
#endif

INCLUDE_ASM("be/beintreward", getTradingCards__C18cBERewardInterface);
#ifdef SKIP_ASM
const tTradingCardInfo* cBERewardInterface::getTradingCards() const
{
    return getDB()->mpTradingCards;
}
#endif

INCLUDE_ASM("be/beintreward", getConceptArts__C18cBERewardInterface);
#ifdef SKIP_ASM
const tConceptArtInfo* cBERewardInterface::getConceptArts() const
{
    return getDB()->mpConceptArts;
}
#endif

INCLUDE_ASM("be/beintreward", getToys__C18cBERewardInterface);
#ifdef SKIP_ASM
const tToyInfo* cBERewardInterface::getToys() const
{
    return getDB()->mpToys;
}
#endif

INCLUDE_ASM("be/beintreward", getVideos__C18cBERewardInterface);
#ifdef SKIP_ASM
const tVideoInfo* cBERewardInterface::getVideos() const
{
    return getDB()->mpVideos;
}
#endif

INCLUDE_ASM("be/beintreward", func_00156C70);

INCLUDE_ASM("be/beintreward", func_00156EE0);

INCLUDE_ASM("be/beintreward", func_00157080);

INCLUDE_ASM("be/beintreward", getTotalNumRewards__C18cBERewardInterfacei);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumRewards(int kind) const
{
    switch (kind) {
    case 3:
        return getTotalNumPosters();
    case 4:
        return getTotalNumTradingCards();
    case 5:
        return getTotalNumConceptArts();
    case 6:
        return getTotalNumVideos();
    case 7:
        return getTotalNumToys();
    case 8:
        return 20; // cheat characters
    case 9: // the jump table covers it
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintreward", getTotalNumPosters__C18cBERewardInterface);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumPosters() const
{
    return getDB()->mNumPosters;
}
#endif

INCLUDE_ASM("be/beintreward", getTotalNumTradingCards__C18cBERewardInterface);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumTradingCards() const
{
    return getDB()->mNumTradingCards;
}
#endif

INCLUDE_ASM("be/beintreward", getTotalNumConceptArts__C18cBERewardInterface);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumConceptArts() const
{
    return getDB()->mNumConceptArts;
}
#endif

INCLUDE_ASM("be/beintreward", getTotalNumToys__C18cBERewardInterface);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumToys() const
{
    return getDB()->mNumToys;
}
#endif

INCLUDE_ASM("be/beintreward", getTotalNumVideos__C18cBERewardInterface);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumVideos() const
{
    return getDB()->mNumVideos;
}
#endif

INCLUDE_ASM("be/beintreward", func_00157350);

INCLUDE_ASM("be/beintreward", getTotalNumCheatChars__C18cBERewardInterface);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumCheatChars() const
{
    return getDB()->mNumCheatChars;
}
#endif

INCLUDE_ASM("be/beintreward", countOwnedRewards__C18cBERewardInterfaceiPCc);
#ifdef SKIP_ASM
// Counts the set bits among the first count bits of an owned-rewards bit array.
int cBERewardInterface::countOwnedRewards(int count, const char* pOwnedBits) const
{
    int owned = 0;
    int index = 0;
    while (index < count) {
        char bits = *pOwnedBits++;
        for (int bit = 0; bit < 8 && index < count; bit++) {
            owned += (bits >> bit) & 1;
            index++;
        }
    }
    return owned;
}
#endif

INCLUDE_ASM("be/beintreward", markRewardOwned__C18cBERewardInterfaceiPc);
#ifdef SKIP_ASM
// Sets reward index's bit in an owned-rewards bit array.
void cBERewardInterface::markRewardOwned(int index, char* pOwnedBits) const
{
    unsigned int byteIndex = (unsigned int)index >> 3;
    int bit = index % 8;
    pOwnedBits[byteIndex] |= 1 << bit;
}
#endif

INCLUDE_ASM("be/beintreward", isRewardOwned__C18cBERewardInterfaceiPCc);
#ifdef SKIP_ASM
// Tests reward index's bit in an owned-rewards bit array.
bool cBERewardInterface::isRewardOwned(int index, const char* pOwnedBits) const
{
    unsigned int byteIndex = static_cast<unsigned int>(index) >> 3;
    int bit = index % 8;
    return (pOwnedBits[byteIndex] >> bit) & 1;
}
#endif

INCLUDE_ASM("be/beintreward", isRewardOwned__C18cBERewardInterfaceiiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isRewardOwned(int profile, int character, int kind, int index) const
{
    switch (kind) {
    case 3:
        return isPosterOwned(profile, character, index);
    case 4:
        return isTradingCardOwned(profile, character, index);
    case 5:
        return isConceptArtOwned(profile, character, index);
    case 6:
        return isVideoOwned(profile, character, index);
    case 7:
        return isToyOwned(profile, character, index);
    case 8:
        return isCheatCharOwned(profile, character, index + 10);
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedRewards__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The reward kinds have no PSP names: 3 posters, 4 trading cards, 5 concept arts, 6 videos, 7 toys,
// 8 cheat characters.
int cBERewardInterface::getNumOwnedRewards(int profile, int character, int kind) const
{
    switch (kind) {
    case 3:
        return getNumOwnedPosters(profile, character);
    case 4:
        return getNumOwnedTradingCards(profile, character);
    case 5:
        return getNumOwnedConceptArts(profile, character);
    case 6:
        return getNumOwnedVideos(profile, character);
    case 7:
        return getNumOwnedToys(profile, character);
    case 8:
        return getNumOwnedCheatChars(profile, character);
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedPosters__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedPosters(int profile, int character) const
{
    cBEProfileLib& record = cBELibrary::getCareer(profile, character);
    return countOwnedRewards(getDB()->mNumPosters, record.bPosters);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedTradingCards__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedTradingCards(int profile, int character) const
{
    cBEProfileLib& record = cBELibrary::getCareer(profile, character);
    return countOwnedRewards(getDB()->mNumTradingCards, record.bTradingCards);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedConceptArts__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedConceptArts(int profile, int character) const
{
    cBEProfileLib& record = cBELibrary::getCareer(profile, character);
    return countOwnedRewards(getDB()->mNumConceptArts, record.bConceptArts);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedToys__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedToys(int profile, int character) const
{
    cBEProfileLib& record = cBELibrary::getCareer(profile, character);
    return countOwnedRewards(getDB()->mNumToys, record.bToys);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedVideos__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedVideos(int profile, int character) const
{
    cBEProfileLib& record = cBELibrary::getCareer(profile, character);
    return countOwnedRewards(getDB()->mNumVideos, record.bVideos);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedCheatChars__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedCheatChars(int profile, int character) const
{
    return countOwnedRewards(20, cBELibrary::profileLib[profile][character].bCheatChars);
}
#endif

INCLUDE_ASM("be/beintreward", isMountainConquered__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
// All three peaks conquered, and at least 24 highlight levels reached over the 8 challenge types.
bool cBERewardInterface::isMountainConquered(int profile, int character) const
{
    for (int peak = 0; peak < 3; peak++) {
        if (!isPeakConquered(profile, character, peak)) {
            return false;
        }
    }
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    int levels = 0;
    for (int challenge = 0; challenge < 8; challenge++) {
        levels += score->getCurrentHighlightLevel(challenge);
    }
    return levels >= 24;
}
#endif

INCLUDE_ASM("be/beintreward", isMountainCompleted__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
// A mountain is completed when all three of its peaks are.
bool cBERewardInterface::isMountainCompleted(int profile, int character) const
{
    for (int peak = 0; peak < 3; peak++) {
        if (!isPeakCompleted(profile, character, peak)) {
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("be/beintreward", isPeakConquered__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The events of each peak's four trophies.
extern const tUnknownTrophyEvent D_0045AAD8[3][4][5];

// A peak is conquered with gold or silver in its events (any medal on tracks 4 to 11) and the best medal for
// both collectibles and big challenges. The fourth trophy doesn't count.
bool cBERewardInterface::isPeakConquered(int profile, int character, int peak) const
{
    for (int trophy = 0; trophy < 4; trophy++) {
        for (int i = 0; i < 5; i++) {
            int track = D_0045AAD8[peak][trophy][i].Track;
            int kind = D_0045AAD8[peak][trophy][i].Kind;
            if (track < 0) {
                break;
            }
            if (trophy == 3) {
                continue;
            }
            if (trophy == 2) {
                if (getCollectiblesMedal(profile, character, peak) != kMEDAL_GOLD) {
                    return false;
                }
                if (getBigChallengesMedal(profile, character, peak) != kMEDAL_GOLD) {
                    return false;
                }
            } else {
                int medal = getTrackMedal(profile, character, track, kind);
                if (track >= 4 && track <= 11) {
                    if (!isBetterMedal(kMEDAL_NONE, static_cast<eBEMedalID>(medal))) {
                        return false;
                    }
                } else if (medal != kMEDAL_GOLD && medal != kMEDAL_SILVER) {
                    return false;
                }
            }
        }
    }
    return true;
}
#endif

INCLUDE_ASM("be/beintreward", isPeakCompleted__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// A peak is completed once all four of its trophies are owned.
bool cBERewardInterface::isPeakCompleted(int profile, int character, int peak) const
{
    for (int i = 0; i < 4; i++) {
        if (!isTrophyOwned(profile, character, peak, i)) {
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("be/beintreward", isPeakLocked__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
bool cBERewardInterface::isPeakLocked(int rider, int peak) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return isPeakLocked(profile, character, peak);
}
#endif

INCLUDE_ASM("be/beintreward", isPeakLocked__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The first peak is never locked.
bool cBERewardInterface::isPeakLocked(int profile, int character, int peak) const
{
    if (peak == 1) {
        return cBELibrary::profileLib[profile][character].bPeak2Locked;
    }
    if (peak == 2) {
        return cBELibrary::profileLib[profile][character].bPeak3Locked;
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintreward", isTrophyOwned__C18cBERewardInterfaceiiii);
#ifdef SKIP_ASM
// The first two trophies need a medal in each of their events, the third a collectibles and a big challenges
// medal, and the fourth an earnings medal.
bool cBERewardInterface::isTrophyOwned(int profile, int character, int peak, int trophy) const
{
    switch (trophy) {
    case 0:
    case 1:
        for (int i = 0; i < 5; i++) {
            int track = D_0045AAD8[peak][trophy][i].Track;
            int kind = D_0045AAD8[peak][trophy][i].Kind;
            if (track < 0) {
                break;
            }
            if (!isBetterMedal(kMEDAL_NONE,
                               static_cast<eBEMedalID>(getTrackMedal(profile, character, track, kind)))) {
                return false;
            }
        }
        return true;
    case 2:
        return isBetterMedal(kMEDAL_NONE, static_cast<eBEMedalID>(getCollectiblesMedal(profile, character, peak)))
            && isBetterMedal(kMEDAL_NONE, static_cast<eBEMedalID>(getBigChallengesMedal(profile, character, peak)));
    case 3:
        return isBetterMedal(kMEDAL_NONE, static_cast<eBEMedalID>(getEarningsMedal(profile, character, peak)));
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintreward", isPosterOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isPosterOwned(int profile, int character, int index) const
{
    return isRewardOwned(index, cBELibrary::profileLib[profile][character].bPosters);
}
#endif

INCLUDE_ASM("be/beintreward", isTradingCardOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isTradingCardOwned(int profile, int character, int index) const
{
    return isRewardOwned(index, cBELibrary::profileLib[profile][character].bTradingCards);
}
#endif

INCLUDE_ASM("be/beintreward", isConceptArtOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isConceptArtOwned(int profile, int character, int index) const
{
    return isRewardOwned(index, cBELibrary::profileLib[profile][character].bConceptArts);
}
#endif

INCLUDE_ASM("be/beintreward", isToyOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isToyOwned(int profile, int character, int index) const
{
    return isRewardOwned(index, cBELibrary::profileLib[profile][character].bToys);
}
#endif

INCLUDE_ASM("be/beintreward", isVideoOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isVideoOwned(int profile, int character, int index) const
{
    return isRewardOwned(index, cBELibrary::profileLib[profile][character].bVideos);
}
#endif

INCLUDE_ASM("be/beintreward", func_00157EA0__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// Sits between isVideoOwned and isCheatCharOwned, where isSongOwned would go, but it tests the bits at 0xF78
// (what getPlayList returns), not the owned bits that buySong sets, so it keeps a placeholder name.
bool cBERewardInterface::func_00157EA0(int profile, int character, int song) const
{
    cBEProfileLib& record = cBELibrary::getCareer(profile, character);
    return (*reinterpret_cast<unsigned long*>(record.UnknownF78) >> song) & 1;
}
#endif

INCLUDE_ASM("be/beintreward", isCheatCharOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// Cheat character IDs start at 10.
bool cBERewardInterface::isCheatCharOwned(int profile, int character, int cheatChar) const
{
    return isRewardOwned(cheatChar - 10, cBELibrary::profileLib[profile][character].bCheatChars);
}
#endif

INCLUDE_ASM("be/beintreward", buyReward__C18cBERewardInterfaceiiiib);
#ifdef SKIP_ASM
int cBERewardInterface::buyReward(int profile, int character, int kind, int index, bool charge) const
{
    switch (kind) {
    case 3:
        return buyPoster(profile, character, index, charge);
    case 4:
        return buyTradingCard(profile, character, index, charge);
    case 5:
        return buyConceptArt(profile, character, index, charge);
    case 6:
        return buyVideo(profile, character, index, charge);
    case 7:
        return buyToy(profile, character, index, charge);
    case 8:
        return buyCheatChar(profile, character, index + 10, charge);
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintreward", buyPoster__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
int cBERewardInterface::buyPoster(int profile, int character, int poster, bool charge) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(poster, cBELibrary::getCareer(profile, character).bPosters);
    if (charge) {
        econ->reduceMoney(profile, static_cast<eBECharacters>(character), getDB()->getPoster(poster)->getCost());
    }
    if (getNumOwnedPosters(profile, character) == getTotalNumPosters()) {
        buyCheatChar(profile, character, 20, false);
    }
    return econ->getMoney(profile, static_cast<eBECharacters>(character));
}
#endif

INCLUDE_ASM("be/beintreward", buyTradingCard__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
int cBERewardInterface::buyTradingCard(int profile, int character, int card, bool charge) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(card, cBELibrary::getCareer(profile, character).bTradingCards);
    if (charge) {
        econ->reduceMoney(profile, static_cast<eBECharacters>(character),
            getDB()->getTradingCard(card)->getCost());
    }
    if (getNumOwnedTradingCards(profile, character) == getTotalNumTradingCards()) {
        buyCheatChar(profile, character, 17, false);
    }
    return econ->getMoney(profile, static_cast<eBECharacters>(character));
}
#endif

INCLUDE_ASM("be/beintreward", buyConceptArt__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
int cBERewardInterface::buyConceptArt(int profile, int character, int art, bool charge) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(art, cBELibrary::getCareer(profile, character).bConceptArts);
    if (charge) {
        econ->reduceMoney(profile, static_cast<eBECharacters>(character),
            getDB()->getConceptArt(art)->getCost());
    }
    if (getNumOwnedConceptArts(profile, character) == getTotalNumConceptArts()) {
        buyCheatChar(profile, character, 22, false);
    }
    return econ->getMoney(profile, static_cast<eBECharacters>(character));
}
#endif

INCLUDE_ASM("be/beintreward", buyToy__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
int cBERewardInterface::buyToy(int profile, int character, int toy, bool charge) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(toy, cBELibrary::getCareer(profile, character).bToys);
    if (charge) {
        econ->reduceMoney(profile, static_cast<eBECharacters>(character), getDB()->getToy(toy)->getCost());
    }
    if (getNumOwnedToys(profile, character) == getTotalNumToys()) {
        buyCheatChar(profile, character, 19, false);
    }
    return econ->getMoney(profile, static_cast<eBECharacters>(character));
}
#endif

INCLUDE_ASM("be/beintreward", buyVideo__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
int cBERewardInterface::buyVideo(int profile, int character, int video, bool charge) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(video, cBELibrary::getCareer(profile, character).bVideos);
    if (charge) {
        econ->reduceMoney(profile, static_cast<eBECharacters>(character), getDB()->getVideo(video)->getCost());
    }
    return econ->getMoney(profile, static_cast<eBECharacters>(character));
}
#endif

INCLUDE_ASM("be/beintreward", buySong__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
int cBERewardInterface::buySong(int profile, int character, int song, bool charge) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    cBELibrary::getCareer(profile, character).UnknownF70 |= static_cast<unsigned long>(1) << song;
    if (charge) {
        econ->reduceMoney(profile, static_cast<eBECharacters>(character), 5000);
    }
    return econ->getMoney(profile, static_cast<eBECharacters>(character));
}
#endif

INCLUDE_ASM("be/beintreward", buyCheatChar__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
// Cheat character IDs start at 10.
int cBERewardInterface::buyCheatChar(int profile, int character, int cheatChar, bool charge) const
{
    int index = cheatChar - 10;
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(index, cBELibrary::getCareer(profile, character).bCheatChars);
    if (charge) {
        econ->reduceMoney(profile, static_cast<eBECharacters>(character),
                          getDB()->getCheatChar(index)->getCost());
    }
    return econ->getMoney(profile, static_cast<eBECharacters>(character));
}
#endif

INCLUDE_ASM("be/beintreward", getRadioMode__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getRadioMode(int profile, int character) const
{
    return cBELibrary::getCareer(profile, character).mRadioMode;
}
#endif

INCLUDE_ASM("be/beintreward", getOwnedSongList__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
unsigned long cBERewardInterface::getOwnedSongList(int profile, int character) const
{
    cBEProfileLib& record = cBELibrary::getCareer(profile, character);
    return record.UnknownF70;
}
#endif

INCLUDE_ASM("be/beintreward", getPlayList__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
unsigned long cBERewardInterface::getPlayList(int profile, int character) const
{
    cBEProfileLib& record = cBELibrary::getCareer(profile, character);
    return *reinterpret_cast<unsigned long*>(record.UnknownF78);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedSongs__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedSongs(int profile, int character) const
{
    return countOwnedRewards(64, reinterpret_cast<const char*>(&cBELibrary::profileLib[profile][character].UnknownF70));
}
#endif

INCLUDE_ASM("be/beintreward", getNumSongsInPlayList__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumSongsInPlayList(int profile, int character) const
{
    return countOwnedRewards(64, cBELibrary::profileLib[profile][character].UnknownF78);
}
#endif

INCLUDE_ASM("be/beintreward", setRadioMode__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
void cBERewardInterface::setRadioMode(int profile, int character, int mode) const
{
    cBELibrary::getCareer(profile, character).mRadioMode = mode;
}
#endif

INCLUDE_ASM("be/beintreward", setOwnedSongList__C18cBERewardInterfaceiiUl);
#ifdef SKIP_ASM
void cBERewardInterface::setOwnedSongList(int profile, int character, unsigned long songs) const
{
    cBELibrary::getCareer(profile, character).UnknownF70 = songs;
}
#endif

INCLUDE_ASM("be/beintreward", setPlayList__C18cBERewardInterfaceiiUl);
#ifdef SKIP_ASM
void cBERewardInterface::setPlayList(int profile, int character, unsigned long songs) const
{
    *reinterpret_cast<unsigned long*>(cBELibrary::getCareer(profile, character).UnknownF78) = songs;
}
#endif

INCLUDE_ASM("be/beintreward", getCollectibleMedalTarget__18cBERewardInterfacei10eBEMedalID);
#ifdef SKIP_ASM
// Per location, the target for each medal (see docs/unnamed_symbols.md).
extern int D_0045AFE8[][4];

int cBERewardInterface::getCollectibleMedalTarget(int location, eBEMedalID medal)
{
    return D_0045AFE8[location][medal];
}
#endif

INCLUDE_ASM("be/beintreward", getChallengesMedalTarget__18cBERewardInterfacei10eBEMedalID);
#ifdef SKIP_ASM
// Per location, the target for each medal (see docs/unnamed_symbols.md).
extern int D_0045B018[][4];

int cBERewardInterface::getChallengesMedalTarget(int location, eBEMedalID medal)
{
    return D_0045B018[location][medal];
}
#endif

INCLUDE_ASM("be/beintreward", getEarningsTarget__18cBERewardInterfacei);
#ifdef SKIP_ASM
extern int gEarningsMedalLevel[];

int cBERewardInterface::getEarningsTarget(int level)
{
    return gEarningsMedalLevel[level];
}
#endif

INCLUDE_ASM("be/beintreward", calculateCollectibleMedal__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::calculateCollectibleMedal(int peak, int count) const
{
    for (int medal = 0; medal < 4; medal++) {
        if (count >= D_0045AFE8[peak][medal]) {
            return medal;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintreward", getTrackMedal__C18cBERewardInterfaceiiii);
#ifdef SKIP_ASM
int cBERewardInterface::getTrackMedal(int rider, int character, int gameEvent, int location) const
{
    // The career record starts with the PSP's cBECharProfileDB part, which holds the score tables.
    cBECharProfileDB* profile = reinterpret_cast<cBECharProfileDB*>(&cBELibrary::getCareer(rider, character));
    tBETrackScore* score =
        profile->getScoreStats(static_cast<eBELocationID>(location), static_cast<eBEGameEvent>(gameEvent));

    if (!score) {
        return -1;
    }
    return score->BestMedal;
}
#endif

INCLUDE_ASM("be/beintreward", getTrackHighScore__C18cBERewardInterfaceiiii);
#ifdef SKIP_ASM
unsigned int cBERewardInterface::getTrackHighScore(int profile, int character, int gameEvent, int location) const
{
    // The career record starts with the PSP's cBECharProfileDB part, which holds the score tables.
    cBECharProfileDB* record = reinterpret_cast<cBECharProfileDB*>(&cBELibrary::getCareer(profile, character));
    tBETrackScore* score =
        record->getScoreStats(static_cast<eBELocationID>(location), static_cast<eBEGameEvent>(gameEvent));
    if (!score) {
        return 0;
    }
    return score->uiHighScore;
}
#endif

INCLUDE_ASM("be/beintreward", getCollectiblesMedal__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// Collectible medal targets, one row per peak, one column per eBEMedalID (see docs/unnamed_symbols.md).

// The best medal whose target the character's collectible count on the peak reaches; -1 when none.
int cBERewardInterface::getCollectiblesMedal(int profile, int character, int peak) const
{
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    int count = mission->getCurrentCollectForPeakByChar(profile, static_cast<eBECharacters>(character),
                                                        static_cast<eBEPeakID>(peak));
    for (int medal = 0; medal < 4; medal++) {
        if (count >= D_0045AFE8[peak][medal]) {
            return medal;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintreward", getBigChallengesMedal__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The best medal whose target the number of completed missions reaches, or -1.
int cBERewardInterface::getBigChallengesMedal(int profile, int character, int peak) const
{
    cBEMissionInterface* missions = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    int completed = missions->getNumberCompletedMissionsOnPeakByChar(profile, static_cast<eBECharacters>(character),
                                                                    static_cast<eBEPeakID>(peak));
    for (int medal = 0; medal < 4; medal++) {
        if (completed >= D_0045B018[peak][medal]) {
            return medal;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintreward", getEarningsMedal__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// 1 once the character has earned the peak's target, otherwise -1.
int cBERewardInterface::getEarningsMedal(int profile, int character, int peak) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    unsigned int earned = econ->getTotalMoneyEarned(profile, static_cast<eBECharacters>(character));
    return earned < gEarningsMedalLevel[peak] ? -1 : 1;
}
#endif

INCLUDE_ASM("be/beintreward", calculateBigChallengeMedal__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::calculateBigChallengeMedal(int peak, int count) const
{
    for (int medal = 0; medal < 4; medal++) {
        if (count >= D_0045B018[peak][medal]) {
            return medal;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintreward", calculateEarningMedal__C18cBERewardInterfaceiUi);
#ifdef SKIP_ASM
int cBERewardInterface::calculateEarningMedal(int peak, unsigned int earned) const
{
    return earned < gEarningsMedalLevel[peak] ? -1 : 1;
}
#endif

INCLUDE_ASM("be/beintreward", calculateNextEarningsLevel__C18cBERewardInterfaceii);

#ifdef SKIP_ASM
int cBERewardInterface::calculateNextEarningsLevel(int profile, int character) const
{
    for (int level = 0; level < 3; level++) {
        eBEMedalID medal = static_cast<eBEMedalID>(getEarningsMedal(profile, character, level));
        if (!isBetterMedal(kMEDAL_NONE, medal)) {
            return gEarningsMedalLevel[level];
        }
    }
    return 0;
}
#endif

// The collectibles needed for each medal, per peak (see docs/unnamed_symbols.md).

INCLUDE_ASM("be/beintreward", calculateNextCollectiblesLevel__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The smallest target among the medals better than the one already won, or 0.
int cBERewardInterface::calculateNextCollectiblesLevel(int profile, int character, int peak) const
{
    eBEMedalID medal = static_cast<eBEMedalID>(getCollectiblesMedal(profile, character, peak));
    int target = 0;
    for (int level = 0; level < 4; level++) {
        if (isBetterMedal(medal, static_cast<eBEMedalID>(level))) {
            if (target == 0 || D_0045AFE8[peak][level] < target) {
                target = D_0045AFE8[peak][level];
            }
        }
    }
    return target;
}
#endif

INCLUDE_ASM("be/beintreward", calculateNextBigChallengesLevel__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The lowest count needed for any medal better than the one already won; 0 when there is none.
int cBERewardInterface::calculateNextBigChallengesLevel(int profile, int character, int peak) const
{
    int medal = getBigChallengesMedal(profile, character, peak);
    int level = 0;
    for (int i = 0; i < 4; i++) {
        if (isBetterMedal(static_cast<eBEMedalID>(medal), static_cast<eBEMedalID>(i))) {
            if (level == 0 || D_0045B018[peak][i] < level) {
                level = D_0045B018[peak][i];
            }
        }
    }
    return level;
}
#endif

INCLUDE_ASM("be/beintreward", clearUserAwards__C18cBERewardInterface);
#ifdef SKIP_ASM
// Clears the awards, finds the next medal levels for player one's rider and forgets the last event's result.
void cBERewardInterface::clearUserAwards() const
{
    D_004C3EF0.clear();

    int profile = 0;
    int character = cBELibrary::getCharacterID(cBELibrary::getRiderIndex(profile));

    D_004A1260 = calculateNextEarningsLevel(profile, character);
    for (int peak = 0; peak < 3; peak++) {
        D_00440F48[peak] = calculateNextCollectiblesLevel(profile, character, peak);
    }
    for (int i = 0; i < 3; i++) {
        D_00440F58[i] = calculateNextBigChallengesLevel(profile, character, i);
    }

    instance->mLastEventCashReward = 0;
    instance->mLastEventMedal = kMEDAL_NONE;
}
#endif

INCLUDE_ASM("be/beintreward", getUserAwards__C18cBERewardInterface);
#ifdef SKIP_ASM
const cBEUserAwards* cBERewardInterface::getUserAwards() const
{
    return &D_004C3EF0;
}
#endif

INCLUDE_ASM("be/beintreward", getTotalNumUserAwards__C18cBERewardInterface);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumUserAwards() const
{
    return D_004C3EF0.getTotalNumAwards();
}
#endif

INCLUDE_ASM("be/beintreward", getAwardedCash__C18cBERewardInterface);
#ifdef SKIP_ASM
unsigned int cBERewardInterface::getAwardedCash() const
{
    return D_004C3EF0.mCash;
}
#endif

INCLUDE_ASM("be/beintreward", func_00158F60);

INCLUDE_ASM("be/beintreward", getAwardTrophyCategory__C18cBERewardInterfaceii9eBEPeakID11eBETrophyID);

INCLUDE_ASM("be/beintreward", awardUserTrophy__C18cBERewardInterfaceii9eBEPeakID11eBETrophyID);
#ifdef SKIP_ASM
void cBERewardInterface::awardUserTrophy(int profile, int character, eBEPeakID peak, eBETrophyID trophy) const
{
    int award = getAwardTrophyCategory(profile, character, peak, trophy);
    if (!isAwardReceived(profile, character, award)) {
        awardUser(profile, character, award);
    }
}
#endif

INCLUDE_ASM("be/beintreward", func_001591E8);

INCLUDE_ASM("be/beintreward", awardUserCash__C18cBERewardInterfaceiUi);
#ifdef SKIP_ASM
void cBERewardInterface::awardUserCash(int aiIndex, unsigned int cash) const
{
    int profile = cBELibrary::getProfileIndex(aiIndex);
    int character = cBELibrary::getCharacterID(aiIndex);
    awardUserCash(profile, character, cash);
}
#endif

INCLUDE_ASM("be/beintreward", awardUserCash__C18cBERewardInterfaceiiUi);

INCLUDE_ASM("be/beintreward", awardUserCollectible__C18cBERewardInterfaceii);

INCLUDE_ASM("be/beintreward", func_00159B08__18cBERewardInterfaceii);

INCLUDE_ASM("be/beintreward", func_00159C68__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
void cBERewardInterface::func_00159C68(int aiIndex, int award) const
{
    int profile = cBELibrary::getProfileIndex(aiIndex);
    int character = cBELibrary::getCharacterID(aiIndex);
    awardUser(profile, character, award);
}
#endif

INCLUDE_ASM("be/beintreward", awardUser__C18cBERewardInterfaceiii);

INCLUDE_ASM("be/beintreward", isAwardReceived__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isAwardReceived(int profile, int character, int award) const
{
    return isBitSet(award, cBELibrary::getCareer(profile, character).UnknownF28);
}
#endif

INCLUDE_ASM("be/beintreward", isBitSet__C18cBERewardInterfaceiPCUc);
#ifdef SKIP_ASM
bool cBERewardInterface::isBitSet(int bit, const unsigned char* bits) const
{
    unsigned int byteIndex = static_cast<unsigned int>(bit) >> 3;
    int shift = bit % 8;
    return (bits[byteIndex] >> shift) & 1;
}
#endif

INCLUDE_ASM("be/beintreward", setBit__C18cBERewardInterfaceiPUc);
#ifdef SKIP_ASM
void cBERewardInterface::setBit(int bit, unsigned char* bits) const
{
    unsigned int byteIndex = static_cast<unsigned int>(bit) >> 3;
    int shift = bit % 8;
    bits[byteIndex] |= 1 << shift;
}
#endif

INCLUDE_ASM("be/beintreward", getTrackPeakID__C18cBERewardInterfacei);
#ifdef SKIP_ASM
eBEPeakID cBERewardInterface::getTrackPeakID(int location) const
{
    return cBELibrary::locationDB[location].segmentID;
}
#endif

INCLUDE_ASM("be/beintreward", func_0015A3B8);

INCLUDE_ASM("be/beintreward", getDB__18cBERewardInterface);
#ifdef SKIP_ASM
// The reward table (see docs/unnamed_symbols.md).

cBERewardDB* cBERewardInterface::getDB()
{
    return &D_004C3E98;
}
#endif
