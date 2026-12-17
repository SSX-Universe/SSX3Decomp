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
        total += cBELibrary::secCollectibles[i][kind];
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getTotalCollectByType__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
int cBEMissionInterface::getTotalCollectByType(unsigned int kind) const
{
    return cBELibrary::secCollectibles[cBELibrary::raceDB.iLocationIdx][kind];
}
#endif

INCLUDE_ASM("be/beintmission", getTotalCollectForSection__C19cBEMissionInterface13eBELocationID);
#ifdef SKIP_ASM
int cBEMissionInterface::getTotalCollectForSection(eBELocationID locID) const
{
    int totalCollect = 0;
    for (int kind = 0; kind < 1; kind++) {
        totalCollect += cBELibrary::secCollectibles[locID][kind];
    }
    return totalCollect;
}
#endif

INCLUDE_ASM("be/beintmission", getTotalCollectForPeak__C19cBEMissionInterface9eBEPeakID);
#ifdef SKIP_ASM
int cBEMissionInterface::getTotalCollectForPeak(eBEPeakID peak) const
{
    int totalCollect = 0;
    for (int kind = 0; kind < 1; kind++) {
        for (int i = 0; i < 22; i++) {
            if (cBELibrary::locationDB[i].segmentID == peak) {
                totalCollect += cBELibrary::secCollectibles[i][kind];
            }
        }
    }
    return totalCollect;
}
#endif

INCLUDE_ASM("be/beintmission", getCurrentCollectForMnt__C19cBEMissionInterfaceiUi);
#ifdef SKIP_ASM
// What the rider's career has collected in the first 17 locations.
int cBEMissionInterface::getCurrentCollectForMnt(int iRider, unsigned int uiCollectGroup) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    int total = 0;
    for (int i = 0; i < 17; i++) {
        total += cBELibrary::profileLib[profile].charProfile[character].mCollectibles[i][uiCollectGroup].cTotalCollected;
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getCurrentCollectByType__C19cBEMissionInterfaceiUi);
#ifdef SKIP_ASM
// How many collectibles of one kind the rider career has at the race location.
int cBEMissionInterface::getCurrentCollectByType(int iRider, unsigned int uiCollectGroup) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return cBELibrary::profileLib[profile].charProfile[character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][uiCollectGroup].cTotalCollected;
}
#endif

INCLUDE_ASM("be/beintmission", getCurrentCollectForSection__C19cBEMissionInterfacei13eBELocationID);
#ifdef SKIP_ASM
// How many of the location's collectibles the rider's career has.
int cBEMissionInterface::getCurrentCollectForSection(int iRider, eBELocationID locID) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    int total = 0;
    for (int kind = 0; kind < 1; kind++) {
        total += cBELibrary::profileLib[profile].charProfile[character].mCollectibles[locID][kind].cTotalCollected;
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
                total += cBELibrary::profileLib[profile].charProfile[character].mCollectibles[i][kind].cTotalCollected;
            }
        }
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getCollectiblesForPeak__C19cBEMissionInterfacei13eBECharacters9eBEPeakID);
#ifdef SKIP_ASM
int cBEMissionInterface::getCollectiblesForPeak(int profile, eBECharacters character, eBEPeakID peak) const
{
    int total = 0;
    for (int kind = 0; kind < 1; kind++) {
        for (int i = 0; i < 22; i++) {
            if (cBELibrary::locationDB[i].segmentID == peak) {
                total += cBELibrary::profileLib[profile].charProfile[character].mCollectibles[i][kind].cTotalCollected;
            }
        }
    }
    return total;
}
#endif

