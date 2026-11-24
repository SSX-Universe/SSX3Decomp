#include "common.h"
#include "be/beintplayer.h"
#include <string.h>

INCLUDE_ASM("be/beintplayer", cBENewPlayerInterface_cBENewPlayerInterface);

INCLUDE_ASM("be/beintplayer", cBENewPlayerInterface_getThis);

INCLUDE_ASM("be/beintplayer", func_001459B8);

INCLUDE_ASM("be/beintplayer", func_00145A98);

INCLUDE_ASM("be/beintplayer", func_00145B20);

INCLUDE_ASM("be/beintplayer", cBENewPlayerInterface_defaultCtrl);

INCLUDE_ASM("be/beintplayer", func_00145C38);

INCLUDE_ASM("be/beintplayer", func_00145CB0);

INCLUDE_ASM("be/beintplayer", func_00145D38);

INCLUDE_ASM("be/beintplayer", setFirstTimeOnTrack__C21cBENewPlayerInterfacebi13eBELocationID);

INCLUDE_ASM("be/beintplayer", func_00145E68);

INCLUDE_ASM("be/beintplayer", func_00145EF0);

INCLUDE_ASM("be/beintplayer", cBENewPlayerInterface_isPeakLocked);

INCLUDE_ASM("be/beintplayer", cBENewPlayerInterface_isPeakLocked1);

INCLUDE_ASM("be/beintplayer", func_00146070);

INCLUDE_ASM("be/beintplayer", func_00146150);

INCLUDE_ASM("be/beintplayer", func_00146320);

INCLUDE_ASM("be/beintplayer", isEventLocked__21cBENewPlayerInterfacei13eBECharacters12eBEGameEvent);

INCLUDE_ASM("be/beintplayer", func_001466A0);

INCLUDE_ASM("be/beintplayer", func_001468B0);

INCLUDE_ASM("be/beintplayer", getTrackMedal__C18cBERewardInterfaceiiii);

INCLUDE_ASM("be/beintplayer", func_00146C10);

INCLUDE_ASM("be/beintplayer", getLastHub__C21cBENewPlayerInterfacei);

INCLUDE_ASM("be/beintplayer", func_00146E10);

INCLUDE_ASM("be/beintplayer", getHumanRider__21cBENewPlayerInterfaceb);

INCLUDE_ASM("be/beintplayer", func_00146F40);

INCLUDE_ASM("be/beintplayer", func_00146F88);

INCLUDE_ASM("be/beintplayer", setPlayerName__21cBENewPlayerInterfaceiPCc);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setPlayerName(int player, const char* name)
{
    strncpy(cBELibrary::playerDB[player].strUserName, name, 12);
}
#endif

INCLUDE_ASM("be/beintplayer", getPlayerName__C21cBENewPlayerInterfacei);

INCLUDE_ASM("be/beintplayer", setRiderCtrlID__21cBENewPlayerInterfaceii);

INCLUDE_ASM("be/beintplayer", func_00147290);

INCLUDE_ASM("be/beintplayer", func_001472C8);

INCLUDE_ASM("be/beintplayer", getPlayerCtrlID__C21cBENewPlayerInterfacei);

INCLUDE_ASM("be/beintplayer", setRiderCharID__21cBENewPlayerInterfaceii);

INCLUDE_ASM("be/beintplayer", getRiderCharID__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getRiderCharID(int rider) const
{
    int player = getPlayerID(rider);
    return cBELibrary::playerDB[player].cCharacterID;
}
#endif

INCLUDE_ASM("be/beintplayer", setRiderCheatCharID__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setRiderCheatCharID(int rider, int cheatCharID)
{
    cBELibrary::playerDB[getPlayerID(rider)].cCheatCharacterID = cheatCharID;
}
#endif

INCLUDE_ASM("be/beintplayer", getRiderCheatCharID__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getRiderCheatCharID(int rider) const
{
    int player = getPlayerID(rider);
    return cBELibrary::playerDB[player].cCheatCharacterID;
}
#endif

INCLUDE_ASM("be/beintplayer", func_00147448);

INCLUDE_ASM("be/beintplayer", getPlayerCharID__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getPlayerCharID(int player) const
{
    return cBELibrary::playerDB[player].cCharacterID;
}
#endif

INCLUDE_ASM("be/beintplayer", func_001474A8);

INCLUDE_ASM("be/beintplayer", func_001474C8);

INCLUDE_ASM("be/beintplayer", func_001474E8);

INCLUDE_ASM("be/beintplayer", func_00147528);

INCLUDE_ASM("be/beintplayer", func_00147580);

INCLUDE_ASM("be/beintplayer", func_001475C0);

INCLUDE_ASM("be/beintplayer", getControllerMapping__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getControllerMapping(int rider) const
{
    return cBELibrary::playerDB[getPlayerID(rider)].cControlMap;
}
#endif

INCLUDE_ASM("be/beintplayer", func_00147658);

INCLUDE_ASM("be/beintplayer", func_00147698);

INCLUDE_ASM("be/beintplayer", func_001476D8);

INCLUDE_ASM("be/beintplayer", func_00147718);

INCLUDE_ASM("be/beintplayer", func_00147758);

INCLUDE_ASM("be/beintplayer", getPlayerID__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
// Maps a rider to the player playing it.
int cBENewPlayerInterface::getPlayerID(int rider)
{
    return cBELibrary::raceDB.playerID[rider];
}
#endif

INCLUDE_ASM("be/beintplayer", func_001477B0);

INCLUDE_ASM("be/beintplayer", isMissionMan__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
bool cBENewPlayerInterface::isMissionMan(int rider)
{
    return cBELibrary::playerDB[getPlayerID(rider)].iIsMissionMan;
}
#endif

INCLUDE_ASM("be/beintplayer", func_00147828);

INCLUDE_ASM("be/beintplayer", cBENewPlayerInterface_resetFromMissionMan);

