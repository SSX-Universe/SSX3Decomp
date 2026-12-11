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
    virtual void readFromReplayFrame(cReplayFramePtr* frame);
    cBEMissionInterface() : cBEInterface(kNoInit) {}
    static cBEMissionInterface* getThis();
    void writeToReplayFrame(cReplayFramePtr* frame);

    static cBEMissionInterface* instance;

    // getThis allocates 0x14 bytes, so one 4-byte member follows the base: the PSP build's nextSessionID (its
    // m_bMissionSetFromFE and m_missionSet are not in the PS2 class).
    /* 0x10 */ unsigned int nextSessionID;
    int getNumberSessionsOnTrack(eBELocationID location) const;
    bool isMissionReady(unsigned int missionID) const;
    bool isMissionLocked(unsigned int missionID) const;
    bool isMissionAvailable(unsigned int missionID) const;
    bool isMissionShowIcon(unsigned int missionID) const;
    void setIsLocked(unsigned int missionID, bool value);
    void setIsReady(unsigned int missionID, bool value);
    void setIsAvailable(unsigned int missionID, bool value);
    void setIsCompleted(unsigned int missionID, bool value);
    void setIsShowIcon(unsigned int missionID, bool value);
    int getCurrentCollectForMnt(int rider, unsigned int kind) const;
    int getCurrentCollectByType(int rider, unsigned int kind) const;
    void setBit(int rider, int bit, unsigned int poolId);
    unsigned int* getCollectBits(int rider, unsigned int poolId);
    void setBits(int rider, unsigned int poolId, const unsigned int* bits);
    int getTotalCollectForMnt(unsigned int kind) const;
    int getTotalCollectByType(unsigned int kind) const;
    bool isBitSet(int rider, int bit, unsigned int poolId) const;
    bool isSessionPoint(int index, eBELocationID location) const;
    int getMissionIdx(unsigned int missionID) const;
    unsigned int getNextMissionID(unsigned int missionID) const;
    int getLocationID(unsigned int missionID) const;
    int getDiffLevel(unsigned int missionID) const;
    int getNumberMissionsOnTrack(eBELocationID location) const;
    int getNumberMissionsOnPeak(eBEPeakID peak) const;
    int getTotalCollectForSection(eBELocationID location) const;
    int getCurrentCollectForSection(int rider, eBELocationID location) const;
    int getTotalCollectForPeak(eBEPeakID peak) const;
    // How many of a peak's collectibles one career has; see docs/unnamed_symbols.md.
    int getCurrentCollectForPeakByChar(int profile, eBECharacters character, eBEPeakID peak) const;
    int getCollectiblesForPeak(int profile, eBECharacters character, eBEPeakID peak) const;
    int getNumberCompletedMissionsOnTrack(eBELocationID location) const; // PSP: (location, medal); PS2 callers pass no medal
    int getCurrentCollectForPeak(int aiIndex, eBEPeakID peak) const;
    int getNumberCompletedMissionsOnPeak(eBEPeakID peak) const;
    tBEPictureDB getPictureDBRecord(eBELocationID location) const;
    const char* getPictureFileName(eBELocationID location) const;
    int getNumberCompletedMissionsOnPeakByChar(int profile, eBECharacters character, eBEPeakID peak) const;
    int getNumberMissions() const;
    unsigned short* getMissionName(unsigned int missionID);
    unsigned short* getMissionNameID(unsigned int missionID);
    unsigned short* getMissionLongDesc(unsigned int missionID);
    bool isMissionCompleted(unsigned int missionID) const;
    unsigned int getMissionID(int mission) const;
    unsigned int getMissionIDOnTrack(int mission, eBELocationID location) const;
    static void purgeInterface();
    static void setMissionActive(bool value);
    int getPoints(unsigned int missionID) const;
    int getAudioType(unsigned int missionID) const;
    void addStreamData(unsigned int missionID, tBEMissionInfoDB* info, int count); // empty, as in the PSP build
    void remStreamData(unsigned int missionID);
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
