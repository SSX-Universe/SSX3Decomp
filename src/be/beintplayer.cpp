#include "common.h"
#include "bx/memman.h"
#include "util/bxustr.h"
#include "bx/hashname.h"
#include "fe/felocale.h"
#include "main/ssxapp.h"
#include "be/beintplayer.h"
#include "be/bedbprofile.h"
#include "be/beintnetwork.h"
#include "be/beintoption.h"
#include <stdio.h>
#include <string.h>
#include "be/belibrary.h"

INCLUDE_ASM("be/beintplayer", __21cBENewPlayerInterface);
#ifdef SKIP_ASM
cBENewPlayerInterface::cBENewPlayerInterface()
{
    discard();
    defaultCtrl();
}
#endif

INCLUDE_ASM("be/beintplayer", getThis__21cBENewPlayerInterface);
#ifdef SKIP_ASM
// The player interface singleton, created on first use.
cBENewPlayerInterface* cBENewPlayerInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BENewPlayerInt", 0, 0) cBENewPlayerInterface;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintplayer", submit__21cBENewPlayerInterface);
#ifdef SKIP_ASM
// Copies the working players back into the library; while the singleton is inactive only the in-game
// settings are copied.
void cBENewPlayerInterface::submit()
{
    if (instance->bIsActive) {
        memcpy(cBELibrary::playerDB, tempPlayers, sizeof(cBEPlayerDB) * 6);
    } else {
        ingameSubmit();
    }
}
#endif

INCLUDE_ASM("be/beintplayer", ingameSubmit__21cBENewPlayerInterface);
#ifdef SKIP_ASM
// Copies the edited players' names and rumble settings into the library's players.
void cBENewPlayerInterface::ingameSubmit()
{
    for (int i = 0; i < 6; i++) {
        cBELibrary::playerDB[i].iUseDualShock = tempPlayers[i].iUseDualShock;
        strncpy(cBELibrary::playerDB[i].strUserName, tempPlayers[i].strUserName, 12);
    }
}
#endif

INCLUDE_ASM("be/beintplayer", discard__21cBENewPlayerInterface);
#ifdef SKIP_ASM
// Reloads the working copy of the players from the library.
void cBENewPlayerInterface::discard()
{
    memcpy(tempPlayers, cBELibrary::playerDB, sizeof(cBEPlayerDB) * 6);
}
#endif

INCLUDE_ASM("be/beintplayer", defaultCtrl__21cBENewPlayerInterface);
#ifdef SKIP_ASM
// Gives every player the default control scheme, then reloads the working copy.
void cBENewPlayerInterface::defaultCtrl()
{
    for (int i = 0; i < 6; i++) {
        cBELibrary::playerDB[i].cControlMap = 0;
        cBELibrary::playerDB[i].iUseDualShock = 1;
    }
    discard();
}
#endif

INCLUDE_ASM("be/beintplayer", isFirstTimeWC__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
bool cBENewPlayerInterface::isFirstTimeWC(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int player = getPlayerID(iRider);
    return cBELibrary::profileLib[profile].charProfile[tempPlayers[player].cCharacterID].bFirstTimeWorldCircuit;
}
#endif

INCLUDE_ASM("be/beintplayer", setIsFirstTimeWC__21cBENewPlayerInterfaceib);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setIsFirstTimeWC(int iRider, bool var)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int player = getPlayerID(iRider);
    cBELibrary::profileLib[profile].charProfile[tempPlayers[player].cCharacterID].bFirstTimeWorldCircuit = var;
}
#endif

INCLUDE_ASM("be/beintplayer", isFirstTimeOnTrack__C21cBENewPlayerInterfacei13eBELocationID);
#ifdef SKIP_ASM
int cBENewPlayerInterface::isFirstTimeOnTrack(int iRider, eBELocationID locTrack) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int player = getPlayerID(iRider);
    return !cBELibrary::profileLib[profile].charProfile[tempPlayers[player].cCharacterID].hasVisitedLocation(locTrack);
}
#endif

INCLUDE_ASM("be/beintplayer", setFirstTimeOnTrack__C21cBENewPlayerInterfacebi13eBELocationID);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setFirstTimeOnTrack(bool value, int iRider, eBELocationID locTrack) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int player = getPlayerID(iRider);
    cBELibrary::profileLib[profile].charProfile[tempPlayers[player].cCharacterID].setLocationVisited(locTrack, !value);
}
#endif

