#include "common.h"
#include "be/bedbprofile.h"
#include "be/beintmission.h"
#include "bx/memman.h"
#include "be/beintecon.h"
#include "be/beintreward.h"
#include "be/belibrary.h"
#include "be/be.h"
#include "be/beintscore.h"
#include "be/beintbolt.h"
#include "bx/bxutil.h"
#include "be/beintecon.h"
#include "fe/festatecharequip.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "sound/musicsys.h"

#ifdef SKIP_ASM
// The medal target tables (see docs/unnamed_symbols.md).
extern const int gCollectiblesMedalLevel[][4];
extern const int gBigChallengesMedalLevel[][4];
extern const int gEarningsMedalLevel[];

// [peak][trophy] the events that count towards a trophy (mGameEvent and mLocationID).
extern const tEventLocationInfo gMedalsInfo[3][4][5];
#endif

// The next collectibles and big challenges counts that earn a reward (0: none left).
int gNextCollectiblesLimit[3] = { 0, 0, 0 };
int gNextBigChallengesLimit[3] = { 0, 0, 0 };

INCLUDE_ASM("be/beintreward", getThis__18cBERewardInterface);
#ifdef SKIP_ASM
cBERewardInterface* cBERewardInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BERewardInt", 0, 0) cBERewardInterface;
        instance->bIsActive = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintreward", loadRewards__18cBERewardInterface);
#ifdef SKIP_ASM
void cBERewardInterface::loadRewards()
{
    cBELibrary::rewardDB.init(true);
}
#endif

INCLUDE_ASM("be/beintreward", isRewardsLoaded__C18cBERewardInterface);
#ifdef SKIP_ASM
bool cBERewardInterface::isRewardsLoaded() const
{
    return cBELibrary::rewardDB.mRewardFileIndex == -1 && cBELibrary::rewardDB.mpRewardsFile != 0;
}
#endif