INCLUDE_ASM("be/beintmission", getCurrentCollectForPeakByChar__C19cBEMissionInterfacei13eBECharacters9eBEPeakID);
#ifdef SKIP_ASM
// In a game the rider's own count is used; otherwise the collected bits of the career are counted.
int cBEMissionInterface::getCurrentCollectForPeakByChar(int iProfileIndex, eBECharacters iCharacterID, eBEPeakID peak) const
{
    if (SSXApp->Game != 0) {
        return getCurrentCollectForPeak(cBELibrary::getRiderIndex(iProfileIndex), peak);
    }
    int total = 0;
    for (int kind = 0; kind < 1; kind++) {
        for (int i = 0; i < 22; i++) {
            if (cBELibrary::locationDB[i].segmentID == peak) {
                total += cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID].mCollectibles[i][kind].countSet();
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
    return cBELibrary::profileLib[profile].charProfile[character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].uiCollectedBits;
}
#endif

INCLUDE_ASM("be/beintmission", isBitSet__C19cBEMissionInterfaceiiUi);
#ifdef SKIP_ASM
// Whether the rider's career has the collectible bit at the current location.
bool cBEMissionInterface::isBitSet(int iRider, int iBitIndex, unsigned int uiCollectGroup) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    return cBELibrary::profileLib[profile].charProfile[character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][uiCollectGroup].isSet(iBitIndex);
}
#endif

INCLUDE_ASM("be/beintmission", setBits__19cBEMissionInterfaceiUiPCUi);
#ifdef SKIP_ASM
void cBEMissionInterface::setBits(int rider, unsigned int poolId, const unsigned int* bits)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    memcpy(cBELibrary::profileLib[profile].charProfile[character]
               .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].uiCollectedBits,
        bits, 8);
    // Written out: through an inline method the element's address is hoisted out of the loop.
    int count = 0;
    for (int i = 0; i < 64; i++) {
        if ((cBELibrary::profileLib[profile].charProfile[character]
                    .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].uiCollectedBits[i / 32]
                & (1 << i)) != 0) {
            count++;
        }
    }
    cBELibrary::profileLib[profile].charProfile[character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][poolId].cTotalCollected = count;
}
#endif

INCLUDE_ASM("be/beintmission", setBit__19cBEMissionInterfaceiiUi);
#ifdef SKIP_ASM
void cBEMissionInterface::setBit(int iRider, int iBitIndex, unsigned int uiCollectGroup)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int character = cBELibrary::getCharacterID(iRider);
    cBELibrary::profileLib[profile].charProfile[character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][uiCollectGroup].set(iBitIndex);
    // Written out: through an inline method the element's address is hoisted out of the loop.
    int count = 0;
    for (int i = 0; i < 64; i++) {
        if ((cBELibrary::profileLib[profile].charProfile[character]
                    .mCollectibles[cBELibrary::raceDB.iLocationIdx][uiCollectGroup].uiCollectedBits[i / 32]
                & (1 << i)) != 0) {
            count++;
        }
    }
    cBELibrary::profileLib[profile].charProfile[character]
        .mCollectibles[cBELibrary::raceDB.iLocationIdx][uiCollectGroup].cTotalCollected = count;
}
#endif

