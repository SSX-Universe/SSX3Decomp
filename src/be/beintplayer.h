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
    virtual void writeToReplayFrame(cReplayFramePtr* frame) {}
    virtual void readFromReplayFrame(cReplayFramePtr* frame) {}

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
    eBELocationID getLastHub(int rider) const;
    // The player profile difficulty (the PSP eBEDifficultyLevel); the PS2 adds a race-mode flag (PSP call site).
    int getDifficultyLevel(bool race) const;
    bool isRivalChallengePlayed(int rider, eBEPeakID peak, bool isTime) const;
    void setRivalChallengePlayed(int rider, eBEPeakID peak, bool isTime, bool played);
    void setLastHub(int rider, eBELocationID hub);
    bool isFirstTimeWC(int rider) const;
    int isFirstTimeOnTrack(int rider, eBELocationID location) const;
    void setFirstTimeOnTrack(bool firstTime, int rider, eBELocationID location) const;
    void setIsFirstTimeWC(int rider, bool value);
    bool isPeakLocked(int rider, eBEPeakID peak) const;
    bool hasVisitedPeakWC(int rider, eBEPeakID peak) const;
    bool hasPlayedEvent(int rider, eBELocationID location, eBEGameEvent gameEvent) const;
    void setPeakLocked(int rider, eBEPeakID peak, bool locked);
    bool isRivalEventLocked(int rider);
    void setRivalEventLocked(int rider, eBECharacters character, eBEPeakID peak, bool isTime, bool locked);
    // The rider's name (0x146F88; see docs/unnamed_symbols.md).
    const char* getUserName(int rider); // descriptive name
    bool isRivalEventLocked(int rider, eBECharacters character, eBEPeakID peak, bool isTime);
    // The peak challenges (events 6-11).
    bool isEventLocked(int rider, eBECharacters character, eBEGameEvent gameEvent);
    void setEventLocked(int rider, eBECharacters character, eBEGameEvent gameEvent, bool locked);
    bool isPeakLocked(int profile, eBECharacters character, eBEPeakID peak) const;
    static bool isMissionMan(int rider);
    static void setToMissionMan(int rider);
    void setPlayerName(int player, const char* name);
    void setPlayerCharID(int player, int charID);
    int getPlayerCharID(int player) const;
    int getPlayerCheatCharID(int player) const;
    int getRiderCharID(int rider) const;
    void resetFromMissionMan(int rider);
    void setRiderCheatCharID(int rider, int cheatCharID);
    int getRiderCheatCharID(int rider) const;
    int getControllerMapping(int rider) const;
    void setControllerMapping(int rider, int controlMap);
    void setPlayerCtrlID(int player, int ctrlID);
    int getPlayerCtrlID(int player) const;
    void setRiderCharID(int rider, int charID);
    void setRiderCtrlID(int rider, int ctrlID);
    int getRiderCtrlID(int rider) const;
    int getHumanRider(bool second);
    const char* getPlayerName(int player) const;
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
    tUnknownMessageList* getMessages(int rider); // descriptive name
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
