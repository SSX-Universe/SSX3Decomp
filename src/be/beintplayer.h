#ifndef BE_BEINTPLAYER_H
#define BE_BEINTPLAYER_H

#include "common.h"
#include "be/belibrary.h"

// Back-end interface for the players' settings. Only the members decompiled so far are declared.
class cBENewPlayerInterface {
public:
    static int getPlayerID(int rider);
    static bool isMissionMan(int rider);
    void setPlayerName(int player, const char* name);
    int getPlayerCharID(int player) const;
    int getRiderCharID(int rider) const;
    void setRiderCheatCharID(int rider, int cheatCharID);
    int getRiderCheatCharID(int rider) const;
    int getControllerMapping(int rider) const;
    int getPlayerCtrlID(int player) const;
    void setRiderCharID(int rider, int charID);
    void setRiderCtrlID(int rider, int ctrlID);
    int getHumanRider(bool second);
    const char* getPlayerName(int player) const;
};

#endif /* BE_BEINTPLAYER_H */