INCLUDE_ASM("be/beintmission", getMissionName__19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
unsigned short* cBEMissionInterface::getMissionName(unsigned int uiMissionId)
{
    int idx = getMissionIdx(uiMissionId);
    return SSXApp->getFELocale()->getStringByHash(cBELibrary::missionInfo[idx].uiMissionNameHash);
}
#endif

INCLUDE_ASM("be/beintmission", getMissionNameID__19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
unsigned short* cBEMissionInterface::getMissionNameID(unsigned int uiMissionId)
{
    int idx = getMissionIdx(uiMissionId);
    return SSXApp->getFELocale()->getStringByHash(cBELibrary::missionInfo[idx].uiMissionShortDescHash);
}
#endif

INCLUDE_ASM("be/beintmission", getMissionLongDesc__19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
unsigned short* cBEMissionInterface::getMissionLongDesc(unsigned int uiMissionId)
{
    int idx = getMissionIdx(uiMissionId);
    return SSXApp->getFELocale()->getStringByHash(cBELibrary::missionInfo[idx].uiMissionLongDescHash);
}
#endif

INCLUDE_ASM("be/beintmission", isMissionCompleted__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
// Completion is kept per character, in profile 0.
bool cBEMissionInterface::isMissionCompleted(unsigned int uiMissionId) const
{
    int idx = getMissionIdx(uiMissionId);
    return cBELibrary::profileLib[0].charProfile[cBELibrary::getCharacterID(0)].mMissions[idx].bIsCompleted;
}
#endif

INCLUDE_ASM("be/beintmission", isMissionReady__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
bool cBEMissionInterface::isMissionReady(unsigned int uiMissionId) const
{
    int idx = getMissionIdx(uiMissionId);
    return cBELibrary::profileLib[0].charProfile[cBELibrary::getCharacterID(0)].mMissions[idx].bIsReady;
}
#endif

INCLUDE_ASM("be/beintmission", isMissionLocked__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
bool cBEMissionInterface::isMissionLocked(unsigned int uiMissionId) const
{
    int idx = getMissionIdx(uiMissionId);
    return cBELibrary::profileLib[0].charProfile[cBELibrary::getCharacterID(0)].mMissions[idx].bIsLocked;
}
#endif

INCLUDE_ASM("be/beintmission", isMissionAvailable__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
bool cBEMissionInterface::isMissionAvailable(unsigned int uiMissionId) const
{
    int idx = getMissionIdx(uiMissionId);
    return cBELibrary::profileLib[0].charProfile[cBELibrary::getCharacterID(0)].mMissions[idx].bIsAvailable;
}
#endif

INCLUDE_ASM("be/beintmission", isMissionShowIcon__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
bool cBEMissionInterface::isMissionShowIcon(unsigned int uiMissionId) const
{
    int idx = getMissionIdx(uiMissionId);
    return cBELibrary::profileLib[0].charProfile[cBELibrary::getCharacterID(0)].mMissions[idx].bIsShowIcon;
}
#endif

INCLUDE_ASM("be/beintmission", getLocationID__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
int cBEMissionInterface::getLocationID(unsigned int uiMissionId) const
{
    int idx = getMissionIdx(uiMissionId);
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
int cBEMissionInterface::getDiffLevel(unsigned int uiMissionId) const
{
    int idx = getMissionIdx(uiMissionId);
    return cBELibrary::missionInfo[idx].iDiffLevel;
}
#endif

INCLUDE_ASM("be/beintmission", getNextMissionID__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
unsigned int cBEMissionInterface::getNextMissionID(unsigned int uiMissionId) const
{
    int idx = getMissionIdx(uiMissionId);
    return cBELibrary::missionInfo[idx].uiNextMissionID;
}
#endif

INCLUDE_ASM("be/beintmission", setIsLocked__19cBEMissionInterfaceUib);
#ifdef SKIP_ASM
void cBEMissionInterface::setIsLocked(unsigned int uiMissionId, bool var)
{
    int idx = getMissionIdx(uiMissionId);
    cBELibrary::profileLib[0].charProfile[cBELibrary::getCharacterID(0)].mMissions[idx].bIsLocked = var;
}
#endif

INCLUDE_ASM("be/beintmission", setIsReady__19cBEMissionInterfaceUib);
#ifdef SKIP_ASM
void cBEMissionInterface::setIsReady(unsigned int uiMissionId, bool var)
{
    int idx = getMissionIdx(uiMissionId);
    cBELibrary::profileLib[0].charProfile[cBELibrary::getCharacterID(0)].mMissions[idx].bIsReady = var;
}
#endif

INCLUDE_ASM("be/beintmission", setIsAvailable__19cBEMissionInterfaceUib);
#ifdef SKIP_ASM
void cBEMissionInterface::setIsAvailable(unsigned int uiMissionId, bool var)
{
    int idx = getMissionIdx(uiMissionId);
    cBELibrary::profileLib[0].charProfile[cBELibrary::getCharacterID(0)].mMissions[idx].bIsAvailable = var;
}
#endif

INCLUDE_ASM("be/beintmission", setIsCompleted__19cBEMissionInterfaceUib);
#ifdef SKIP_ASM
void cBEMissionInterface::setIsCompleted(unsigned int uiMissionId, bool var)
{
    int idx = getMissionIdx(uiMissionId);
    cBELibrary::profileLib[0].charProfile[cBELibrary::getCharacterID(0)].mMissions[idx].bIsCompleted = var;
}
#endif

INCLUDE_ASM("be/beintmission", setIsShowIcon__19cBEMissionInterfaceUib);
#ifdef SKIP_ASM
void cBEMissionInterface::setIsShowIcon(unsigned int uiMissionId, bool var)
{
    int idx = getMissionIdx(uiMissionId);
    cBELibrary::profileLib[0].charProfile[cBELibrary::getCharacterID(0)].mMissions[idx].bIsShowIcon = var;
}
#endif

INCLUDE_ASM("be/beintmission", getMissionIdx__C19cBEMissionInterfaceUi);
#ifdef SKIP_ASM
int cBEMissionInterface::getMissionIdx(unsigned int uiMissionId) const
{
    for (int i = 0; i < 88; i++) {
        if (cBELibrary::missionInfo[i].uiMissionID == uiMissionId) {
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
int cBEMissionInterface::getNumberMissionsOnTrack(eBELocationID locID) const
{
    int iNum = 0;
    for (int i = 0; i < 88; i++) {
        if (cBELibrary::missionInfo[i].iLocationID == locID) {
            iNum++;
        }
    }
    return iNum;
}
#endif

INCLUDE_ASM("be/beintmission", getNumberCompletedMissionsOnTrack__C19cBEMissionInterface13eBELocationID);
#ifdef SKIP_ASM
// Completed missions at a location. The PSP takes a medal too; this build neither takes nor checks one.
int cBEMissionInterface::getNumberCompletedMissionsOnTrack(eBELocationID location) const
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
    int iNum = 0;
    for (int i = 0; i < 88; i++) {
        for (int location = 0; location < kLOCATION_DEBUG; location++) {
            if (cBELibrary::locationDB[location].segmentID == peak && cBELibrary::missionInfo[i].iLocationID == location) {
                iNum++;
            }
        }
    }
    return iNum;
}
#endif

INCLUDE_ASM("be/beintmission", getNumberCompletedMissionsOnPeak__C19cBEMissionInterface9eBEPeakID);
#ifdef SKIP_ASM
// Completed missions at any location of the peak (the debug location is left out).
int cBEMissionInterface::getNumberCompletedMissionsOnPeak(eBEPeakID peak) const
{
    int iNum = 0;
    for (int i = 0; i < 88; i++) {
        for (int location = 0; location < kLOCATION_DEBUG; location++) {
            if (cBELibrary::missionInfo[i].iLocationID == location && cBELibrary::locationDB[location].segmentID == peak
                && isMissionCompleted(cBELibrary::missionInfo[i].uiMissionID)) {
                iNum++;
            }
        }
    }
    return iNum;
}
#endif

INCLUDE_ASM("be/beintmission", getNumberCompletedMissionsOnPeakByChar__C19cBEMissionInterfacei13eBECharacters9eBEPeakID);
#ifdef SKIP_ASM
// In a game this is the current character's count; otherwise it is read from the given profile.
int cBEMissionInterface::getNumberCompletedMissionsOnPeakByChar(int iProfileIndex, eBECharacters iCharacterID, eBEPeakID peak) const
{
    if (SSXApp->Game != 0) {
        return getNumberCompletedMissionsOnPeak(peak);
    }
    int count = 0;
    for (int i = 0; i < 88; i++) {
        if (cBELibrary::locationDB[cBELibrary::missionInfo[i].iLocationID].segmentID == peak) {
            count += cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID].mMissions[i].bIsCompleted;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("be/beintmission", getMissionID__C19cBEMissionInterfacei);
#ifdef SKIP_ASM
unsigned int cBEMissionInterface::getMissionID(int iIdx) const
{
    return getMissionIDOnTrack(iIdx, static_cast<eBELocationID>(cBELibrary::raceDB.iLocationIdx));
}
#endif

INCLUDE_ASM("be/beintmission", getMissionIDOnTrack__C19cBEMissionInterfacei13eBELocationID);
#ifdef SKIP_ASM
// The mission with the given index among the missions at a location, or 0.
unsigned int cBEMissionInterface::getMissionIDOnTrack(int iIdx, eBELocationID locID) const
{
    int iNum = 0;
    for (int i = 0; i < 88; i++) {
        if (cBELibrary::missionInfo[i].iLocationID == locID) {
            if (iNum == iIdx) {
                return cBELibrary::missionInfo[i].uiMissionID;
            }
            iNum++;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintmission", getNumberSessionsOnTrack__C19cBEMissionInterface13eBELocationID);
#ifdef SKIP_ASM
int cBEMissionInterface::getNumberSessionsOnTrack(eBELocationID locID) const
{
    for (int i = 0; i < 22; i++) {
        if (cBELibrary::pictureDB[i].iLocationID == locID) {
            return cBELibrary::pictureDB[i].numSessionPoints;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("be/beintmission", isSessionPoint__C19cBEMissionInterfacei13eBELocationID);
#ifdef SKIP_ASM
bool cBEMissionInterface::isSessionPoint(int iIdx, eBELocationID locID) const
{
    for (int i = 0; i < 22; i++) {
        if (cBELibrary::pictureDB[i].iLocationID == locID && cBELibrary::pictureDB[i].numSessionPoints >= iIdx) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintmission", getPictureDBRecord__C19cBEMissionInterface13eBELocationID);
#ifdef SKIP_ASM
// The location's map picture record, or the first record if the location has none.
tBEPictureDB cBEMissionInterface::getPictureDBRecord(eBELocationID locID) const
{
    for (int i = 0; i < 22; i++) {
        if (cBELibrary::pictureDB[i].iLocationID == locID) {
            return cBELibrary::pictureDB[i];
        }
    }
    return cBELibrary::pictureDB[0];
}
#endif

INCLUDE_ASM("be/beintmission", getPictureFileName__C19cBEMissionInterface13eBELocationID);
#ifdef SKIP_ASM
const char* cBEMissionInterface::getPictureFileName(eBELocationID locID) const
{
    for (int i = 0; i < 22; i++) {
        if (cBELibrary::pictureDB[i].iLocationID == locID) {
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
void cBEMissionInterface::writeToReplayFrame(cReplayFramePtr* data)
{
    int character = cBELibrary::getCharacterID(0);
    data->write(reinterpret_cast<const char*>(cBELibrary::profileLib[0].charProfile[character].mCollectibles),
                 sizeof(cBELibrary::profileLib[0].charProfile[character].mCollectibles));
    data->write(reinterpret_cast<const char*>(cBELibrary::profileLib[0].charProfile[character].mMissions),
                 sizeof(cBELibrary::profileLib[0].charProfile[character].mMissions));
    data->write(reinterpret_cast<const char*>(&bIsActive), sizeof(bIsActive));
}
#endif

INCLUDE_ASM("be/beintmission", readFromReplayFrame__19cBEMissionInterfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
// Loads the first rider's career collectibles and mission flags, and whether the interface is active.
void cBEMissionInterface::readFromReplayFrame(cReplayFramePtr* data)
{
    int character = cBELibrary::getCharacterID(0);
    data->read(reinterpret_cast<char*>(cBELibrary::profileLib[0].charProfile[character].mCollectibles),
                sizeof(cBELibrary::profileLib[0].charProfile[character].mCollectibles));
    data->read(reinterpret_cast<char*>(cBELibrary::profileLib[0].charProfile[character].mMissions),
                sizeof(cBELibrary::profileLib[0].charProfile[character].mMissions));
    data->read(reinterpret_cast<char*>(&bIsActive), sizeof(bIsActive));
}
#endif

INCLUDE_RODATA("be/beintmission", D_0045A848);