INCLUDE_ASM("be/beintplayer", hasVisitedPeakWC__C21cBENewPlayerInterfacei9eBEPeakID);
#ifdef SKIP_ASM
bool cBENewPlayerInterface::hasVisitedPeakWC(int rider, eBEPeakID peak) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int player = getPlayerID(rider);
    return cBELibrary::profileLib[profile].charProfile[tempPlayers[player].cCharacterID].hasVisitedPeak(peak);
}
#endif

INCLUDE_ASM("be/beintplayer", hasPlayedEvent__C21cBENewPlayerInterfacei13eBELocationID12eBEGameEvent);
#ifdef SKIP_ASM
bool cBENewPlayerInterface::hasPlayedEvent(int rider, eBELocationID location, eBEGameEvent gameEvent) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int player = getPlayerID(rider);
    cBECharProfileDB* record =
        reinterpret_cast<cBECharProfileDB*>(&cBELibrary::profileLib[profile].charProfile[tempPlayers[player].cCharacterID]);
    return record->getScoreStats(location, gameEvent)->hasPlayed != 0;
}
#endif

// Peak 1 is never locked.
INCLUDE_ASM("be/beintplayer", isPeakLocked__C21cBENewPlayerInterfacei13eBECharacters9eBEPeakID);
#ifdef SKIP_ASM
bool cBENewPlayerInterface::isPeakLocked(int iProfileIndex, eBECharacters iCharacterID, eBEPeakID peak) const
{
    if (peak != kPEAK_1) {
        if (peak == kPEAK_2) {
            return cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID].bPeak2Locked;
        }
        return cBELibrary::profileLib[iProfileIndex].charProfile[iCharacterID].bPeak3Locked;
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintplayer", isPeakLocked__C21cBENewPlayerInterfacei9eBEPeakID);
#ifdef SKIP_ASM
bool cBENewPlayerInterface::isPeakLocked(int iRider, eBEPeakID peak) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    return isPeakLocked(profile, (eBECharacters)cBELibrary::getCharacterID(iRider), peak);
}
#endif

INCLUDE_ASM("be/beintplayer", setPeakLocked__21cBENewPlayerInterfacei9eBEPeakIDb);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setPeakLocked(int rider, eBEPeakID peak, bool locked)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int player = getPlayerID(rider);
    char character = tempPlayers[player].cCharacterID;
    if (peak == kPEAK_2) {
        cBELibrary::profileLib[profile].charProfile[character].bPeak2Locked = locked;
    } else {
        cBELibrary::profileLib[profile].charProfile[character].bPeak3Locked = locked;
    }
}
#endif

