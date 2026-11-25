#include "common.h"
#include "bx/memman.h"
#include "be/beintmission.h"
#include "fe/felocale.h"
#include "main/ssxapp.h"

INCLUDE_ASM("be/beintmission", func_00153200);

INCLUDE_ASM("be/beintmission", func_00153258);

INCLUDE_ASM("be/beintmission", getThis__19cBEMissionInterface);
#ifdef SKIP_ASM
// Same behaviour, 92-93%: retail stores the inlined constructor's fields before `instance`, this build
// stores `instance` first (see docs/problematic_functions.md, the getThis singletons).
cBEMissionInterface* cBEMissionInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BEMissionInt", 0, 0) cBEMissionInterface;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintmission", func_001532F0);

INCLUDE_ASM("be/beintmission", func_00153330);

INCLUDE_ASM("be/beintmission", func_00153350);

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

INCLUDE_ASM("be/beintmission", func_001533F8);

INCLUDE_ASM("be/beintmission", func_00153498);

INCLUDE_ASM("be/beintmission", func_00153520);

INCLUDE_ASM("be/beintmission", cBEMissionInterface_getCurrentCollectForPeak);

INCLUDE_ASM("be/beintmission", func_00153688);

INCLUDE_ASM("be/beintmission", func_00153708);

INCLUDE_ASM("be/beintmission", func_00153858);

INCLUDE_ASM("be/beintmission", func_001538E8);

INCLUDE_ASM("be/beintmission", func_001539A8);

INCLUDE_ASM("be/beintmission", func_00153B00);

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

INCLUDE_ASM("be/beintmission", func_00153DD0);

INCLUDE_ASM("be/beintmission", func_00153E28);

INCLUDE_ASM("be/beintmission", func_00153E80);

INCLUDE_ASM("be/beintmission", func_00153ED8);

INCLUDE_ASM("be/beintmission", func_00153F30);

INCLUDE_ASM("be/beintmission", func_00153F68);

INCLUDE_ASM("be/beintmission", func_00153FA0);

INCLUDE_ASM("be/beintmission", func_00153FD8);

INCLUDE_ASM("be/beintmission", func_00154010);

INCLUDE_ASM("be/beintmission", func_00154080);

INCLUDE_ASM("be/beintmission", func_001540F0);

INCLUDE_ASM("be/beintmission", func_00154160);

INCLUDE_ASM("be/beintmission", func_001541D0);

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
    return getNumberMissionsOnTrack(D_005305F0[0]);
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
    return getMissionIDOnTrack(mission, D_005305F0[0]);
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

INCLUDE_ASM("be/beintmission", func_00154760);

INCLUDE_ASM("be/beintmission", func_001547A0);

INCLUDE_ASM("be/beintmission", func_001547D8__Fv);
#ifdef SKIP_ASM
void func_001547D8() {}
#endif

INCLUDE_ASM("be/beintmission", func_001547E0__Fv);
#ifdef SKIP_ASM
void func_001547E0() {}
#endif

INCLUDE_ASM("be/beintmission", func_001547E8);

INCLUDE_ASM("be/beintmission", func_00154898);

INCLUDE_RODATA("be/beintmission", D_0045A848);

