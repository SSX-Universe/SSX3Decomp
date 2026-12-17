#ifndef BE_BEINTPLAYER_H
#define BE_BEINTPLAYER_H

#pragma interface

#include "common.h"
#include "be/be.h"
#include "be/belibrary.h"

class cReplayFramePtr;

// Base of the back-end interfaces. PS2 bools are 4 bytes, so the vtable pointer sits at 0xC.
class cBEInterface {
public:
    cBEInterface() : bIsActive(false) {}
    // For the interfaces whose retail constructor leaves bIsActive alone (cBEScoreInterface).
    enum eNoInit { kNoInit };
    cBEInterface(eNoInit) {}
    // Not pure: the PSP build has empty bodies, and retail's cBERewardInterface and cBEBoltInterface override
    // neither, so they store this class's vtable (0x0045AE88).
    virtual void submit() {}
    virtual void discard() {}
    virtual void writeToReplayFrame(cReplayFramePtr* data) {}
    virtual void readFromReplayFrame(cReplayFramePtr* data) {}

    /* 0x0 */ bool bCanSubmit;
    /* 0x4 */ bool bDataChanged;
    /* 0x8 */ bool bIsActive;
    // vtable pointer at 0xC
};

// Back-end interface for the players' settings. Only the members decompiled so far are declared.
class cBENewPlayerInterface : public cBEInterface {
public:
    cBENewPlayerInterface();
    virtual void submit();
    virtual void discard();
    void ingameSubmit();
    void defaultCtrl();
    static cBENewPlayerInterface* getThis();

    static cBENewPlayerInterface* instance;
    static cBEPlayerDB tempPlayers[]; // the players being edited; discard() copies cBELibrary::playerDB back in
    static int getPlayerID(int rider);
    eBELocationID getLastHub(int iRider) const;
    // The player profile difficulty (the PSP eBEDifficultyLevel); the PS2 adds a race-mode flag (PSP call site).
    int getDifficultyLevel(bool race) const;
    bool isRivalChallengePlayed(int iRider, eBEPeakID peakID, bool isTime) const;
    void setRivalChallengePlayed(int iRider, eBEPeakID peakID, bool isTime, bool bLocked);
    void setLastHub(int iRider, eBELocationID locHub);
    bool isFirstTimeWC(int iRider) const;
    int isFirstTimeOnTrack(int iRider, eBELocationID locTrack) const;
    void setFirstTimeOnTrack(bool value, int iRider, eBELocationID locTrack) const;
    void setIsFirstTimeWC(int iRider, bool var);
    bool isPeakLocked(int iRider, eBEPeakID peak) const;
    bool hasVisitedPeakWC(int rider, eBEPeakID peak) const;
    bool hasPlayedEvent(int rider, eBELocationID location, eBEGameEvent gameEvent) const;
    void setPeakLocked(int rider, eBEPeakID peak, bool locked);
    bool isRivalEventLocked(int rider);
    void setRivalEventLocked(int rider, eBECharacters character, eBEPeakID peak, bool isTime, bool locked);
    // The rider's name (0x146F88; see docs/unnamed_symbols.md).
    const char* getUserName(int rider);
    bool isRivalEventLocked(int rider, eBECharacters character, eBEPeakID peak, bool isTime);
    // The peak challenges (events 6-11).
    bool isEventLocked(int iRider, eBECharacters character, eBEGameEvent event);
    void setEventLocked(int rider, eBECharacters character, eBEGameEvent gameEvent, bool locked);
    bool isPeakLocked(int iProfileIndex, eBECharacters iCharacterID, eBEPeakID peak) const;
    static bool isMissionMan(int rider);
    static void setToMissionMan(int rider);
    void setPlayerName(int iPlayer, const char* var);
    void setPlayerCharID(int iPlayer, int var);
    int getPlayerCharID(int iPlayer) const;
    int getPlayerCheatCharID(int iPlayer) const;
    int getRiderCharID(int iRider) const;
    void resetFromMissionMan(int iRider);
    void setRiderCheatCharID(int iRider, int var);
    int getRiderCheatCharID(int iRider) const;
    int getControllerMapping(int iRider) const;
    void setControllerMapping(int iRider, int map);
    void setPlayerCtrlID(int iPlayer, int var);
    int getPlayerCtrlID(int iPlayer) const;
    void setRiderCharID(int iRider, int var);
    void setRiderCtrlID(int iRider, int var);
    int getRiderCtrlID(int iRider) const;
    int getHumanRider(bool bSecond);
    const char* getPlayerName(int iPlayer) const;
    static void purgeInterface();
    static void setNewPlayerActive(bool value);
    void setUserName(int rider, const char* name); // descriptive name
    void setPlayerCheatCharID(int player, int charID);
    int getUseDualShock(int rider);
    void setUseDualShock(int rider, bool value);
    int getHelpDone(int rider);
    void setHelpDone(int rider, bool value);
    int getCamera(int rider);
    void setCamera(int rider, int value);
    // Unnamed: cGMRaceHandler::raceFinish calls the first when the player wins a heat by a wide margin and the
    // second when the player goes out of the event early (both with 1).
    void raiseDifficulty(int race); // descriptive name
    void lowerDifficulty(int race); // descriptive name
    int func_00147718(int rider);
    void func_00147758(int rider, int value);
    int getRiderHumanIndex(int player);
    // The rider's message list, one of its flags, and setting a flag (see docs/unnamed_symbols.md).
    tMessageList* getMessages(int rider); // descriptive name
    bool getFlag(int rider, int flag); // descriptive name
    void setFlag(int rider, int flag, bool value); // descriptive name
    unsigned int getNumRaceMedalsOnPeak(int rider, eBEPeakID peak) const;
    unsigned int getNumFreestyleMedalsOnPeak(int rider, eBEPeakID peak) const;
    void setDifficultyLevel(int level, bool race);
};


// Out-of-line copies in inline/beintplayer_15BC88 (#pragma implementation).

inline void cBENewPlayerInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}

inline void cBENewPlayerInterface::setNewPlayerActive(bool value)
{
    instance->bIsActive = value;
}

#endif /* BE_BEINTPLAYER_H */