INCLUDE_ASM("be/beintplayer", isRivalChallengePlayed__C21cBENewPlayerInterfacei9eBEPeakIDb);
#ifdef SKIP_ASM
bool cBENewPlayerInterface::isRivalChallengePlayed(int iRider, eBEPeakID peakID, bool isTime) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int player = getPlayerID(iRider);
    char character = tempPlayers[player].cCharacterID;
    if (isTime) {
        if (peakID == kPEAK_1) {
            return cBELibrary::profileLib[profile].charProfile[character].bPeak1RivalTimeChallengePlayed;
        } else if (peakID == kPEAK_2) {
            return cBELibrary::profileLib[profile].charProfile[character].bPeak2RivalTimeChallengePlayed;
        } else if (peakID == kPEAK_3) {
            return cBELibrary::profileLib[profile].charProfile[character].bPeak3RivalTimeChallengePlayed;
        }
    } else {
        if (peakID == kPEAK_1) {
            return cBELibrary::profileLib[profile].charProfile[character].bPeak1RivalPtsChallengePlayed;
        } else if (peakID == kPEAK_2) {
            return cBELibrary::profileLib[profile].charProfile[character].bPeak2RivalPtsChallengePlayed;
        } else if (peakID == kPEAK_3) {
            return cBELibrary::profileLib[profile].charProfile[character].bPeak3RivalPtsChallengePlayed;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintplayer", setRivalChallengePlayed__21cBENewPlayerInterfacei9eBEPeakIDbT3);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setRivalChallengePlayed(int iRider, eBEPeakID peakID, bool isTime, bool bLocked)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int player = getPlayerID(iRider);
    char character = tempPlayers[player].cCharacterID;
    if (isTime) {
        if (peakID == kPEAK_1) {
            cBELibrary::profileLib[profile].charProfile[character].bPeak1RivalTimeChallengePlayed = bLocked;
        } else if (peakID == kPEAK_2) {
            cBELibrary::profileLib[profile].charProfile[character].bPeak2RivalTimeChallengePlayed = bLocked;
        } else if (peakID == kPEAK_3) {
            cBELibrary::profileLib[profile].charProfile[character].bPeak3RivalTimeChallengePlayed = bLocked;
        }
    } else {
        if (peakID == kPEAK_1) {
            cBELibrary::profileLib[profile].charProfile[character].bPeak1RivalPtsChallengePlayed = bLocked;
        } else if (peakID == kPEAK_2) {
            cBELibrary::profileLib[profile].charProfile[character].bPeak2RivalPtsChallengePlayed = bLocked;
        } else if (peakID == kPEAK_3) {
            cBELibrary::profileLib[profile].charProfile[character].bPeak3RivalPtsChallengePlayed = bLocked;
        }
    }
}
#endif

INCLUDE_ASM("be/beintplayer", isRivalEventLocked__21cBENewPlayerInterfacei13eBECharacters9eBEPeakIDb);
#ifdef SKIP_ASM
bool cBENewPlayerInterface::isRivalEventLocked(int rider, eBECharacters character, eBEPeakID peak, bool isTime)
{
    int profile = cBELibrary::getProfileIndex(rider);
    if (isTime) {
        switch (peak) {
        case kPEAK_1:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak1TimeRCLocked;
        case kPEAK_2:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak2TimeRCLocked;
        case kPEAK_3:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak3TimeRCLocked;
        }
    } else {
        switch (peak) {
        case kPEAK_1:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak1FreeRCLocked;
        case kPEAK_2:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak2FreeRCLocked;
        case kPEAK_3:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak3FreeRCLocked;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintplayer", isRivalEventLocked__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
// Whether the rival event on the current race's peak is locked for the rider's character.
bool cBENewPlayerInterface::isRivalEventLocked(int rider)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int player = getPlayerID(rider);
    char character = tempPlayers[player].cCharacterID;
    eBEPeakID peak = cBELibrary::locationDB[cBELibrary::raceDB.iLocationIdx].segmentID;
    if (cBELibrary::raceDB.cGameMode == kGAMEMODE_TIMECHALLENGE) {
        switch (peak) {
        case kPEAK_1:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak1TimeRCLocked;
        case kPEAK_2:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak2TimeRCLocked;
        case kPEAK_3:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak3TimeRCLocked;
        }
    } else {
        switch (peak) {
        case kPEAK_1:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak1FreeRCLocked;
        case kPEAK_2:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak2FreeRCLocked;
        case kPEAK_3:
            return cBELibrary::profileLib[profile].charProfile[character].bPeak3FreeRCLocked;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintplayer", setRivalEventLocked__21cBENewPlayerInterfacei13eBECharacters9eBEPeakIDbT4);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setRivalEventLocked(int rider, eBECharacters character, eBEPeakID peak, bool isTime,
                                                bool locked)
{
    int profile = cBELibrary::getProfileIndex(rider);
    if (isTime) {
        switch (peak) {
        case kPEAK_1:
            cBELibrary::profileLib[profile].charProfile[character].bPeak1TimeRCLocked = locked;
            break;
        case kPEAK_2:
            cBELibrary::profileLib[profile].charProfile[character].bPeak2TimeRCLocked = locked;
            break;
        case kPEAK_3:
            cBELibrary::profileLib[profile].charProfile[character].bPeak3TimeRCLocked = locked;
            break;
        }
    } else {
        switch (peak) {
        case kPEAK_1:
            cBELibrary::profileLib[profile].charProfile[character].bPeak1FreeRCLocked = locked;
            break;
        case kPEAK_2:
            cBELibrary::profileLib[profile].charProfile[character].bPeak2FreeRCLocked = locked;
            break;
        case kPEAK_3:
            cBELibrary::profileLib[profile].charProfile[character].bPeak3FreeRCLocked = locked;
            break;
        }
    }
}
#endif

INCLUDE_RODATA("be/beintplayer", jtbl_0045A100);

INCLUDE_RODATA("be/beintplayer", jtbl_0045A150);

INCLUDE_RODATA("be/beintplayer", jtbl_0045A1A0);

INCLUDE_RODATA("be/beintplayer", D_0045A1D8);

INCLUDE_ASM("be/beintplayer", isEventLocked__21cBENewPlayerInterfacei13eBECharacters12eBEGameEvent);
#ifdef SKIP_ASM
// Events 6-11 are the peak challenges: one less than the PSP's eBEGameEvent values.
bool cBENewPlayerInterface::isEventLocked(int iRider, eBECharacters character, eBEGameEvent event)
{
    int p = cBELibrary::getProfileIndex(iRider);
    switch (event) {
    case kGAMEEVENT_TIME_PEAK1: // time challenge, peak 1
        return cBELibrary::profileLib[p].charProfile[character].bPeak1TCLocked;
    case kGAMEEVENT_TIME_PEAK2: // time challenge, peak 2
        return cBELibrary::profileLib[p].charProfile[character].bPeak2TCLocked;
    case kGAMEEVENT_TIME_PEAK3: // time challenge, peak 3
        return cBELibrary::profileLib[p].charProfile[character].bPeak3TCLocked;
    case kGAMEEVENT_POINTS_PEAK1: // freestyle challenge, peak 1
        return cBELibrary::profileLib[p].charProfile[character].bPeak1FCLocked;
    case kGAMEEVENT_POINTS_PEAK2: // freestyle challenge, peak 2
        return cBELibrary::profileLib[p].charProfile[character].bPeak2FCLocked;
    case kGAMEEVENT_POINTS_PEAK3: // freestyle challenge, peak 3
        return cBELibrary::profileLib[p].charProfile[character].bPeak3FCLocked;
    default:
        return false;
    }
}
#endif

INCLUDE_ASM("be/beintplayer", setEventLocked__21cBENewPlayerInterfacei13eBECharacters12eBEGameEventb);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setEventLocked(int rider, eBECharacters character, eBEGameEvent gameEvent, bool locked)
{
    int profile = cBELibrary::getProfileIndex(rider);
    switch (gameEvent) {
    case kGAMEEVENT_TIME_PEAK1: // time challenge, peak 1
        cBELibrary::profileLib[profile].charProfile[character].bPeak1TCLocked = locked;
        break;
    case kGAMEEVENT_TIME_PEAK2: // time challenge, peak 2
        cBELibrary::profileLib[profile].charProfile[character].bPeak2TCLocked = locked;
        break;
    case kGAMEEVENT_TIME_PEAK3: // time challenge, peak 3
        cBELibrary::profileLib[profile].charProfile[character].bPeak3TCLocked = locked;
        break;
    case kGAMEEVENT_POINTS_PEAK1: // freestyle challenge, peak 1
        cBELibrary::profileLib[profile].charProfile[character].bPeak1FCLocked = locked;
        break;
    case kGAMEEVENT_POINTS_PEAK2: // freestyle challenge, peak 2
        cBELibrary::profileLib[profile].charProfile[character].bPeak2FCLocked = locked;
        break;
    case kGAMEEVENT_POINTS_PEAK3: // freestyle challenge, peak 3
        cBELibrary::profileLib[profile].charProfile[character].bPeak3FCLocked = locked;
        break;
    default:
        break;
    }
}
#endif

INCLUDE_ASM("be/beintplayer", getLastHub__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
// The hub the rider's character was last at, from their profile.
eBELocationID cBENewPlayerInterface::getLastHub(int iRider) const
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int player = getPlayerID(iRider);
    return cBELibrary::profileLib[profile].charProfile[tempPlayers[player].cCharacterID].locLastHub;
}
#endif

INCLUDE_ASM("be/beintplayer", setLastHub__21cBENewPlayerInterfacei13eBELocationID);
#ifdef SKIP_ASM
// Remembers the hub the rider's character was last at, in their profile.
void cBENewPlayerInterface::setLastHub(int iRider, eBELocationID locHub)
{
    int profile = cBELibrary::getProfileIndex(iRider);
    int player = getPlayerID(iRider);
    cBELibrary::profileLib[profile].charProfile[tempPlayers[player].cCharacterID].locLastHub = locHub;
}
#endif

INCLUDE_ASM("be/beintplayer", getHumanRider__21cBENewPlayerInterfaceb);
#ifdef SKIP_ASM
// The first human-controlled rider, or the second one when second is set; -1 if there isn't one.
int cBENewPlayerInterface::getHumanRider(bool bSecond)
{
    int iCnt = 0;
    for (int rider = 0; rider < 6; rider++)
    {
        if (tempPlayers[getPlayerID(rider)].iControllerID >= 0)
        {
            if (!bSecond || iCnt == 1)
            {
                return rider;
            }
            iCnt++;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/beintplayer", setUserName__21cBENewPlayerInterfaceiPCc);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setUserName(int rider, const char* name)
{
    strncpy(tempPlayers[getPlayerID(rider)].strUserName, name, 12);
}
#endif

INCLUDE_ASM("be/beintplayer", getUserName__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
// The rider's name: in a network game the first two riders use the names from the network settings (swapped
// for the host and the guest). An empty name gets the language's default.
const char* cBENewPlayerInterface::getUserName(int rider)
{
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    if (network->getIsNetworkGame() && rider < 2) {
        if (network->getIsHost()) {
            return rider == 0 ? cBENetworkInterface::networkOpt.Unknown488 : cBENetworkInterface::networkOpt.Unknown498;
        }
        return rider == 0 ? cBENetworkInterface::networkOpt.Unknown498 : cBENetworkInterface::networkOpt.Unknown488;
    }
    if (tempPlayers[getPlayerID(rider)].strUserName[0] == 0) {
        cBE::getBE()->getInterface(kInt_Option);
        switch (static_cast<int>(cBEOptionInterface::mOption.iLanguage)) {
        case 0:
            sprintf(tempPlayers[getPlayerID(rider)].strUserName, "PLAYER %d", rider + 1);
            break;
        case 1:
            sprintf(tempPlayers[getPlayerID(rider)].strUserName, "JOUEUR %d", rider + 1);
            break;
        case 2:
            sprintf(tempPlayers[getPlayerID(rider)].strUserName, "SPIELER %d", rider + 1);
            break;
        case 3:
            sprintf(tempPlayers[getPlayerID(rider)].strUserName, "JUGADOR %d", rider + 1);
            break;
        }
    }
    return tempPlayers[getPlayerID(rider)].strUserName;
}
#endif

INCLUDE_ASM("be/beintplayer", setPlayerName__21cBENewPlayerInterfaceiPCc);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setPlayerName(int iPlayer, const char* var)
{
    strncpy(tempPlayers[iPlayer].strUserName, var, 12);
}
#endif

INCLUDE_ASM("be/beintplayer", getPlayerName__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
// The player's name; an empty one is replaced with the localised default ("Player N").
const char* cBENewPlayerInterface::getPlayerName(int iPlayer) const
{
    char* name = tempPlayers[iPlayer].strUserName;
    if (strlen(name) == 0)
    {
        unsigned short text[104];
        sprintf(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMPlayerName")), iPlayer + 1);
        strcpy(name, text);
    }
    return name;
}
#endif

INCLUDE_ASM("be/beintplayer", setRiderCtrlID__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setRiderCtrlID(int iRider, int var)
{
    int player = getPlayerID(iRider);
    tempPlayers[player].iControllerID = var;
    if (var >= 0)
    {
        tempPlayers[player].iHumanID = player;
        tempPlayers[player].iIsMissionMan = false;
    }
}
#endif

INCLUDE_ASM("be/beintplayer", getRiderCtrlID__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getRiderCtrlID(int iRider) const
{
    int iPlayer = getPlayerID(iRider);
    return tempPlayers[iPlayer].iControllerID;
}
#endif

INCLUDE_ASM("be/beintplayer", setPlayerCtrlID__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setPlayerCtrlID(int iPlayer, int var)
{
    tempPlayers[iPlayer].iControllerID = var;
    if (var >= 0)
    {
        tempPlayers[iPlayer].iHumanID = iPlayer;
        tempPlayers[iPlayer].iIsMissionMan = false;
    }
}
#endif

INCLUDE_ASM("be/beintplayer", getPlayerCtrlID__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getPlayerCtrlID(int iPlayer) const
{
    return tempPlayers[iPlayer].iControllerID;
}
#endif

INCLUDE_ASM("be/beintplayer", setRiderCharID__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setRiderCharID(int iRider, int var)
{
    int iPlayer = getPlayerID(iRider);
    if (tempPlayers[iPlayer].iIsMissionMan == 1)
    {
        tempPlayers[iPlayer].cCharacterID = tempPlayers[0].cCharacterID;
    }
    else
    {
        tempPlayers[iPlayer].cCharacterID = var;
    }
}
#endif

INCLUDE_ASM("be/beintplayer", getRiderCharID__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getRiderCharID(int iRider) const
{
    int iPlayer = getPlayerID(iRider);
    return tempPlayers[iPlayer].cCharacterID;
}
#endif

INCLUDE_ASM("be/beintplayer", setRiderCheatCharID__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setRiderCheatCharID(int iRider, int var)
{
    tempPlayers[getPlayerID(iRider)].cCheatCharacterID = var;
}
#endif

INCLUDE_ASM("be/beintplayer", getRiderCheatCharID__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getRiderCheatCharID(int iRider) const
{
    int iPlayer = getPlayerID(iRider);
    return tempPlayers[iPlayer].cCheatCharacterID;
}
#endif

INCLUDE_ASM("be/beintplayer", setPlayerCharID__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
// A mission man always uses the first player's character.
void cBENewPlayerInterface::setPlayerCharID(int iPlayer, int var)
{
    if (tempPlayers[iPlayer].iIsMissionMan == 1)
    {
        tempPlayers[iPlayer].cCharacterID = tempPlayers[0].cCharacterID;
    }
    else
    {
        tempPlayers[iPlayer].cCharacterID = var;
    }
}
#endif

INCLUDE_ASM("be/beintplayer", getPlayerCharID__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getPlayerCharID(int iPlayer) const
{
    return tempPlayers[iPlayer].cCharacterID;
}
#endif

INCLUDE_ASM("be/beintplayer", setPlayerCheatCharID__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setPlayerCheatCharID(int player, int charID)
{
    tempPlayers[player].cCheatCharacterID = charID;
}
#endif

INCLUDE_ASM("be/beintplayer", getPlayerCheatCharID__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getPlayerCheatCharID(int iPlayer) const
{
    return tempPlayers[iPlayer].cCheatCharacterID;
}
#endif

INCLUDE_ASM("be/beintplayer", getUseDualShock__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getUseDualShock(int rider)
{
    int player = getPlayerID(rider);
    return tempPlayers[player].iUseDualShock;
}
#endif

INCLUDE_ASM("be/beintplayer", setUseDualShock__21cBENewPlayerInterfaceib);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setUseDualShock(int rider, bool value)
{
    tempPlayers[getPlayerID(rider)].iUseDualShock = value;
}
#endif

INCLUDE_ASM("be/beintplayer", getHelpDone__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getHelpDone(int rider)
{
    int player = getPlayerID(rider);
    return tempPlayers[player].iIsHelpDone;
}
#endif

INCLUDE_ASM("be/beintplayer", setHelpDone__21cBENewPlayerInterfaceib);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setHelpDone(int rider, bool value)
{
    tempPlayers[getPlayerID(rider)].iIsHelpDone = value;
}
#endif

INCLUDE_ASM("be/beintplayer", getControllerMapping__C21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getControllerMapping(int iRider) const
{
    return tempPlayers[getPlayerID(iRider)].cControlMap;
}
#endif

INCLUDE_ASM("be/beintplayer", setControllerMapping__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setControllerMapping(int iRider, int map)
{
    tempPlayers[getPlayerID(iRider)].cControlMap = map;
}
#endif

INCLUDE_ASM("be/beintplayer", getCamera__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getCamera(int rider)
{
    return tempPlayers[getPlayerID(rider)].iCamera;
}
#endif

INCLUDE_ASM("be/beintplayer", setCamera__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setCamera(int rider, int value)
{
    tempPlayers[getPlayerID(rider)].iCamera = value;
}
#endif

INCLUDE_ASM("be/beintplayer", func_00147718__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::func_00147718(int rider)
{
    return tempPlayers[getPlayerID(rider)].Unknown18;
}
#endif

INCLUDE_ASM("be/beintplayer", func_00147758__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
void cBENewPlayerInterface::func_00147758(int rider, int value)
{
    tempPlayers[getPlayerID(rider)].Unknown18 = value;
}
#endif

INCLUDE_ASM("be/beintplayer", getPlayerID__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
// Maps a rider to the player playing it.
int cBENewPlayerInterface::getPlayerID(int rider)
{
    return cBELibrary::raceDB.playerID[rider];
}
#endif

INCLUDE_ASM("be/beintplayer", getRiderHumanIndex__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getRiderHumanIndex(int player)
{
    if (tempPlayers[player].iControllerID == -1) {
        return -1;
    }
    return tempPlayers[player].iHumanID;
}
#endif

INCLUDE_ASM("be/beintplayer", isMissionMan__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
bool cBENewPlayerInterface::isMissionMan(int rider)
{
    return tempPlayers[getPlayerID(rider)].iIsMissionMan;
}
#endif

INCLUDE_ASM("be/beintplayer", setToMissionMan__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
// The mission character takes player 0's character.
void cBENewPlayerInterface::setToMissionMan(int rider)
{
    tempPlayers[getPlayerID(rider)].cCharacterID = tempPlayers[0].cCharacterID;
    tempPlayers[getPlayerID(rider)].iIsMissionMan = true;
}
#endif

INCLUDE_ASM("be/beintplayer", resetFromMissionMan__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
// Turns a mission rider back into a normal player.
void cBENewPlayerInterface::resetFromMissionMan(int iRider)
{
    tempPlayers[getPlayerID(iRider)].cCharacterID = 0;
    tempPlayers[getPlayerID(iRider)].iIsMissionMan = 0;
}
#endif

INCLUDE_ASM("be/beintplayer", getMessages__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
tMessageList* cBENewPlayerInterface::getMessages(int rider)
{
    return &cBELibrary::profileLib[cBELibrary::getProfileIndex(rider)].charProfile[tempPlayers[getPlayerID(rider)].cCharacterID].Messages;
}
#endif

INCLUDE_ASM("be/beintplayer", getFlag__21cBENewPlayerInterfaceii);
#ifdef SKIP_ASM
bool cBENewPlayerInterface::getFlag(int rider, int flag)
{
    int profile = cBELibrary::getProfileIndex(rider);
    return cBELibrary::profileLib[profile].charProfile[tempPlayers[getPlayerID(rider)].cCharacterID].getFlag(flag);
}
#endif

INCLUDE_ASM("be/beintplayer", setFlag__21cBENewPlayerInterfaceiib);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setFlag(int rider, int flag, bool value)
{
    int profile = cBELibrary::getProfileIndex(rider);
    cBELibrary::profileLib[profile].charProfile[tempPlayers[getPlayerID(rider)].cCharacterID].setFlag(flag, value);
}
#endif

INCLUDE_ASM("be/beintplayer", getNumRaceMedalsOnPeak__C21cBENewPlayerInterfacei9eBEPeakID);
#ifdef SKIP_ASM
unsigned int cBENewPlayerInterface::getNumRaceMedalsOnPeak(int rider, eBEPeakID peak) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    return (cBELibrary::profileLib[profile].charProfile + tempPlayers[getPlayerID(rider)].cCharacterID)
        ->mPeakMainEventMedals[peak].uiNumRaceMedals;
}
#endif

INCLUDE_ASM("be/beintplayer", getNumFreestyleMedalsOnPeak__C21cBENewPlayerInterfacei9eBEPeakID);
#ifdef SKIP_ASM
unsigned int cBENewPlayerInterface::getNumFreestyleMedalsOnPeak(int rider, eBEPeakID peak) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    return (cBELibrary::profileLib[profile].charProfile + tempPlayers[getPlayerID(rider)].cCharacterID)
        ->mPeakMainEventMedals[peak].uiNumFreeStyleMedals;
}
#endif

INCLUDE_ASM("be/beintplayer", setDifficultyLevel__21cBENewPlayerInterfaceib);
#ifdef SKIP_ASM
void cBENewPlayerInterface::setDifficultyLevel(int level, bool race)
{
    int character = cBELibrary::getCharacterID(0);
    if (race) {
        cBELibrary::profileLib[0].charProfile[character].RaceDifficulty = level;
        cBELibrary::profileLib[0].charProfile[character].RaceDifference = 0;
    } else {
        cBELibrary::profileLib[0].charProfile[character].FreestyleDifficulty = level;
        cBELibrary::profileLib[0].charProfile[character].FreestyleDifference = 0;
    }
}
#endif

INCLUDE_ASM("be/beintplayer", getDifficultyLevel__C21cBENewPlayerInterfaceb);
#ifdef SKIP_ASM
int cBENewPlayerInterface::getDifficultyLevel(bool race) const
{
    int character = cBELibrary::getCharacterID(0);
    if (race)
        return cBELibrary::profileLib[0].charProfile[character].RaceDifficulty;
    return cBELibrary::profileLib[0].charProfile[character].FreestyleDifficulty;
}
#endif

INCLUDE_ASM("be/beintplayer", raiseDifficulty__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
// Counts the difference up; at 2 the difficulty goes up a level (at most 2) and the count restarts.
void cBENewPlayerInterface::raiseDifficulty(int race)
{
    int profile = 0;
    int character = cBELibrary::getCharacterID(0);
    short difficulty;
    short difference;
    if (race) {
        difficulty = cBELibrary::profileLib[profile].charProfile[character].RaceDifficulty;
        difference = cBELibrary::profileLib[profile].charProfile[character].RaceDifference;
    } else {
        difficulty = cBELibrary::profileLib[profile].charProfile[character].FreestyleDifficulty;
        difference = cBELibrary::profileLib[profile].charProfile[character].FreestyleDifference;
    }
    difference++;
    if (difference > 1) {
        if (difficulty < 2) {
            difficulty++;
        }
        difference = 0;
    }
    if (race) {
        cBELibrary::profileLib[profile].charProfile[character].RaceDifficulty = difficulty;
        cBELibrary::profileLib[profile].charProfile[character].RaceDifference = difference;
    } else {
        cBELibrary::profileLib[profile].charProfile[character].FreestyleDifficulty = difficulty;
        cBELibrary::profileLib[profile].charProfile[character].FreestyleDifference = difference;
    }
}
#endif

INCLUDE_ASM("be/beintplayer", lowerDifficulty__21cBENewPlayerInterfacei);
#ifdef SKIP_ASM
// Counts the difference down; below -1 the difficulty goes down a level (at least 0) and the count restarts.
void cBENewPlayerInterface::lowerDifficulty(int race)
{
    int profile = 0;
    int character = cBELibrary::getCharacterID(0);
    short difficulty;
    short difference;
    if (race) {
        difficulty = cBELibrary::profileLib[profile].charProfile[character].RaceDifficulty;
        difference = cBELibrary::profileLib[profile].charProfile[character].RaceDifference;
    } else {
        difficulty = cBELibrary::profileLib[profile].charProfile[character].FreestyleDifficulty;
        difference = cBELibrary::profileLib[profile].charProfile[character].FreestyleDifference;
    }
    difference--;
    if (difference < -1) {
        if (difficulty != 0) {
            difficulty--;
        }
        difference = 0;
    }
    if (race) {
        cBELibrary::profileLib[profile].charProfile[character].RaceDifficulty = difficulty;
        cBELibrary::profileLib[profile].charProfile[character].RaceDifference = difference;
    } else {
        cBELibrary::profileLib[profile].charProfile[character].FreestyleDifficulty = difficulty;
        cBELibrary::profileLib[profile].charProfile[character].FreestyleDifference = difference;
    }
}
#endif

INCLUDE_ASM("be/beintplayer", getFirstPlayerDifficulty__Fii);
#ifdef SKIP_ASM
// The difficulty level of the first player: the freestyle one for 0 and the race one otherwise (unnamed).
short getFirstPlayerDifficulty(int unused, int mode)
{
    int character = cBELibrary::getCharacterID(0);
    if (mode) {
        return cBELibrary::profileLib[0].charProfile[character].RaceDifference;
    }
    return cBELibrary::profileLib[0].charProfile[character].FreestyleDifference;
}
#endif

INCLUDE_RODATA("be/beintplayer", D_0045A228);

INCLUDE_RODATA("be/beintplayer", D_0045A238);

INCLUDE_RODATA("be/beintplayer", D_0045A248);

INCLUDE_RODATA("be/beintplayer", D_0045A258);

INCLUDE_RODATA("be/beintplayer", D_0045A268);

INCLUDE_RODATA("be/beintplayer", D_0045A280);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cBENewPlayerInterface* cBENewPlayerInterface::instance = 0;
#endif
