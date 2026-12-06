#include "common.h"
#include "bx/memman.h"
#include "be/beintmission.h"
#include "replay/frameptr.h"
#include "fe/felocale.h"
#include "main/ssxapp.h"
#include "be/bestaterace.h"
#include "be/beintoption.h"
#include "be/beintscore.h"
#include "be/beintnewrace.h"
#include "be/beintecon.h"
#include "be/beintaggression.h"
#include "be/beintreward.h"
#include "be/beintsavefile.h"
#include "replay/frameptr.h"

INCLUDE_ASM("be/beintmission", onExit__12cBERaceState);
#ifdef SKIP_ASM
// Deactivates the back end interfaces when the race is left.
void cBERaceState::onExit()
{
    cBEOptionInterface::instance->bIsActive = false;
    cBEScoreInterface::instance->bIsActive = false;
    D_004A11C8->bIsActive = false;
    cBENewPlayerInterface::instance->bIsActive = false;
    cBENewRaceInterface::instance->bIsActive = false;
    cBEMissionInterface::instance->bIsActive = false;
    cBEEconInterface::instance->bIsActive = false;
    cBEAggressionInterface::instance->bIsActive = false;
    cBERewardInterface::instance->bIsActive = false;
    cBESaveInterface::instance->bIsActive = false;
}
#endif

INCLUDE_ASM("be/beintmission", onEnter__12cBERaceState);
#ifdef SKIP_ASM
void cBERaceState::onEnter()
{
    cBEOptionInterface::instance->bIsActive = true;
    cBEScoreInterface::instance->bIsActive = true;
    D_004A11C8->bIsActive = true;
    cBEMissionInterface::instance->bIsActive = true;
    cBEEconInterface::instance->bIsActive = true;
    cBEAggressionInterface::instance->bIsActive = true;
    cBERewardInterface::instance->bIsActive = true;
    cBESaveInterface::instance->bIsActive = true;
}
#endif

INCLUDE_ASM("be/beintmission", getThis__19cBEMissionInterface);
#ifdef SKIP_ASM
// The singleton, created on first use. Its constructor leaves bIsActive alone; it is cleared here (as in the
// PSP build).
cBEMissionInterface* cBEMissionInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BEMissionInt", 0, 0) cBEMissionInterface;
        instance->bIsActive = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintmission", getTotalCollectForMnt__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
