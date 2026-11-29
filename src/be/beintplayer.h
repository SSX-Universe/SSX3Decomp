#ifndef BE_BEINTPLAYER_H
#define BE_BEINTPLAYER_H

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
    virtual void submit() = 0;
    virtual void discard() = 0;
    virtual void writeToReplayFrame(cReplayFramePtr* frame);
    virtual void readFromReplayFrame(cReplayFramePtr* frame);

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
    bool isRivalChallengePlayed(int rider, eBEPeakID peak, bool isTime) const;
    void setRivalChallengePlayed(int rider, eBEPeakID peak, bool isTime, bool played);
    void setLastHub(int rider, eBELocationID hub);
    int isFirstTimeWC(int rider) const;
    int isFirstTimeOnTrack(int rider, eBELocationID location) const;
    void setFirstTimeOnTrack(bool firstTime, int rider, eBELocationID location) const;
    void setIsFirstTimeWC(int rider, bool value);
    bool isPeakLocked(int rider, eBEPeakID peak) const;
    bool isRivalEventLocked(int rider, eBECharacters character, eBEPeakID peak, bool isTime);
    // Whether one of events 6-11 is locked (0x146A70; see docs/unnamed_symbols.md).
    bool func_00146A70(int rider, int character, int gameEvent);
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
};

#endif /* BE_BEINTPLAYER_H */
