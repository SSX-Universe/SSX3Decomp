#ifndef BE_BEINTMISSION_H
#define BE_BEINTMISSION_H
#pragma interface

#include "common.h"
#include "be/beintplayer.h"
#include "be/be.h"
#include "be/belibrary.h"

// The location missions are looked up for (unnamed global; the PSP build reads it as a field of a larger
// structure, which isn't identified yet). Reached by absolute address, so it's declared without a size.


// Back-end interface to the mission lists. Only the members decompiled so far are declared.
class cBEMissionInterface : public cBEInterface {
public:
    unsigned int getNextSessionID() const { return nextSessionID; } // PSP names
    void setNextSessionID(unsigned int id) { nextSessionID = id; }
    virtual void submit();
    virtual void discard();
    virtual void readFromReplayFrame(cReplayFramePtr* data);
    cBEMissionInterface() : cBEInterface(kNoInit) {}
    static cBEMissionInterface* getThis();
    void writeToReplayFrame(cReplayFramePtr* data);

    static cBEMissionInterface* instance;

    // getThis allocates 0x14 bytes, so one 4-byte member follows the base: the PSP build's nextSessionID (its
    // m_bMissionSetFromFE and m_missionSet are not in the PS2 class).
    /* 0x10 */ unsigned int nextSessionID;
    int getNumberSessionsOnTrack(eBELocationID locID) const;
    bool isMissionReady(unsigned int uiMissionId) const;
    bool isMissionLocked(unsigned int uiMissionId) const;
    bool isMissionAvailable(unsigned int uiMissionId) const;
    bool isMissionShowIcon(unsigned int uiMissionId) const;
    void setIsLocked(unsigned int uiMissionId, bool var);
    void setIsReady(unsigned int uiMissionId, bool var);
    void setIsAvailable(unsigned int uiMissionId, bool var);
    void setIsCompleted(unsigned int uiMissionId, bool var);
    void setIsShowIcon(unsigned int uiMissionId, bool var);
    int getCurrentCollectForMnt(int iRider, unsigned int uiCollectGroup) const;
    int getCurrentCollectByType(int iRider, unsigned int uiCollectGroup) const;
    void setBit(int iRider, int iBitIndex, unsigned int uiCollectGroup);
    unsigned int* getCollectBits(int rider, unsigned int poolId);
    void setBits(int rider, unsigned int poolId, const unsigned int* bits);
    int getTotalCollectForMnt(unsigned int kind) const;
    int getTotalCollectByType(unsigned int kind) const;
    bool isBitSet(int iRider, int iBitIndex, unsigned int uiCollectGroup) const;
    bool isSessionPoint(int iIdx, eBELocationID locID) const;
    int getMissionIdx(unsigned int uiMissionId) const;
    unsigned int getNextMissionID(unsigned int uiMissionId) const;
    int getLocationID(unsigned int uiMissionId) const;
    int getDiffLevel(unsigned int uiMissionId) const;
    int getNumberMissionsOnTrack(eBELocationID locID) const;
    int getNumberMissionsOnPeak(eBEPeakID peak) const;
    int getTotalCollectForSection(eBELocationID locID) const;
    int getCurrentCollectForSection(int iRider, eBELocationID locID) const;
    int getTotalCollectForPeak(eBEPeakID peak) const;
    // How many of a peak's collectibles one career has; see docs/unnamed_symbols.md.
    int getCurrentCollectForPeakByChar(int iProfileIndex, eBECharacters iCharacterID, eBEPeakID peak) const;
    int getCollectiblesForPeak(int profile, eBECharacters character, eBEPeakID peak) const;
    int getNumberCompletedMissionsOnTrack(eBELocationID location) const; // PSP: (location, medal); PS2 callers pass no medal
    int getCurrentCollectForPeak(int aiIndex, eBEPeakID peak) const;
    int getNumberCompletedMissionsOnPeak(eBEPeakID peak) const;
    tBEPictureDB getPictureDBRecord(eBELocationID locID) const;
    const char* getPictureFileName(eBELocationID locID) const;
    int getNumberCompletedMissionsOnPeakByChar(int iProfileIndex, eBECharacters iCharacterID, eBEPeakID peak) const;
    int getNumberMissions() const;
    unsigned short* getMissionName(unsigned int uiMissionId);
    unsigned short* getMissionNameID(unsigned int uiMissionId);
    unsigned short* getMissionLongDesc(unsigned int uiMissionId);
    bool isMissionCompleted(unsigned int uiMissionId) const;
    unsigned int getMissionID(int iIdx) const;
    unsigned int getMissionIDOnTrack(int iIdx, eBELocationID locID) const;
    static void purgeInterface();
    static void setMissionActive(bool value);
    int getPoints(unsigned int missionID) const;
    int getAudioType(unsigned int missionID) const;
    void addStreamData(unsigned int sectionId, tBEMissionInfoDB* mission, int numMissions); // empty, as in the PSP build
    void remStreamData(unsigned int sectionId);
};


// Out-of-line copies in inline/beintmission_15BCC0 (#pragma implementation).

inline void cBEMissionInterface::submit() {}

inline void cBEMissionInterface::discard() {}

inline void cBEMissionInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}

inline void cBEMissionInterface::setMissionActive(bool value)
{
    instance->bIsActive = value;
}

#endif /* BE_BEINTMISSION_H */