// How many collectibles of one kind the first 17 locations hold.
int cBEMissionInterface::getTotalCollectForMnt(unsigned int kind) const
{
    int total = 0;
    for (int i = 0; i < 17; i++) {
        total += cBELibrary::locationCollectibles[i][kind];
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getTotalCollectByType__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
int cBEMissionInterface::getTotalCollectByType(unsigned int kind) const
{
    return cBELibrary::locationCollectibles[cBELibrary::raceDB.iLocationIdx][kind];
}
#endif

INCLUDE_ASM("be/beintmission", getTotalCollectForSection__C19cBEMissionInterface13eBELocationID);
#ifdef SKIP_ASM
int cBEMissionInterface::getTotalCollectForSection(eBELocationID location) const
{
    int total = 0;
    for (int kind = 0; kind < 1; kind++) {
        total += cBELibrary::locationCollectibles[location][kind];
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getTotalCollectForPeak__C19cBEMissionInterface9eBEPeakID);
#ifdef SKIP_ASM
int cBEMissionInterface::getTotalCollectForPeak(eBEPeakID peak) const
{
    int total = 0;
    for (int kind = 0; kind < 1; kind++) {
        for (int i = 0; i < 22; i++) {
            if (cBELibrary::locationDB[i].segmentID == peak) {
                total += cBELibrary::locationCollectibles[i][kind];
            }
        }
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getCurrentCollectForMnt__C19cBEMissionInterfaceiUi);
#ifdef SKIP_ASM
// What the rider's career has collected in the first 17 locations.
int cBEMissionInterface::getCurrentCollectForMnt(int rider, unsigned int kind) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    int total = 0;
    for (int i = 0; i < 17; i++) {
        total += cBELibrary::profileLib[profile][character].mCollectibles[i][kind].cTotalCollected;
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getCurrentCollectByType__C19cBEMissionInterfaceiUi);
#ifdef SKIP_ASM
// How many collectibles of one kind the rider career has at the race location.
int cBEMissionInterface::getCurrentCollectByType(int rider, unsigned int kind) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return cBELibrary::profileLib[profile][character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][kind].cTotalCollected;
}
#endif

INCLUDE_ASM("be/beintmission", getCurrentCollectForSection__C19cBEMissionInterfacei13eBELocationID);
#ifdef SKIP_ASM
// How many of the location's collectibles the rider's career has.
int cBEMissionInterface::getCurrentCollectForSection(int rider, eBELocationID location) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    int total = 0;
    for (int kind = 0; kind < 1; kind++) {
        total += cBELibrary::profileLib[profile][character].mCollectibles[location][kind].cTotalCollected;
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getCurrentCollectForPeak__C19cBEMissionInterfacei9eBEPeakID);
#ifdef SKIP_ASM
// How many of the peak's collectibles the rider's career has.
int cBEMissionInterface::getCurrentCollectForPeak(int aiIndex, eBEPeakID peak) const
{
    int profile = cBELibrary::getProfileIndex(aiIndex);
    int character = cBELibrary::getCharacterID(aiIndex);
    int total = 0;
    for (int kind = 0; kind < 1; kind++) {
        for (int i = 0; i < 22; i++) {
            if (cBELibrary::locationDB[i].segmentID == peak) {
                total += cBELibrary::profileLib[profile][character].mCollectibles[i][kind].cTotalCollected;
            }
        }
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", func_00153688__C19cBEMissionInterfacei13eBECharacters9eBEPeakID);
#ifdef SKIP_ASM
int cBEMissionInterface::func_00153688(int profile, eBECharacters character, eBEPeakID peak) const
{
    int total = 0;
    for (int kind = 0; kind < 1; kind++) {
        for (int i = 0; i < 22; i++) {
            if (cBELibrary::locationDB[i].segmentID == peak) {
                total += cBELibrary::profileLib[profile][character].mCollectibles[i][kind].cTotalCollected;
            }
        }
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getCurrentCollectForPeakByChar__C19cBEMissionInterfacei13eBECharacters9eBEPeakID);
#ifdef SKIP_ASM
// In a game the rider's own count is used; otherwise the collected bits of the career are counted.
int cBEMissionInterface::getCurrentCollectForPeakByChar(int profile, eBECharacters character, eBEPeakID peak) const
{
    if (SSXApp->Game != 0) {
        return getCurrentCollectForPeak(cBELibrary::getRiderIndex(profile), peak);
    }
    int total = 0;
    for (int kind = 0; kind < 1; kind++) {
        for (int i = 0; i < 22; i++) {
            if (cBELibrary::locationDB[i].segmentID == peak) {
                total += cBELibrary::profileLib[profile][character].mCollectibles[i][kind].countSet();
            }
        }
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getCollectBits__19cBEMissionInterfaceiUi);
#ifdef SKIP_ASM
// The bits of what the rider's career has collected of one kind at the race location.
unsigned int* cBEMissionInterface::getCollectBits(int rider, unsigned int poolId)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return cBELibrary::profileLib[profile][character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].uiCollectedBits;
}
#endif

INCLUDE_ASM("be/beintmission", isBitSet__C19cBEMissionInterfaceiiUi);
#ifdef SKIP_ASM
// Whether the rider's career has the collectible bit at the current location.
bool cBEMissionInterface::isBitSet(int rider, int bit, unsigned int poolId) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return cBELibrary::profileLib[profile][character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].isSet(bit);
}
#endif

INCLUDE_ASM("be/beintmission", setBits__19cBEMissionInterfaceiUiPCUi);
#ifdef SKIP_ASM
void cBEMissionInterface::setBits(int rider, unsigned int poolId, const unsigned int* bits)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    memcpy(cBELibrary::profileLib[profile][character]
               .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].uiCollectedBits,
        bits, 8);
    // Written out: through an inline method the element's address is hoisted out of the loop.
    int count = 0;
    for (int i = 0; i < 64; i++) {
        if ((cBELibrary::profileLib[profile][character]
                    .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].uiCollectedBits[i / 32]
                & (1 << i)) != 0) {
            count++;
        }
    }
    cBELibrary::profileLib[profile][character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].cTotalCollected = count;
}
#endif

INCLUDE_ASM("be/beintmission", setBit__19cBEMissionInterfaceiiUi);
#ifdef SKIP_ASM
void cBEMissionInterface::setBit(int rider, int bit, unsigned int poolId)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    cBELibrary::profileLib[profile][character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].set(bit);
    // Written out: through an inline method the element's address is hoisted out of the loop.
    int count = 0;
    for (int i = 0; i < 64; i++) {
        if ((cBELibrary::profileLib[profile][character]
                    .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].uiCollectedBits[i / 32]
                & (1 << i)) != 0) {
            count++;
        }
    }
    cBELibrary::profileLib[profile][character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].cTotalCollected = count;
}
#endif