INCLUDE_ASM("be/beintreward", isBetterMedal__C18cBERewardInterface10eBEMedalIDT1);
#ifdef SKIP_ASM
// Gold is the lowest value, so a better medal compares lower; any medal beats none.
bool cBERewardInterface::isBetterMedal(eBEMedalID oldMedal, eBEMedalID newMedal) const
{
    if (newMedal == kMEDAL_NONE) {
        return false;
    }
    if (oldMedal == kMEDAL_NONE) {
        return true;
    }
    return newMedal < oldMedal;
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

INCLUDE_ASM("be/beintreward", pickUnownedBolt__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// Category 0 tests bit 0x100 as the second byte of the flags: probably a bit-field in the real record.
int cBERewardInterface::pickUnownedBolt(int profile, int character, int category) const
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    cBEBoltDB* db = cBEBoltInterface::getBoltDB();
    int total = db->getNumCharBolts(character);
    tCharBolt* bolts = db->getCharBolts(character);
    int count = 0;
    tCharBolt* bolt = bolts;
    for (int i = 0; i < total; i++, bolt++) {
        if (category == 0 && (reinterpret_cast<unsigned char*>(&bolt->Flags)[1] & 1)) {
            if (!(career.findSlot(bolt->BoltID)->Flags & 2)) {
                count++;
            }
        } else if (category == 1 && (bolt->Flags & 0x200)) {
            if (!(career.findSlot(bolt->BoltID)->Flags & 2)) {
                count++;
            }
        } else if (category == 2 && (bolt->Flags & 0x400)) {
            if (!(career.findSlot(bolt->BoltID)->Flags & 2)) {
                count++;
            }
        }
    }
    if (count > 0) {
        int pick = BXrand() % count;
        bolt = db->getCharBolts(character);
        for (int j = 0; j < total; j++, bolt++) {
            if (category == 0 && (reinterpret_cast<unsigned char*>(&bolt->Flags)[1] & 1)) {
                int id = bolt->BoltID;
                if (!(career.findSlot(id)->Flags & 2)) {
                    if (--pick < 0) {
                        return id;
                    }
                }
            } else if (category == 1 && (bolt->Flags & 0x200)) {
                int id = bolt->BoltID;
                if (!(career.findSlot(id)->Flags & 2)) {
                    if (--pick < 0) {
                        return id;
                    }
                }
            } else if (category == 2 && (bolt->Flags & 0x400)) {
                int id = bolt->BoltID;
                if (!(career.findSlot(id)->Flags & 2)) {
                    if (--pick < 0) {
                        return id;
                    }
                }
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintreward", getNumUnownedBolts__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumUnownedBolts(int profile, int character) const
{
    cBEProfileLib& career = cBELibrary::getCareer(profile, character);
    cBEBoltDB* db = cBEBoltInterface::getBoltDB();
    int total = db->getNumCharBolts(character);
    tCharBolt* bolts = db->getCharBolts(character);
    int count = 0;
    tCharBolt* bolt = bolts;
    for (int i = 0; i < total; i++, bolt++) {
        if (bolt->Flags & 0x800) {
            if (!(career.findSlot(bolt->BoltID)->Flags & 2)) {
                count++;
            }
        }
    }
    if (count > 0) {
        int pick = BXrand() % count;
        bolt = db->getCharBolts(character);
        for (int j = 0; j < total; j++, bolt++) {
            if (bolt->Flags & 0x800) {
                int id = bolt->BoltID;
                if (!(career.findSlot(id)->Flags & 2)) {
                    if (--pick < 0) {
                        return id;
                    }
                }
            }
        }
    }
    return -1;
}
#endif

INCLUDE_RODATA("be/beintreward", D_0045A938);

INCLUDE_ASM("be/beintreward", getRandomLockedRewardIndex__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
int cBERewardInterface::getRandomLockedRewardIndex(int iProfileIndex, int iCharacterID, int rewardType) const
{
    int total = getTotalNumRewards(rewardType);
    int index = -1;
    int owned = getNumOwnedRewards(iProfileIndex, iCharacterID, rewardType);
    if (owned >= total) {
        return -1;
    }
    {
        int pick = BXrand() % (total - owned);
        cBEProfileLib& career = cBELibrary::getCareer(iProfileIndex, iCharacterID);
        char* pOwnedBits = 0;
        switch (rewardType) {
        case 3:
            pOwnedBits = career.bPosters;
            break;
        case 4:
            pOwnedBits = career.bTradingCards;
            break;
        case 5:
            pOwnedBits = career.bConceptArts;
            break;
        case 6:
            pOwnedBits = career.bVideos;
            break;
        case 7:
            pOwnedBits = career.bToys;
            break;
        }
        int i = 0;
        do {
            for (int bit = 0; bit < 8; bit++) {
                if (!((pOwnedBits[i] >> bit) & 1)) {
                    if (pick == 0) {
                        index = i * 8 + bit;
                        break;
                    }
                    pick--;
                }
            }
            i++;
        } while (index < 0);
    }
    return index;
}
#endif

INCLUDE_ASM("be/beintreward", getTotalNumRewards__C18cBERewardInterfacei);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumRewards(int rewardType) const
{
    switch (rewardType) {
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

INCLUDE_ASM("be/beintreward", getTotalNumSongs__C18cBERewardInterface);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumSongs() const
{
    return cAudioInterface::bxAudio()->GetMusicSys()->mNumFESongs;
}
#endif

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
int cBERewardInterface::countOwnedRewards(int nRewards, const char* flags) const
{
    int owned = 0;
    int index = 0;
    while (index < nRewards) {
        char bits = *flags++;
        for (int bit = 0; bit < 8 && index < nRewards; bit++) {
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
void cBERewardInterface::markRewardOwned(int rewardIndex, char* flags) const
{
    unsigned int byteIndex = (unsigned int)rewardIndex >> 3;
    int bit = rewardIndex % 8;
    flags[byteIndex] |= 1 << bit;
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
int cBERewardInterface::getNumOwnedRewards(int iProfileIndex, int iCharacterID, int rewardType) const
{
    switch (rewardType) {
    case 3:
        return getNumOwnedPosters(iProfileIndex, iCharacterID);
    case 4:
        return getNumOwnedTradingCards(iProfileIndex, iCharacterID);
    case 5:
        return getNumOwnedConceptArts(iProfileIndex, iCharacterID);
    case 6:
        return getNumOwnedVideos(iProfileIndex, iCharacterID);
    case 7:
        return getNumOwnedToys(iProfileIndex, iCharacterID);
    case 8:
        return getNumOwnedCheatChars(iProfileIndex, iCharacterID);
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedPosters__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedPosters(int iProfileIndex, int iCharacterID) const
{
    cBEProfileLib& record = cBELibrary::getCareer(iProfileIndex, iCharacterID);
    return countOwnedRewards(getDB()->mNumPosters, record.bPosters);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedTradingCards__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedTradingCards(int iProfileIndex, int iCharacterID) const
{
    cBEProfileLib& record = cBELibrary::getCareer(iProfileIndex, iCharacterID);
    return countOwnedRewards(getDB()->mNumTradingCards, record.bTradingCards);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedConceptArts__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedConceptArts(int iProfileIndex, int iCharacterID) const
{
    cBEProfileLib& record = cBELibrary::getCareer(iProfileIndex, iCharacterID);
    return countOwnedRewards(getDB()->mNumConceptArts, record.bConceptArts);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedToys__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedToys(int iProfileIndex, int iCharacterID) const
{
    cBEProfileLib& record = cBELibrary::getCareer(iProfileIndex, iCharacterID);
    return countOwnedRewards(getDB()->mNumToys, record.bToys);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedVideos__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedVideos(int iProfileIndex, int iCharacterID) const
{
    cBEProfileLib& record = cBELibrary::getCareer(iProfileIndex, iCharacterID);
    return countOwnedRewards(getDB()->mNumVideos, record.bVideos);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedCheatChars__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedCheatChars(int iProfileIndex, int iCharacterID) const
{
    return countOwnedRewards(20, cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID].bCheatChars);
}
#endif

INCLUDE_ASM("be/beintreward", isMountainConquered__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
// All three peaks conquered, and at least 24 highlight levels reached over the 8 challenge types.
bool cBERewardInterface::isMountainConquered(int iProfileIndex, int iCharacterID) const
{
    for (int peak = 0; peak < 3; peak++) {
        if (!isPeakConquered(iProfileIndex, iCharacterID, peak)) {
            return false;
        }
    }
    cBEScoreInterface* pScoreInt = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    int currentHighlights = 0;
    for (int challenge = 0; challenge < 8; challenge++) {
        currentHighlights += pScoreInt->getCurrentHighlightLevel(challenge);
    }
    return currentHighlights >= 24;
}
#endif

INCLUDE_ASM("be/beintreward", isMountainCompleted__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
// A mountain is completed when all three of its peaks are.
bool cBERewardInterface::isMountainCompleted(int iProfileIndex, int iCharacterID) const
{
    for (int peak = 0; peak < 3; peak++) {
        if (!isPeakCompleted(iProfileIndex, iCharacterID, peak)) {
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("be/beintreward", isPeakConquered__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The events of each peak's four trophies.

// A peak is conquered with gold or silver in its events (any medal on tracks 4 to 11) and the best medal for
// both collectibles and big challenges. The fourth trophy doesn't count.
bool cBERewardInterface::isPeakConquered(int iProfileIndex, int iCharacterID, int peakID) const
{
    for (int trophy = 0; trophy < 4; trophy++) {
        for (int i = 0; i < 5; i++) {
            int track = gMedalsInfo[peakID][trophy][i].mGameEvent;
            int kind = gMedalsInfo[peakID][trophy][i].mLocationID;
            if (track < 0) {
                break;
            }
            if (trophy == 3) {
                continue;
            }
            if (trophy == 2) {
                if (getCollectiblesMedal(iProfileIndex, iCharacterID, peakID) != kMEDAL_PLATINUM) {
                    return false;
                }
                if (getBigChallengesMedal(iProfileIndex, iCharacterID, peakID) != kMEDAL_PLATINUM) {
                    return false;
                }
            } else {
                int medal = getTrackMedal(iProfileIndex, iCharacterID, track, kind);
                if (track >= 4 && track <= 11) {
                    if (!isBetterMedal(kMEDAL_NONE, static_cast<eBEMedalID>(medal))) {
                        return false;
                    }
                } else if (medal != kMEDAL_PLATINUM && medal != kMEDAL_GOLD) {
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
bool cBERewardInterface::isPeakCompleted(int iProfileIndex, int iCharacterID, int peakID) const
{
    for (int i = 0; i < 4; i++) {
        if (!isTrophyOwned(iProfileIndex, iCharacterID, peakID, i)) {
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
        return cBELibrary::profileLib[profile].charProfile[character].bPeak2Locked;
    }
    if (peak == 2) {
        return cBELibrary::profileLib[profile].charProfile[character].bPeak3Locked;
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintreward", isTrophyOwned__C18cBERewardInterfaceiiii);
#ifdef SKIP_ASM
// The first two trophies need a medal in each of their events, the third a collectibles and a big challenges
// medal, and the fourth an earnings medal.
bool cBERewardInterface::isTrophyOwned(int iProfileIndex, int iCharacterID, int peakID, int trophyID) const
{
    switch (trophyID) {
    case 0:
    case 1:
        for (int i = 0; i < 5; i++) {
            int track = gMedalsInfo[peakID][trophyID][i].mGameEvent;
            int kind = gMedalsInfo[peakID][trophyID][i].mLocationID;
            if (track < 0) {
                break;
            }
            if (!isBetterMedal(kMEDAL_NONE,
                               static_cast<eBEMedalID>(getTrackMedal(iProfileIndex, iCharacterID, track, kind)))) {
                return false;
            }
        }
        return true;
    case 2:
        return isBetterMedal(kMEDAL_NONE, static_cast<eBEMedalID>(getCollectiblesMedal(iProfileIndex, iCharacterID, peakID)))
            && isBetterMedal(kMEDAL_NONE, static_cast<eBEMedalID>(getBigChallengesMedal(iProfileIndex, iCharacterID, peakID)));
    case 3:
        return isBetterMedal(kMEDAL_NONE, static_cast<eBEMedalID>(getEarningsMedal(iProfileIndex, iCharacterID, peakID)));
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintreward", isPosterOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isPosterOwned(int profile, int character, int index) const
{
    return isRewardOwned(index, cBELibrary::profileLib[profile].charProfile[character].bPosters);
}
#endif

INCLUDE_ASM("be/beintreward", isTradingCardOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isTradingCardOwned(int profile, int character, int index) const
{
    return isRewardOwned(index, cBELibrary::profileLib[profile].charProfile[character].bTradingCards);
}
#endif

INCLUDE_ASM("be/beintreward", isConceptArtOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isConceptArtOwned(int profile, int character, int index) const
{
    return isRewardOwned(index, cBELibrary::profileLib[profile].charProfile[character].bConceptArts);
}
#endif

INCLUDE_ASM("be/beintreward", isToyOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isToyOwned(int profile, int character, int index) const
{
    return isRewardOwned(index, cBELibrary::profileLib[profile].charProfile[character].bToys);
}
#endif

INCLUDE_ASM("be/beintreward", isVideoOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isVideoOwned(int profile, int character, int index) const
{
    return isRewardOwned(index, cBELibrary::profileLib[profile].charProfile[character].bVideos);
}
#endif

INCLUDE_ASM("be/beintreward", isSongInPlayList__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// Sits between isVideoOwned and isCheatCharOwned, where isSongOwned would go, but it tests the bits at 0xF78
// (what getPlayList returns), not the owned bits that buySong sets, so it keeps a placeholder name.
bool cBERewardInterface::isSongInPlayList(int profile, int character, int song) const
{
    cBEProfileLib& record = cBELibrary::getCareer(profile, character);
    return (*reinterpret_cast<unsigned long*>(record.iPlayList) >> song) & 1;
}
#endif

INCLUDE_ASM("be/beintreward", isCheatCharOwned__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// Cheat character IDs start at 10.
bool cBERewardInterface::isCheatCharOwned(int profile, int character, int cheatChar) const
{
    return isRewardOwned(cheatChar - 10, cBELibrary::profileLib[profile].charProfile[character].bCheatChars);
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
int cBERewardInterface::buyPoster(int iProfileIndex, int iCharacterID, int rewardIndex, bool payForIt) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(rewardIndex, cBELibrary::getCareer(iProfileIndex, iCharacterID).bPosters);
    if (payForIt) {
        econ->reduceMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID), getDB()->getPoster(rewardIndex)->getCost());
    }
    if (getNumOwnedPosters(iProfileIndex, iCharacterID) == getTotalNumPosters()) {
        buyCheatChar(iProfileIndex, iCharacterID, 20, false);
    }
    return econ->getMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID));
}
#endif

INCLUDE_ASM("be/beintreward", buyTradingCard__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
int cBERewardInterface::buyTradingCard(int iProfileIndex, int iCharacterID, int rewardIndex, bool payForIt) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(rewardIndex, cBELibrary::getCareer(iProfileIndex, iCharacterID).bTradingCards);
    if (payForIt) {
        econ->reduceMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID),
            getDB()->getTradingCard(rewardIndex)->getCost());
    }
    if (getNumOwnedTradingCards(iProfileIndex, iCharacterID) == getTotalNumTradingCards()) {
        buyCheatChar(iProfileIndex, iCharacterID, 17, false);
    }
    return econ->getMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID));
}
#endif

INCLUDE_ASM("be/beintreward", buyConceptArt__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
int cBERewardInterface::buyConceptArt(int iProfileIndex, int iCharacterID, int rewardIndex, bool payForIt) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(rewardIndex, cBELibrary::getCareer(iProfileIndex, iCharacterID).bConceptArts);
    if (payForIt) {
        econ->reduceMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID),
            getDB()->getConceptArt(rewardIndex)->getCost());
    }
    if (getNumOwnedConceptArts(iProfileIndex, iCharacterID) == getTotalNumConceptArts()) {
        buyCheatChar(iProfileIndex, iCharacterID, 22, false);
    }
    return econ->getMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID));
}
#endif

INCLUDE_ASM("be/beintreward", buyToy__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
int cBERewardInterface::buyToy(int iProfileIndex, int iCharacterID, int rewardIndex, bool payForIt) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(rewardIndex, cBELibrary::getCareer(iProfileIndex, iCharacterID).bToys);
    if (payForIt) {
        econ->reduceMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID), getDB()->getToy(rewardIndex)->getCost());
    }
    if (getNumOwnedToys(iProfileIndex, iCharacterID) == getTotalNumToys()) {
        buyCheatChar(iProfileIndex, iCharacterID, 19, false);
    }
    return econ->getMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID));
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
int cBERewardInterface::buySong(int iProfileIndex, int iCharacterID, int songIndex, bool payForIt) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    cBELibrary::getCareer(iProfileIndex, iCharacterID).iOwnedSongList |= static_cast<unsigned long>(1) << songIndex;
    if (payForIt) {
        econ->reduceMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID), 5000);
    }
    return econ->getMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID));
}
#endif

INCLUDE_ASM("be/beintreward", buyCheatChar__C18cBERewardInterfaceiiib);
#ifdef SKIP_ASM
// Cheat character IDs start at 10.
int cBERewardInterface::buyCheatChar(int iProfileIndex, int iCharacterID, int cheatCharID, bool payForIt) const
{
    int index = cheatCharID - 10;
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    markRewardOwned(index, cBELibrary::getCareer(iProfileIndex, iCharacterID).bCheatChars);
    if (payForIt) {
        econ->reduceMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID),
                          getDB()->getCheatChar(index)->getCost());
    }
    return econ->getMoney(iProfileIndex, static_cast<eBECharacters>(iCharacterID));
}
#endif

INCLUDE_ASM("be/beintreward", getRadioMode__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getRadioMode(int iProfileIndex, int iCharacterID) const
{
    return cBELibrary::getCareer(iProfileIndex, iCharacterID).mRadioMode;
}
#endif

INCLUDE_ASM("be/beintreward", getOwnedSongList__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
unsigned long cBERewardInterface::getOwnedSongList(int iProfileIndex, int iCharacterID) const
{
    cBEProfileLib& record = cBELibrary::getCareer(iProfileIndex, iCharacterID);
    return record.iOwnedSongList;
}
#endif

INCLUDE_ASM("be/beintreward", getPlayList__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
unsigned long cBERewardInterface::getPlayList(int iProfileIndex, int iCharacterID) const
{
    cBEProfileLib& record = cBELibrary::getCareer(iProfileIndex, iCharacterID);
    return *reinterpret_cast<unsigned long*>(record.iPlayList);
}
#endif

INCLUDE_ASM("be/beintreward", getNumOwnedSongs__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumOwnedSongs(int profile, int character) const
{
    return countOwnedRewards(64, reinterpret_cast<const char*>(&cBELibrary::profileLib[profile].charProfile[character].iOwnedSongList));
}
#endif

INCLUDE_ASM("be/beintreward", getNumSongsInPlayList__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::getNumSongsInPlayList(int iProfileIndex, int iCharacterID) const
{
    return countOwnedRewards(64, cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID].iPlayList);
}
#endif

INCLUDE_ASM("be/beintreward", setRadioMode__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
void cBERewardInterface::setRadioMode(int iProfileIndex, int iCharacterID, int radioMode) const
{
    cBELibrary::getCareer(iProfileIndex, iCharacterID).mRadioMode = radioMode;
}
#endif

INCLUDE_ASM("be/beintreward", setOwnedSongList__C18cBERewardInterfaceiiUl);
#ifdef SKIP_ASM
void cBERewardInterface::setOwnedSongList(int iProfileIndex, int iCharacterID, unsigned long iOwnedSongList) const
{
    cBELibrary::getCareer(iProfileIndex, iCharacterID).iOwnedSongList = iOwnedSongList;
}
#endif

INCLUDE_ASM("be/beintreward", setPlayList__C18cBERewardInterfaceiiUl);
#ifdef SKIP_ASM
void cBERewardInterface::setPlayList(int iProfileIndex, int iCharacterID, unsigned long iPlayList) const
{
    *reinterpret_cast<unsigned long*>(cBELibrary::getCareer(iProfileIndex, iCharacterID).iPlayList) = iPlayList;
}
#endif

INCLUDE_ASM("be/beintreward", getCollectibleMedalTarget__18cBERewardInterfacei10eBEMedalID);
#ifdef SKIP_ASM
// Per location, the target for each medal (see docs/unnamed_symbols.md).
extern const int gCollectiblesMedalLevel[][4];

int cBERewardInterface::getCollectibleMedalTarget(int peakID, eBEMedalID medal)
{
    return gCollectiblesMedalLevel[peakID][medal];
}
#endif

INCLUDE_ASM("be/beintreward", getChallengesMedalTarget__18cBERewardInterfacei10eBEMedalID);
#ifdef SKIP_ASM
// Per location, the target for each medal (see docs/unnamed_symbols.md).
extern const int gBigChallengesMedalLevel[][4];

int cBERewardInterface::getChallengesMedalTarget(int peakID, eBEMedalID medal)
{
    return gBigChallengesMedalLevel[peakID][medal];
}
#endif

INCLUDE_ASM("be/beintreward", getEarningsTarget__18cBERewardInterfacei);
#ifdef SKIP_ASM
extern const int gEarningsMedalLevel[];

int cBERewardInterface::getEarningsTarget(int peakID)
{
    return gEarningsMedalLevel[peakID];
}
#endif

INCLUDE_ASM("be/beintreward", calculateCollectibleMedal__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::calculateCollectibleMedal(int peak, int count) const
{
    for (int medal = 0; medal < 4; medal++) {
        if (count >= gCollectiblesMedalLevel[peak][medal]) {
            return medal;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintreward", getTrackMedal__C18cBERewardInterfaceiiii);
#ifdef SKIP_ASM
int cBERewardInterface::getTrackMedal(int iProfileIndex, int iCharacterID, int eventID, int location) const
{
    // The career record starts with the PSP's cBECharProfileDB part, which holds the score tables.
    cBECharProfileDB* profile = reinterpret_cast<cBECharProfileDB*>(&cBELibrary::getCareer(iProfileIndex, iCharacterID));
    tBETrackScore* score =
        profile->getScoreStats(static_cast<eBELocationID>(location), static_cast<eBEGameEvent>(eventID));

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
int cBERewardInterface::getCollectiblesMedal(int iProfileIndex, int iCharacterID, int peakID) const
{
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    int count = mission->getCurrentCollectForPeakByChar(iProfileIndex, static_cast<eBECharacters>(iCharacterID),
                                                        static_cast<eBEPeakID>(peakID));
    for (int medal = 0; medal < 4; medal++) {
        if (count >= gCollectiblesMedalLevel[peakID][medal]) {
            return medal;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintreward", getBigChallengesMedal__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The best medal whose target the number of completed missions reaches, or -1.
int cBERewardInterface::getBigChallengesMedal(int iProfileIndex, int iCharacterID, int peakID) const
{
    cBEMissionInterface* missions = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    int completed = missions->getNumberCompletedMissionsOnPeakByChar(iProfileIndex, static_cast<eBECharacters>(iCharacterID),
                                                                    static_cast<eBEPeakID>(peakID));
    for (int medal = 0; medal < 4; medal++) {
        if (completed >= gBigChallengesMedalLevel[peakID][medal]) {
            return medal;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintreward", getEarningsMedal__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// 1 once the character has earned the peak's target, otherwise -1.
int cBERewardInterface::getEarningsMedal(int iProfileIndex, int iCharacterID, int peakID) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    unsigned int earned = econ->getTotalMoneyEarned(iProfileIndex, static_cast<eBECharacters>(iCharacterID));
    return earned < gEarningsMedalLevel[peakID] ? -1 : 1;
}
#endif

INCLUDE_ASM("be/beintreward", calculateBigChallengeMedal__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
int cBERewardInterface::calculateBigChallengeMedal(int peak, int count) const
{
    for (int medal = 0; medal < 4; medal++) {
        if (count >= gBigChallengesMedalLevel[peak][medal]) {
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
int cBERewardInterface::calculateNextEarningsLevel(int iProfileIndex, int iCharacterID) const
{
    for (int level = 0; level < 3; level++) {
        eBEMedalID medal = static_cast<eBEMedalID>(getEarningsMedal(iProfileIndex, iCharacterID, level));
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
int cBERewardInterface::calculateNextCollectiblesLevel(int iProfileIndex, int iCharacterID, int peakID) const
{
    eBEMedalID medal = static_cast<eBEMedalID>(getCollectiblesMedal(iProfileIndex, iCharacterID, peakID));
    int target = 0;
    for (int level = 0; level < 4; level++) {
        if (isBetterMedal(medal, static_cast<eBEMedalID>(level))) {
            if (target == 0 || gCollectiblesMedalLevel[peakID][level] < target) {
                target = gCollectiblesMedalLevel[peakID][level];
            }
        }
    }
    return target;
}
#endif

INCLUDE_ASM("be/beintreward", calculateNextBigChallengesLevel__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
// The lowest count needed for any medal better than the one already won; 0 when there is none.
int cBERewardInterface::calculateNextBigChallengesLevel(int iProfileIndex, int iCharacterID, int peakID) const
{
    int medal = getBigChallengesMedal(iProfileIndex, iCharacterID, peakID);
    int level = 0;
    for (int i = 0; i < 4; i++) {
        if (isBetterMedal(static_cast<eBEMedalID>(medal), static_cast<eBEMedalID>(i))) {
            if (level == 0 || gBigChallengesMedalLevel[peakID][i] < level) {
                level = gBigChallengesMedalLevel[peakID][i];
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
    cBELibrary::userAwards.clear();

    int profile = 0;
    int character = cBELibrary::getCharacterID(cBELibrary::getRiderIndex(profile));

    gNextEarningsLimit = calculateNextEarningsLevel(profile, character);
    for (int peak = 0; peak < 3; peak++) {
        gNextCollectiblesLimit[peak] = calculateNextCollectiblesLevel(profile, character, peak);
    }
    for (int i = 0; i < 3; i++) {
        gNextBigChallengesLimit[i] = calculateNextBigChallengesLevel(profile, character, i);
    }

    instance->mLastEventCashReward = 0;
    instance->mLastEventMedal = kMEDAL_NONE;
}
#endif

INCLUDE_ASM("be/beintreward", getUserAwards__C18cBERewardInterface);
#ifdef SKIP_ASM
const cBEUserAwards* cBERewardInterface::getUserAwards() const
{
    return &cBELibrary::userAwards;
}
#endif

INCLUDE_ASM("be/beintreward", getTotalNumUserAwards__C18cBERewardInterface);
#ifdef SKIP_ASM
int cBERewardInterface::getTotalNumUserAwards() const
{
    return cBELibrary::userAwards.getTotalNumAwards();
}
#endif

INCLUDE_ASM("be/beintreward", getAwardedCash__C18cBERewardInterface);
#ifdef SKIP_ASM
unsigned int cBERewardInterface::getAwardedCash() const
{
    return cBELibrary::userAwards.mCash;
}
#endif

INCLUDE_ASM("be/beintreward", awardUserPeakPass__C18cBERewardInterfaceiii9eBEPeakID);
#ifdef SKIP_ASM
void cBERewardInterface::awardUserPeakPass(int iProfileIndex, int iCharacterID, int awardCategory, eBEPeakID peakID) const
{
    cBEUserAwards& pAwards = cBELibrary::userAwards;
    switch (peakID) {
    case kPEAK_1:
        break;
    case kPEAK_3: {
        bool locked3 = cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID].bPeak3Locked;
        if (locked3) {
            cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID].bPeak3Locked = 0;
            pAwards.setAward(awardCategory, 2, iCharacterID * 3 + 2);
        }
        }
        // fall through
    case kPEAK_2: {
        bool locked2 = cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID].bPeak2Locked;
        if (locked2) {
            cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID].bPeak2Locked = 0;
            pAwards.setAward(awardCategory, 2, iCharacterID * 3 + 1);
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("be/beintreward", getAwardTrophyCategory__C18cBERewardInterfaceii9eBEPeakID11eBETrophyID);
#ifdef SKIP_ASM
int cBERewardInterface::getAwardTrophyCategory(int iProfileIndex, int iCharacterID, eBEPeakID peakID, eBETrophyID trophyID) const
{
    int awardCategory = -1;
    switch (trophyID) {
    case 0:
        if (peakID == kPEAK_1) {
            awardCategory = 5;
        } else if (peakID == kPEAK_2) {
            awardCategory = 6;
        } else if (peakID == kPEAK_3) {
            awardCategory = 7;
        }
        break;
    case 1:
        if (peakID == kPEAK_1) {
            awardCategory = 8;
        } else if (peakID == kPEAK_2) {
            awardCategory = 9;
        } else if (peakID == kPEAK_3) {
            awardCategory = 10;
        }
        break;
    case 2:
        if (peakID == kPEAK_1) {
            awardCategory = 11;
        } else if (peakID == kPEAK_2) {
            awardCategory = 12;
        } else if (peakID == kPEAK_3) {
            awardCategory = 13;
        }
        break;
    case 3:
        if (peakID == kPEAK_1) {
            awardCategory = 14;
        } else if (peakID == kPEAK_2) {
            awardCategory = 15;
        } else if (peakID == kPEAK_3) {
            awardCategory = 16;
        }
        break;
    }
    return awardCategory;
}
#endif

INCLUDE_ASM("be/beintreward", awardUserTrophy__C18cBERewardInterfaceii9eBEPeakID11eBETrophyID);
#ifdef SKIP_ASM
void cBERewardInterface::awardUserTrophy(int iProfileIndex, int iCharacterID, eBEPeakID peakID, eBETrophyID trophyID) const
{
    int awardCategory = getAwardTrophyCategory(iProfileIndex, iCharacterID, peakID, trophyID);
    if (!isAwardReceived(iProfileIndex, iCharacterID, awardCategory)) {
        awardUser(iProfileIndex, iCharacterID, awardCategory);
    }
}
#endif

INCLUDE_ASM("be/beintreward", calculateUserTrackMedalRewards__C18cBERewardInterfaceii12eBEGameEvent13eBELocationID10eBEMedalID);
#ifdef SKIP_ASM
void cBERewardInterface::calculateUserTrackMedalRewards(int profile, int character, eBEGameEvent gameEvent,
                                                        eBELocationID location, eBEMedalID medal) const
{
    // The career record starts with the PSP's cBECharProfileDB part, which holds the score tables.
    cBECharProfileDB* record = reinterpret_cast<cBECharProfileDB*>(&cBELibrary::getCareer(profile, character));
    int award = -1;
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    tBETrackScore* score = record->getScoreStats(location, gameEvent);
    eBETrophyID trophy = getTrackTrophyID(gameEvent, location);
    int peak = getTrackPeakID(location);
    unsigned int cash;
    eBEMedalID best = static_cast<eBEMedalID>(score->BestMedal);

    if (gameEvent == kGAMEEVENT_TIME_PEAK1 || gameEvent == kGAMEEVENT_POINTS_PEAK1) {
        peak = kPEAK_1;
    } else if (gameEvent == kGAMEEVENT_TIME_PEAK2 || gameEvent == kGAMEEVENT_POINTS_PEAK2) {
        peak = kPEAK_2;
    } else if (gameEvent == kGAMEEVENT_TIME_PEAK3 || gameEvent == kGAMEEVENT_POINTS_PEAK3) {
        peak = kPEAK_3;
    }
    cash = econ->getCashReward(medal, location, gameEvent);

    switch (gameEvent) {
    case kGAMEEVENT_RACE:
    case kGAMEEVENT_SLOPESTYLE:
    case kGAMEEVENT_SUPERPIPE:
    case kGAMEEVENT_BIGAIR:
        award = peak + 17;
        break;
    case kGAMEEVENT_RIVALTIME:
        award = peak + 20;
        break;
    case kGAMEEVENT_RIVALPOINTS:
        award = peak + 23;
        break;
    case kGAMEEVENT_TIME_PEAK1:
    case kGAMEEVENT_TIME_PEAK2:
    case kGAMEEVENT_TIME_PEAK3:
        award = peak + 26;
        break;
    case kGAMEEVENT_POINTS_PEAK1:
    case kGAMEEVENT_POINTS_PEAK2:
    case kGAMEEVENT_POINTS_PEAK3:
        award = peak + 29;
        break;
    case kGAMEEVENT_FREERIDE:
    case kGAMEEVENT_MISSION:
        break;
    }

    if (static_cast<unsigned int>(medal) < 2) {
        if (score->iNumGoldOrPlat == 0) {
            awardUser(profile, character, award);
        }
    } else if (gameEvent >= kGAMEEVENT_TIME_PEAK1 && gameEvent <= kGAMEEVENT_POINTS_PEAK3) {
        if (!cBELibrary::raceDB.cGamePath) {
            if (medal == 3) {
                flagPeakEventMessage(peak, gameEvent, 0);
            } else if (medal == 2) {
                flagPeakEventMessage(peak, gameEvent, 1);
            }
        }
    }

    if (isBetterMedal(best, medal)) {
        bool owned = isTrophyOwned(profile, character, peak, trophy);
        awardUserCash(profile, character, cash);
        record->updateMedalStats(location, gameEvent, medal);
        if (isTrophyOwned(profile, character, peak, trophy) && !owned) {
            awardUserTrophy(profile, character, static_cast<eBEPeakID>(peak), trophy);
        }
    } else {
        record->updateMedalStats(location, gameEvent, medal);
        cash >>= 1;
        awardUserCash(profile, character, cash);
    }

    if (isMountainConquered(profile, character) && !isAwardReceived(profile, character, 0)) {
        awardUser(profile, character, 0);
    }

    instance->mLastEventMedal = medal;
    instance->mLastEventCashReward = cash;

    if (isBetterMedal(kMEDAL_NONE, medal)) {
        bool hasRivalEvent = false;
        bool unlockPlayed = true;
        bool unlockCompleted = true;
        for (int i = 0; i < 5; i++) {
            int track = gMedalsInfo[peak][trophy][i].mLocationID;
            int event = gMedalsInfo[peak][trophy][i].mGameEvent;
            if (event == -1) {
                if (!cBELibrary::raceDB.cGamePath) {
                    postPeakForeshadowMessage(peak);
                }
                break;
            }
            if (event >= 4 && event <= 5) {
                hasRivalEvent = true;
                if (!isBetterMedal(kMEDAL_NONE,
                                   static_cast<eBEMedalID>(getTrackMedal(profile, character, event, track)))) {
                    unlockCompleted = false;
                    break;
                }
            } else if (!isBetterMedal(kMEDAL_NONE,
                                      static_cast<eBEMedalID>(getTrackMedal(profile, character, event, track)))) {
                if (!hasRivalEvent) {
                    if (!cBELibrary::raceDB.cGamePath) {
                        postPeakForeshadowMessage(peak);
                    }
                    unlockPlayed = false;
                    unlockCompleted = false;
                }
                break;
            }
        }

        cBEProfileLib* career = reinterpret_cast<cBEProfileLib*>(record);
        if (unlockPlayed) {
            if (trophy == kTROPHY_RACE) {
                if (peak == kPEAK_1) {
                    career->bPeak1TimeRCLocked = 0;
                } else if (peak == kPEAK_2) {
                    career->bPeak2TimeRCLocked = 0;
                } else if (peak == kPEAK_3) {
                    career->bPeak3TimeRCLocked = 0;
                }
            } else {
                if (peak == kPEAK_1) {
                    career->bPeak1FreeRCLocked = 0;
                } else if (peak == kPEAK_2) {
                    career->bPeak2FreeRCLocked = 0;
                } else if (peak == kPEAK_3) {
                    career->bPeak3FreeRCLocked = 0;
                }
            }
            if (!cBELibrary::raceDB.cGamePath) {
                setPeakForeshadowFlags(peak);
            }
        }
        if (unlockCompleted) {
            if (trophy == kTROPHY_RACE) {
                if (peak == kPEAK_1) {
                    career->bPeak1TCLocked = 0;
                } else if (peak == kPEAK_2) {
                    career->bPeak2TCLocked = 0;
                } else if (peak == kPEAK_3) {
                    career->bPeak3TCLocked = 0;
                }
            } else {
                if (peak == kPEAK_1) {
                    career->bPeak1FCLocked = 0;
                } else if (peak == kPEAK_2) {
                    career->bPeak2FCLocked = 0;
                } else if (peak == kPEAK_3) {
                    career->bPeak3FCLocked = 0;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("be/beintreward", awardUserCash__C18cBERewardInterfaceiUi);
#ifdef SKIP_ASM
void cBERewardInterface::awardUserCash(int iRider, unsigned int cash) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    awardUserCash(profile, character, cash);
}
#endif

INCLUDE_ASM("be/beintreward", awardUserCash__C18cBERewardInterfaceiiUi);
#ifdef SKIP_ASM
void cBERewardInterface::awardUserCash(int iProfileIndex, int iCharacterID, unsigned int cash) const
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    cBELibrary::userAwards.mCash += cash;
    if (gNextEarningsLimit != 0
        && econ->getTotalMoneyEarned(iProfileIndex, static_cast<eBECharacters>(iCharacterID)) + cash >= gNextEarningsLimit) {
        bool owned[3];
        for (int i = 0; i < 3; i++) {
            owned[i] = isTrophyOwned(iProfileIndex, iCharacterID, i, kTROPHY_EARNINGS);
        }
        econ->addMoney(iProfileIndex, iCharacterID, cash);
        gNextEarningsLimit = calculateNextEarningsLevel(iProfileIndex, iCharacterID);
        for (int peak = 0; peak < 3; peak++) {
            if (!owned[peak] && isTrophyOwned(iProfileIndex, iCharacterID, peak, kTROPHY_EARNINGS)) {
                awardUserTrophy(iProfileIndex, iCharacterID, static_cast<eBEPeakID>(peak), kTROPHY_EARNINGS);
            }
        }
    } else {
        econ->addMoney(iProfileIndex, iCharacterID, cash);
    }
}
#endif

INCLUDE_ASM("be/beintreward", awardUserCollectible__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
void cBERewardInterface::awardUserCollectible(int iRider, int peakID) const
{
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    int count = mission->getCurrentCollectForPeak(iRider, static_cast<eBEPeakID>(peakID));
    if (gNextCollectiblesLimit[peakID] > 0 && count >= gNextCollectiblesLimit[peakID]) {
        int profile = cBELibrary::getProfileIndex(iRider);
        int character = cBELibrary::getCharacterID(iRider);
        bool owned = isTrophyOwned(profile, character, peakID, kTROPHY_EXPLORE);
        gNextCollectiblesLimit[peakID] = calculateNextCollectiblesLevel(profile, character, peakID);
        if (owned && count == gCollectiblesMedalLevel[peakID][3]) {
            awardUserTrophy(profile, character, static_cast<eBEPeakID>(peakID), kTROPHY_EXPLORE);
        }
        if (isMountainConquered(profile, character) && !isAwardReceived(profile, character, 0)) {
            awardUser(profile, character, 0);
        }
    }
}
#endif

INCLUDE_ASM("be/beintreward", awardUserBigChallenge__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
void cBERewardInterface::awardUserBigChallenge(int iRider, int peakID) const
{
    cBEMissionInterface* pMissionInt = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    int numMissions = pMissionInt->getNumberCompletedMissionsOnPeak(static_cast<eBEPeakID>(peakID));
    if (gNextBigChallengesLimit[peakID] > 0 && numMissions >= gNextBigChallengesLimit[peakID]) {
        int profile = cBELibrary::getProfileIndex(iRider);
        int character = cBELibrary::getCharacterID(iRider);
        bool owned = isTrophyOwned(profile, character, peakID, kTROPHY_EXPLORE);
        gNextBigChallengesLimit[peakID] = calculateNextBigChallengesLevel(profile, character, peakID);
        if (owned && numMissions == gBigChallengesMedalLevel[peakID][3]) {
            awardUserTrophy(profile, character, static_cast<eBEPeakID>(peakID), kTROPHY_EXPLORE);
        }
        if (isMountainConquered(profile, character) && !isAwardReceived(profile, character, 0)) {
            awardUser(profile, character, 0);
        }
    }
}
#endif

INCLUDE_ASM("be/beintreward", awardUser__C18cBERewardInterfaceii);
#ifdef SKIP_ASM
void cBERewardInterface::awardUser(int aiIndex, int award) const
{
    int profile = cBELibrary::getProfileIndex(aiIndex);
    int character = cBELibrary::getCharacterID(aiIndex);
    awardUser(profile, character, award);
}
#endif

INCLUDE_RODATA("be/beintreward", D_0045AA28);

INCLUDE_ASM("be/beintreward", awardUser__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
void cBERewardInterface::awardUser(int iProfileIndex, int iCharacterID, int awardCategory) const
{
    cBEProfileLib& career = cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID];
    cBEUserAwards& awards = cBELibrary::userAwards;
    int cards[4] = { -1, -1, -1, -1 };
    int arts[2] = { -1, -1 };
    int bolt[1] = { -1 }; // an array: retail keeps it in memory
    int cheatChar = 0;

    // Awards 17 to 19 can be won again.
    if ((awardCategory < 17 || awardCategory > 19) && isAwardReceived(iProfileIndex, iCharacterID, awardCategory)) {
        return;
    }

    switch (awardCategory) {
    case 0:
        postAwardMessage38();
        cheatChar = 29;
        break;
    case 1:
        postAwardMessage3C();
        cheatChar = 24;
        break;
    case 2:
        postPeakCompleteMessage(0);
        cheatChar = 18;
        break;
    case 3:
        postPeakCompleteMessage(1);
        cheatChar = 25;
        break;
    case 4:
        postPeakCompleteMessage(2);
        cheatChar = 26;
        break;
    case 5:
    case 8:
    case 11:
    case 14: {
        for (int i = 0; i < 4 && (cards[i] = getRandomLockedRewardIndex(iProfileIndex, iCharacterID, 4)) >= 0; i++) {
            buyTradingCard(iProfileIndex, iCharacterID, cards[i], false);
            awards.setAward(awardCategory, 4, cards[i]);
        }
        int poster = getRandomLockedRewardIndex(iProfileIndex, iCharacterID, 3);
        if (poster >= 0) {
            buyPoster(iProfileIndex, iCharacterID, poster, false);
            awards.setAward(awardCategory, 3, poster);
        }
        if (awardCategory == 11) {
            postPeakTrophyMessages(iProfileIndex);
        }
        awardUserPeakPass(iProfileIndex, iCharacterID, awardCategory, kPEAK_2);
        break;
    }
    case 6:
    case 9:
    case 12:
    case 15: {
        int toy = getRandomLockedRewardIndex(iProfileIndex, iCharacterID, 7);
        if (toy >= 0) {
            buyToy(iProfileIndex, iCharacterID, toy, false);
            awards.setAward(awardCategory, 7, toy);
        }
        for (int i = 0; i < 2 && (arts[i] = getRandomLockedRewardIndex(iProfileIndex, iCharacterID, 5)) >= 0; i++) {
            buyConceptArt(iProfileIndex, iCharacterID, arts[i], false);
            awards.setAward(awardCategory, 5, arts[i]);
        }
        if (awardCategory == 12) {
            postPeakTrophyMessages(iProfileIndex);
        }
        awardUserPeakPass(iProfileIndex, iCharacterID, awardCategory, kPEAK_3);
        break;
    }
    case 7:
        cheatChar = 27;
        break;
    case 10:
        cheatChar = 23;
        break;
    case 13:
        cheatChar = 28;
        break;
    case 16:
        cheatChar = 21;
        break;
    case 17:
        bolt[0] = pickUnownedBolt(iProfileIndex, iCharacterID, 0);
        break;
    case 18:
        bolt[0] = pickUnownedBolt(iProfileIndex, iCharacterID, 1);
        break;
    case 19:
        bolt[0] = pickUnownedBolt(iProfileIndex, iCharacterID, 2);
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
        bolt[0] = getNumUnownedBolts(iProfileIndex, iCharacterID);
        break;
    }
    setBit(awardCategory, career.mAwardsReceived);
    if (cheatChar != 0) {
        awards.setAward(awardCategory, 8, cheatChar);
        buyCheatChar(iProfileIndex, iCharacterID, cheatChar, false);
    }
    if (bolt[0] != -1) {
        cBEBoltInterface* items = static_cast<cBEBoltInterface*>(
            cBE::getBE()->getInterface(kInt_Unknown9));
        awards.setAward(awardCategory, 9, bolt[0]);
        items->buyBolt(iProfileIndex, iCharacterID, bolt[0], 0);
    }
    if (isMountainConquered(iProfileIndex, iCharacterID) && !isAwardReceived(iProfileIndex, iCharacterID, 0)) {
        awardUser(iProfileIndex, iCharacterID, 0);
    }
    if (isMountainCompleted(iProfileIndex, iCharacterID) && !isAwardReceived(iProfileIndex, iCharacterID, 1)) {
        awardUser(iProfileIndex, iCharacterID, 1);
    }
    for (int i = 0; i < 3; i++) {
        if (isPeakCompleted(iProfileIndex, iCharacterID, i) && !isAwardReceived(iProfileIndex, iCharacterID, i + 2)) {
            awardUser(iProfileIndex, iCharacterID, i + 2);
        }
    }
    for (int peak = 0; peak < 3; peak++) {
        for (int trophy = 0; trophy < 4; trophy++) {
            int category = getAwardTrophyCategory(iProfileIndex, iCharacterID, static_cast<eBEPeakID>(peak),
                                                  static_cast<eBETrophyID>(trophy));
            if (isTrophyOwned(iProfileIndex, iCharacterID, peak, trophy)
                && !isAwardReceived(iProfileIndex, iCharacterID, category)) {
                awardUserTrophy(iProfileIndex, iCharacterID, static_cast<eBEPeakID>(peak), static_cast<eBETrophyID>(trophy));
            }
        }
    }
}
#endif

INCLUDE_ASM("be/beintreward", isAwardReceived__C18cBERewardInterfaceiii);
#ifdef SKIP_ASM
bool cBERewardInterface::isAwardReceived(int iProfileIndex, int iCharacterID, int awardCategory) const
{
    return isBitSet(awardCategory, cBELibrary::getCareer(iProfileIndex, iCharacterID).mAwardsReceived);
}
#endif

INCLUDE_ASM("be/beintreward", isBitSet__C18cBERewardInterfaceiPCUc);
#ifdef SKIP_ASM
bool cBERewardInterface::isBitSet(int bitIndex, const unsigned char* pBitsArray) const
{
    unsigned int byteIndex = static_cast<unsigned int>(bitIndex) >> 3;
    int shift = bitIndex % 8;
    return (pBitsArray[byteIndex] >> shift) & 1;
}
#endif

INCLUDE_ASM("be/beintreward", setBit__C18cBERewardInterfaceiPUc);
#ifdef SKIP_ASM
void cBERewardInterface::setBit(int bitIndex, unsigned char* pBitsArray) const
{
    unsigned int byteIndex = static_cast<unsigned int>(bitIndex) >> 3;
    int shift = bitIndex % 8;
    pBitsArray[byteIndex] |= 1 << shift;
}
#endif

INCLUDE_ASM("be/beintreward", getTrackPeakID__C18cBERewardInterfacei);
#ifdef SKIP_ASM
eBEPeakID cBERewardInterface::getTrackPeakID(int location) const
{
    return cBELibrary::locationDB[location].segmentID;
}
#endif

INCLUDE_ASM("be/beintreward", getTrackTrophyID__C18cBERewardInterface12eBEGameEvent13eBELocationID);
#ifdef SKIP_ASM
eBETrophyID cBERewardInterface::getTrackTrophyID(eBEGameEvent gameEvent, eBELocationID location) const
{
    for (int peak = 0; peak < 3; peak++) {
        for (int trophy = 0; trophy < 4; trophy++) {
            for (int i = 0; i < 5; i++) {
                if (gMedalsInfo[peak][trophy][i].mGameEvent == gameEvent
                    && (gMedalsInfo[peak][trophy][i].mLocationID == location || gameEvent == kGAMEEVENT_TIME_PEAK1 || gameEvent == kGAMEEVENT_TIME_PEAK2
                        || gameEvent == kGAMEEVENT_TIME_PEAK3 || gameEvent == kGAMEEVENT_POINTS_PEAK1 || gameEvent == kGAMEEVENT_POINTS_PEAK2 || gameEvent == kGAMEEVENT_POINTS_PEAK3)) {
                    return static_cast<eBETrophyID>(trophy);
                }
            }
        }
    }
    return kTROPHY_NONE;
}
#endif

INCLUDE_ASM("be/beintreward", getDB__18cBERewardInterface);
#ifdef SKIP_ASM
// The reward table (see docs/unnamed_symbols.md).

cBERewardDB* cBERewardInterface::getDB()
{
    return &cBELibrary::rewardDB;
}
#endif

INCLUDE_RODATA("be/beintreward", D_0045AAC0);
#ifdef SKIP_ASM
const char D_0045AAC0[] = "data/be/rwrdps2.dat";
#endif

INCLUDE_RODATA("be/beintreward", gMedalsInfo);
#ifdef SKIP_ASM
const tEventLocationInfo gMedalsInfo[3][4][5] = {{{{0, 0}, {0, 1}, {4, 14}, {6, 1}, {-1, 0}}, {{1, 5}, {3, 8}, {2, 11}, {5, 14}, {9, 5}}, {{0, 0}, {1, 0}, {-1, 0}, {0, 0}, {0, 0}}, {{0, 0}, {-1, 0}, {0, 0}, {0, 0}, {0, 0}}}, {{{0, 2}, {0, 3}, {4, 15}, {7, 1}, {-1, 0}}, {{3, 9}, {2, 12}, {1, 6}, {5, 15}, {10, 6}}, {{0, 0}, {1, 0}, {-1, 0}, {0, 0}, {0, 0}}, {{0, 0}, {-1, 0}, {0, 0}, {0, 0}, {0, 0}}}, {{{0, 4}, {4, 16}, {8, 1}, {-1, 0}, {0, 0}}, {{3, 10}, {2, 13}, {1, 7}, {5, 16}, {11, 1}}, {{0, 0}, {1, 0}, {-1, 0}, {0, 0}, {0, 0}}, {{0, 0}, {-1, 0}, {0, 0}, {0, 0}, {0, 0}}}};
#endif