INCLUDE_ASM("be/beintmission", getMissionName__19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
unsigned short* cBEMissionInterface::getMissionName(unsigned int missionID)
{
    int idx = getMissionIdx(missionID);
    return SSXApp->getFELocale()->getStringByHash(cBELibrary::missionInfo[idx].uiMissionNameHash);
}
#endif

INCLUDE_ASM("be/beintmission", getMissionNameID__19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
unsigned short* cBEMissionInterface::getMissionNameID(unsigned int missionID)
{
    int idx = getMissionIdx(missionID);
    return SSXApp->getFELocale()->getStringByHash(cBELibrary::missionInfo[idx].uiMissionShortDescHash);
}
#endif

INCLUDE_ASM("be/beintmission", getMissionLongDesc__19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
unsigned short* cBEMissionInterface::getMissionLongDesc(unsigned int missionID)
{
    int idx = getMissionIdx(missionID);
    return SSXApp->getFELocale()->getStringByHash(cBELibrary::missionInfo[idx].uiMissionLongDescHash);
}
#endif

INCLUDE_ASM("be/beintmission", isMissionCompleted__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
// Completion is kept per character, in profile 0.
bool cBEMissionInterface::isMissionCompleted(unsigned int missionID) const
{
    int idx = getMissionIdx(missionID);
    return cBELibrary::profileLib[0][cBELibrary::getCharacterID(0)].mMissions[idx].bIsCompleted;
}
#endif

INCLUDE_ASM("be/beintmission", isMissionReady__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
bool cBEMissionInterface::isMissionReady(unsigned int missionID) const
{
    int idx = getMissionIdx(missionID);
    return cBELibrary::profileLib[0][cBELibrary::getCharacterID(0)].mMissions[idx].bIsReady;
}
#endif

INCLUDE_ASM("be/beintmission", isMissionLocked__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
bool cBEMissionInterface::isMissionLocked(unsigned int missionID) const
{
    int idx = getMissionIdx(missionID);
    return cBELibrary::profileLib[0][cBELibrary::getCharacterID(0)].mMissions[idx].bIsLocked;
}
#endif

INCLUDE_ASM("be/beintmission", isMissionAvailable__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
bool cBEMissionInterface::isMissionAvailable(unsigned int missionID) const
{
    int idx = getMissionIdx(missionID);
    return cBELibrary::profileLib[0][cBELibrary::getCharacterID(0)].mMissions[idx].bIsAvailable;
}
#endif

INCLUDE_ASM("be/beintmission", isMissionShowIcon__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
bool cBEMissionInterface::isMissionShowIcon(unsigned int missionID) const
{
    int idx = getMissionIdx(missionID);
    return cBELibrary::profileLib[0][cBELibrary::getCharacterID(0)].mMissions[idx].bIsShowIcon;
}
#endif

INCLUDE_ASM("be/beintmission", getLocationID__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
int cBEMissionInterface::getLocationID(unsigned int missionID) const
{
    int idx = getMissionIdx(missionID);
    return cBELibrary::missionInfo[idx].iLocationID;
}
#endif

INCLUDE_ASM("be/beintmission", getPoints__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
int cBEMissionInterface::getPoints(unsigned int missionID) const
{
    int mission = getMissionIdx(missionID);
    return cBELibrary::missionInfo[mission].iPoints;
}
#endif

INCLUDE_ASM("be/beintmission", getDiffLevel__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
int cBEMissionInterface::getDiffLevel(unsigned int missionID) const
{
    int idx = getMissionIdx(missionID);
    return cBELibrary::missionInfo[idx].iDiffLevel;
}
#endif

INCLUDE_ASM("be/beintmission", getNextMissionID__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
unsigned int cBEMissionInterface::getNextMissionID(unsigned int missionID) const
{
    int idx = getMissionIdx(missionID);
    return cBELibrary::missionInfo[idx].uiNextMissionID;
}
#endif

INCLUDE_ASM("be/beintmission", setIsLocked__19cBEMissionInterfaceUib);
#ifdef SKIP_ASM
void cBEMissionInterface::setIsLocked(unsigned int missionID, bool value)
{
    int idx = getMissionIdx(missionID);
    cBELibrary::profileLib[0][cBELibrary::getCharacterID(0)].mMissions[idx].bIsLocked = value;
}
#endif

INCLUDE_ASM("be/beintmission", setIsReady__19cBEMissionInterfaceUib);
#ifdef SKIP_ASM
void cBEMissionInterface::setIsReady(unsigned int missionID, bool value)
{
    int idx = getMissionIdx(missionID);
    cBELibrary::profileLib[0][cBELibrary::getCharacterID(0)].mMissions[idx].bIsReady = value;
}
#endif

INCLUDE_ASM("be/beintmission", setIsAvailable__19cBEMissionInterfaceUib);
#ifdef SKIP_ASM
void cBEMissionInterface::setIsAvailable(unsigned int missionID, bool value)
{
    int idx = getMissionIdx(missionID);
    cBELibrary::profileLib[0][cBELibrary::getCharacterID(0)].mMissions[idx].bIsAvailable = value;
}
#endif

INCLUDE_ASM("be/beintmission", setIsCompleted__19cBEMissionInterfaceUib);
#ifdef SKIP_ASM
void cBEMissionInterface::setIsCompleted(unsigned int missionID, bool value)
{
    int idx = getMissionIdx(missionID);
    cBELibrary::profileLib[0][cBELibrary::getCharacterID(0)].mMissions[idx].bIsCompleted = value;
}
#endif

INCLUDE_ASM("be/beintmission", setIsShowIcon__19cBEMissionInterfaceUib);
#ifdef SKIP_ASM
void cBEMissionInterface::setIsShowIcon(unsigned int missionID, bool value)
{
    int idx = getMissionIdx(missionID);
    cBELibrary::profileLib[0][cBELibrary::getCharacterID(0)].mMissions[idx].bIsShowIcon = value;
}
#endif

INCLUDE_ASM("be/beintmission", getMissionIdx__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
int cBEMissionInterface::getMissionIdx(unsigned int missionID) const
{
    for (int i = 0; i < 88; i++) {
        if (cBELibrary::missionInfo[i].uiMissionID == missionID) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintmission", getNumberMissions__C19cBEMissionInterface);
#ifdef SKIP_ASM
int cBEMissionInterface::getNumberMissions() const
{
    return getNumberMissionsOnTrack(static_cast<eBELocationID>(cBELibrary::raceDB.iLocationIdx));
}
#endif

INCLUDE_ASM("be/beintmission", getNumberMissionsOnTrack__C19cBEMissionInterface13eBELocationID);
#ifdef SKIP_ASM
int cBEMissionInterface::getNumberMissionsOnTrack(eBELocationID location) const
{
    int count = 0;
    for (int i = 0; i < 88; i++) {
        if (cBELibrary::missionInfo[i].iLocationID == location) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintmission", getNumberCompletedMissionsOnTrack__C19cBEMissionInterface13eBELocationID10eBEMedalID);
#ifdef SKIP_ASM
// Completed missions at a location. The medal isn't checked in this build.
int cBEMissionInterface::getNumberCompletedMissionsOnTrack(eBELocationID location, eBEMedalID medal) const
{
    int count = 0;
    for (int i = 0; i < 88; i++) {
        if (cBELibrary::missionInfo[i].iLocationID == location && isMissionCompleted(cBELibrary::missionInfo[i].uiMissionID)) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintmission", getNumberMissionsOnPeak__C19cBEMissionInterface9eBEPeakID);
#ifdef SKIP_ASM
// Missions at any location of the peak (the debug location is left out).
int cBEMissionInterface::getNumberMissionsOnPeak(eBEPeakID peak) const
{
    int count = 0;
    for (int i = 0; i < 88; i++) {
        for (int location = 0; location < kLOCATION_DEBUG; location++) {
            if (cBELibrary::locationDB[location].segmentID == peak && cBELibrary::missionInfo[i].iLocationID == location) {
                count++;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintmission", getNumberCompletedMissionsOnPeak__C19cBEMissionInterface9eBEPeakID);
#ifdef SKIP_ASM
// Completed missions at any location of the peak (the debug location is left out).
int cBEMissionInterface::getNumberCompletedMissionsOnPeak(eBEPeakID peak) const
{
    int count = 0;
    for (int i = 0; i < 88; i++) {
        for (int location = 0; location < kLOCATION_DEBUG; location++) {
            if (cBELibrary::missionInfo[i].iLocationID == location && cBELibrary::locationDB[location].segmentID == peak
                && isMissionCompleted(cBELibrary::missionInfo[i].uiMissionID)) {
                count++;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintmission", getNumberCompletedMissionsOnPeakByChar__C19cBEMissionInterfacei13eBECharacters9eBEPeakID);
#ifdef SKIP_ASM
// In a game this is the current character's count; otherwise it is read from the given profile.
int cBEMissionInterface::getNumberCompletedMissionsOnPeakByChar(int profile, eBECharacters character, eBEPeakID peak) const
{
    if (SSXApp->Game != 0) {
        return getNumberCompletedMissionsOnPeak(peak);
    }
    int count = 0;
    for (int i = 0; i < 88; i++) {
        if (cBELibrary::locationDB[cBELibrary::missionInfo[i].iLocationID].segmentID == peak) {
            count += cBELibrary::profileLib[profile][character].mMissions[i].bIsCompleted;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintmission", getMissionID__C19cBEMissionInterfacei);
#ifdef SKIP_ASM
unsigned int cBEMissionInterface::getMissionID(int mission) const
{
    return getMissionIDOnTrack(mission, static_cast<eBELocationID>(cBELibrary::raceDB.iLocationIdx));
}
#endif

INCLUDE_ASM("be/beintmission", getMissionIDOnTrack__C19cBEMissionInterfacei13eBELocationID);
#ifdef SKIP_ASM
// The mission with the given index among the missions at a location, or 0.
unsigned int cBEMissionInterface::getMissionIDOnTrack(int mission, eBELocationID location) const
{
    int count = 0;
    for (int i = 0; i < 88; i++) {
        if (cBELibrary::missionInfo[i].iLocationID == location) {
            if (count == mission) {
                return cBELibrary::missionInfo[i].uiMissionID;
            }
            count++;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintmission", getNumberSessionsOnTrack__C19cBEMissionInterface13eBELocationID);
#ifdef SKIP_ASM
int cBEMissionInterface::getNumberSessionsOnTrack(eBELocationID location) const
{
    for (int i = 0; i < 22; i++) {
        if (cBELibrary::pictureDB[i].iLocationID == location) {
            return cBELibrary::pictureDB[i].numSessionPoints;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintmission", isSessionPoint__C19cBEMissionInterfacei13eBELocationID);
#ifdef SKIP_ASM
bool cBEMissionInterface::isSessionPoint(int index, eBELocationID location) const
{
    for (int i = 0; i < 22; i++) {
        if (cBELibrary::pictureDB[i].iLocationID == location && cBELibrary::pictureDB[i].numSessionPoints >= index) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintmission", getPictureDBRecord__C19cBEMissionInterface13eBELocationID);
#ifdef SKIP_ASM
// The location's map picture record, or the first record if the location has none.
tBEPictureDB cBEMissionInterface::getPictureDBRecord(eBELocationID location) const
{
    for (int i = 0; i < 22; i++) {
        if (cBELibrary::pictureDB[i].iLocationID == location) {
            return cBELibrary::pictureDB[i];
        }
    }
    return cBELibrary::pictureDB[0];
}
#endif

INCLUDE_ASM("be/beintmission", getPictureFileName__C19cBEMissionInterface13eBELocationID);
#ifdef SKIP_ASM
const char* cBEMissionInterface::getPictureFileName(eBELocationID location) const
{
    for (int i = 0; i < 22; i++) {
        if (cBELibrary::pictureDB[i].iLocationID == location) {
            return cBELibrary::pictureDB[i].strFileName;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintmission", getAudioType__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
int cBEMissionInterface::getAudioType(unsigned int missionID) const
{
    for (int i = 0; i < 88; i++) {
        if (cBELibrary::missionInfo[i].uiMissionID == missionID) {
            return cBELibrary::missionInfo[i].iAudioType;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintmission", addStreamData__19cBEMissionInterfaceUiP16tBEMissionInfoDBi);
#ifdef SKIP_ASM
void cBEMissionInterface::addStreamData(unsigned int, tBEMissionInfoDB*, int) {}
#endif

INCLUDE_ASM("be/beintmission", remStreamData__19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
void cBEMissionInterface::remStreamData(unsigned int) {}
#endif

INCLUDE_ASM("be/beintmission", writeToReplayFrame__19cBEMissionInterfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
// Saves the first profile's collectibles and missions for the first player's character.
void cBEMissionInterface::writeToReplayFrame(cReplayFramePtr* frame)
{
    int character = cBELibrary::getCharacterID(0);
    frame->write(reinterpret_cast<const char*>(cBELibrary::profileLib[0][character].mCollectibles),
                 sizeof(cBELibrary::profileLib[0][character].mCollectibles));
    frame->write(reinterpret_cast<const char*>(cBELibrary::profileLib[0][character].mMissions),
                 sizeof(cBELibrary::profileLib[0][character].mMissions));
    frame->write(reinterpret_cast<const char*>(&bIsActive), sizeof(bIsActive));
}
#endif

INCLUDE_ASM("be/beintmission", readFromReplayFrame__19cBEMissionInterfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
// Loads the first rider's career collectibles and mission flags, and whether the interface is active.
void cBEMissionInterface::readFromReplayFrame(cReplayFramePtr* frame)
{
    int character = cBELibrary::getCharacterID(0);
    frame->read(reinterpret_cast<char*>(cBELibrary::profileLib[0][character].mCollectibles),
                sizeof(cBELibrary::profileLib[0][character].mCollectibles));
    frame->read(reinterpret_cast<char*>(cBELibrary::profileLib[0][character].mMissions),
                sizeof(cBELibrary::profileLib[0][character].mMissions));
    frame->read(reinterpret_cast<char*>(&bIsActive), sizeof(bIsActive));
}
#endif

INCLUDE_RODATA("be/beintmission", D_0045A848);

