#include "common.h"
#include "realmem.h"
#include <string.h>
#include <stdio.h>
#include "filesys.h"
#include "shape.h"
#include "bx/memman.h"
#include "fe/debugfe.h"
#include "main/ssxapp.h"
#include "main/loadscreens.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "render/depthfog.h"
#include "argb.h"
#include "eamath.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "bx/bigfile.h"
#include "bx/bxstring.h"
#include "network/commsystem.h"
#include "online/lobbyman.h"
#include "thread.h"
#include "synctask.h"
#include "be/beintnetwork.h"
#include "network/gamecomm.h"
#include "online/voipman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

// "data/worlds/" (retail rodata, shared with other functions here).
extern const char D_0045CE20[];
// ".big", in retail small data (shared, so not a literal here).
extern const char D_004A1298[];
// "mc0:", in retail small data.
extern const char D_004A12B0[];

INCLUDE_ASM("fe/debugfe", testWCBAMStartLocation__13cTrackFileMan13eBELocationID);
#ifdef SKIP_ASM
bool cTrackFileMan::testWCBAMStartLocation(eBELocationID location)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (newRace->getLocationType(location) == kLOCATIONTYPE_HUB) {
        return true;
    }
    if (location == kLOCATION_ABC1 || location == kLOCATION_DBC2 || location == kLOCATION_EBC3) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/debugfe", getNextWCBAMStartLocation__13cTrackFileMani);
#ifdef SKIP_ASM
// The next location (wrapping) that can start a world circuit or big mountain run, or -1.
int cTrackFileMan::getNextWCBAMStartLocation(int location)
{
    if (NumWCBAMStartLocations == 0) {
        return -1;
    }
    location = (location + 1) % NumLocations;
    while (!LocationInfo[location].bIsWCBAMStart) {
        location = (location + 1) % NumLocations;
    }
    return location;
}
#endif

INCLUDE_ASM("fe/debugfe", getPrevWCBAMStartLocation__13cTrackFileMani);
#ifdef SKIP_ASM
// The previous location (wrapping) that can start a world circuit or big mountain run, or -1.
int cTrackFileMan::getPrevWCBAMStartLocation(int location)
{
    if (NumWCBAMStartLocations == 0) {
        return -1;
    }
    location = (location + NumLocations - 1) % NumLocations;
    while (!LocationInfo[location].bIsWCBAMStart) {
        location = (location + NumLocations - 1) % NumLocations;
    }
    return location;
}
#endif

INCLUDE_ASM("fe/debugfe", legalTrackMode__13cTrackFileMani11eBEGameMode);
#ifdef SKIP_ASM
// Whether the location's track can be played in the game mode. Mode 3 takes the halfpipes and mode 4 any
// course, so they are written as raw values (the header's TIMETRIAL = 3 and HALFPIPE = 4 are the PSP values).
bool cTrackFileMan::legalTrackMode(int location, eBEGameMode mode)
{
    if (location >= 0 && location < NumLocations) {
        eBELocationID id = LocationInfo[location].locationID;
        switch (mode) {
        case kGAMEMODE_RACE:
            if (id >= kLOCATION_ARA1 && id <= kLOCATION_ERA5) {
                return true;
            }
            break;
        case kGAMEMODE_SLOPESTYLE:
            if (id >= kLOCATION_ASS1 && id <= kLOCATION_ESS3) {
                return true;
            }
            break;
        case kGAMEMODE_BIGAIR:
            if (id >= kLOCATION_ABA1 && id <= kLOCATION_EBA3) {
                return true;
            }
            break;
        case static_cast<eBEGameMode>(3):
            if (id >= kLOCATION_BHP1 && id <= kLOCATION_EHP3) {
                return true;
            }
            break;
        case kGAMEMODE_FREERIDE:
        case kGAMEMODE_TIMECHALLENGE:
            if (id >= kLOCATION_ABC1 && id <= kLOCATION_EBC3) {
                return true;
            }
            break;
        case static_cast<eBEGameMode>(4): {
            cBENewRaceInterface* newRace =
                static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            if (newRace->getLocationType(id) == kLOCATIONTYPE_COURSE) {
                return true;
            }
            break;
        }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/debugfe", getNextLocation__13cTrackFileMani11eBEGameMode);
#ifdef SKIP_ASM
// The next location (wrapping around) that's legal for the game mode, or -1.
int cTrackFileMan::getNextLocation(int location, eBEGameMode mode)
{
    int next = (location + 1) % NumLocations;
    for (int i = 0; i < NumLocations; i++) {
        if (legalTrackMode(next, mode)) {
            return next;
        }
        next = (next + 1) % NumLocations;
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/debugfe", getPrevLocation__13cTrackFileMani11eBEGameMode);
#ifdef SKIP_ASM
// The previous location (wrapping around) legal for the game mode, or -1.
int cTrackFileMan::getPrevLocation(int location, eBEGameMode mode)
{
    int prev = (location + NumLocations - 1) % NumLocations;
    for (int i = 0; i < NumLocations; i++) {
        if (legalTrackMode(prev, mode)) {
            return prev;
        }
        prev = (prev + NumLocations - 1) % NumLocations;
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/debugfe", scanTrackIndex__13cTrackFileManPCc);

INCLUDE_ASM("fe/debugfe", scanLocations__13cTrackFileMan);
#ifdef SKIP_ASM
// Lists every location found in the big mountain file.
void cTrackFileMan::scanLocations()
{
    NumLocations = 0;
    NumBAMLocations = 0;
    NumWCBAMStartLocations = 0;
    MEM_fill(LocationInfo, 0, sizeof(LocationInfo));
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cWorld::tWorldSectionScan sections[23];
    for (int i = 0; i < 22; i++) {
        sections[i].sectionName = newRace->getLocationFile(i);
    }
    if (checkLocation(22, sections, "BAM")) {
        for (int i = 0; i < 22 && NumLocations < 256; i++) {
            if (sections[i].bFound) {
                strcpy(LocationInfo[NumLocations].File, newRace->getLocationFile(i));
                strcpy(LocationInfo[NumLocations].BigFile, "BAM");
                LocationInfo[NumLocations].locationID = static_cast<eBELocationID>(i);
                LocationInfo[NumLocations].bIsBAM = true;
                NumBAMLocations++;
                if (testWCBAMStartLocation(LocationInfo[NumLocations].locationID)) {
                    LocationInfo[NumLocations].bIsWCBAMStart = true;
                    NumWCBAMStartLocations++;
                }
                NumLocations++;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/debugfe", checkLocation__13cTrackFileManPCcT1);
#ifdef SKIP_ASM
// Whether the big file has this section and the list doesn't have it yet.
bool cTrackFileMan::checkLocation(const char* file, const char* bigFile)
{
    for (int i = 0; i < NumLocations; i++) {
        if (strcasecmp(file, LocationInfo[i].File) == 0 && strcasecmp(bigFile, LocationInfo[i].BigFile) == 0) {
            return false;
        }
    }
    cBXString path = D_0045CE20 + cBXString(bigFile);
    cBigFile big(path + D_004A1298, 0x100);
    cWorld::tWorldSectionScan scan;
    scan.sectionName = file;
    bool found = false;
    if (cWorld::isValidMap(path, 1, &scan)) {
        found = scan.bFound;
    }
    return found;
}
#endif

INCLUDE_ASM("fe/debugfe", checkLocation__13cTrackFileManiPQ26cWorld17tWorldSectionScanPCc);
#ifdef SKIP_ASM
bool cTrackFileMan::checkLocation(int count, cWorld::tWorldSectionScan* sections, const char* bigFile)
{
    bool unlisted = false;
    int i = 0;
    for (; i < count; i++) {
        bool found = false;
        for (int j = 0; j < NumLocations; j++) {
            if (strcasecmp(sections[i].sectionName, LocationInfo[j].File) == 0 &&
                strcasecmp(bigFile, LocationInfo[j].BigFile) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            unlisted = true;
            break;
        }
    }
    if (!unlisted) {
        return false;
    }

    cBXString path = D_0045CE20 + cBXString(bigFile);
    cBigFile big(path + D_004A1298, 0x100);
    bool valid = cWorld::isValidMap(path, count, sections);
    if (!valid) {
        return false;
    }
    // Clear the sections the list already has.
    for (int k = 0; k < count; k++) {
        if (sections[k].bFound) {
            for (int j = 0; j < NumLocations; j++) {
                if (strcasecmp(sections[k].sectionName, LocationInfo[j].File) == 0 &&
                    strcasecmp(bigFile, LocationInfo[j].BigFile) == 0) {
                    sections[k].bFound = false;
                    break;
                }
            }
        }
    }
    return valid;
}
#endif

INCLUDE_ASM("fe/debugfe", __14cBackgroundMan);
#ifdef SKIP_ASM
cBackgroundMan::cBackgroundMan()
{
    miNumImage = 0;
    miActiveImage = -1;
    mpiImageTID = 0;
}
#endif

INCLUDE_ASM("fe/debugfe", _$_14cBackgroundMan);
#ifdef SKIP_ASM
cBackgroundMan::~cBackgroundMan()
{
    if (mpiImageTID) {
        for (int i = 0; i < miNumImage; i++) {
            if (mpiImageTID[i] >= 0) {
                cGraphicsMan::TheGraphicsMan->RemoveTexture(mpiImageTID[i]);
            }
        }
        delete[] mpiImageTID;
    }
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017AC98__14cBackgroundMani);
#ifdef SKIP_ASM
bool cBackgroundMan::func_0017AC98(int image)
{
    if (image >= 0 && image < miNumImage) {
        miActiveImage = image;
    } else {
        miActiveImage = -1;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/debugfe", loadImages__14cBackgroundMan);
#ifdef SKIP_ASM
// Adds every shape of the backgrounds file to the graphics manager.
bool cBackgroundMan::loadImages()
{
    void* file = FILE_loadz("data/textures/backs.ssh", 0x100);
    if (file == 0) {
        return false;
    }
    miNumImage = INLINESHAPE_count(file);
    mpiImageTID = new ("BackTID", 0, 0) int[miNumImage];
    for (int i = 0; i < miNumImage; i++) {
        void* shape = INLINESHAPE_pointer(file, i);
        void* image = SHAPE_unpack(shape);
        mpiImageTID[i] = cGraphicsMan::TheGraphicsMan->AddTexture(reinterpret_cast<const SHAPE*>(image), "back",
                                                                  GM_TEXTYPE_DYNAMIC, true, -1);
        if (image != shape) {
            delete[] static_cast<char*>(image);
        }
    }
    delete[] static_cast<char*>(file);
    return true;
}
#endif

INCLUDE_ASM("fe/debugfe", renderImage__14cBackgroundMan);

INCLUDE_ASM("fe/debugfe", __16cDebugMenuScreen);
#ifdef SKIP_ASM
// Sets up a default one-player race for the debug menu, and restarts the online managers when online is on.
cDebugMenuScreen::cDebugMenuScreen()
{
    TrackFileMan.scanLocations();
    BackgroundMan.loadImages();
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    CurrentHomo = 0;
    cBE::getBE()->setHomoType(CurrentHomo);
    CurrentHomo = 0;
    newRace->setNumberHumans(1);
    for (int i = 0; i < 3; i++) {
        LastGamePathGameMode[i] = kGAMEMODE_HALFPIPE;
    }
    newRace->setGamePath(kGAMEPATH_WORLDCIRCUIT);
    newRace->setGameMode(kGAMEMODE_HALFPIPE);
    newRace->setGameEvent(kGAMEEVENT_POINTS_PEAK3);
    currentLocation = 0;
    cBENetworkInterface::networkOpt.bIsNetworkGame = false;
    if (EnableOnline) {
        func_00266CD8();
        BuddyMan::func_00261008();
        LobbyMan::func_0025B688();
        cCommSystem::destroy();
        cCommSystem::construct();
        cCommSystem::mCommSystem->func_00255F20(D_004A12B0);
        LobbyMan::func_0025B650();
        BuddyMan::func_00260F80();
        func_00266CA0();
    }
    if (TrackFileMan.getNumWCBAMStartLocation()) {
        if (!TrackFileMan.isWCBAMStartLocation(currentLocation)) {
            currentLocation = TrackFileMan.getNextWCBAMStartLocation(currentLocation);
        }
    } else {
        setGamePath(kGAMEPATH_SINGLEEVENT);
    }
    eBELocationID location = TrackFileMan.getLocationID(currentLocation);
    newRace->setLocationID(location);
    if (!TrackFileMan.isBAMLocation(currentLocation)) {
        cBENewRaceInterface::bIsBamLocation = false; // the PSP setDebugNonBAMLocation, inline here
    }
    if (location == kLOCATION_DEBUG) {
        newRace->setDebugLocationFile(TrackFileMan.getLocationFile(currentLocation));
    }
    SelectedItem = 4;
    cBENetworkInterface::networkOpt.fLatency = 1.0f / 60.0f;
    cBENetworkInterface::networkOpt.iPort = 3658;
    cBENetworkInterface::networkOpt.bIsHost = false;
    network->submit();
    Unknown8C44 = 0;
    Unknown8C34 = 0;
    CurrentBack = -1;
    cBENewPlayerInterface* newPlayer = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    newPlayer->setPlayerCtrlID(0, 0);
    newPlayer->setPlayerCtrlID(1, 1);
    CurrentChar = 2;
    newPlayer->setPlayerCharID(0, CurrentChar);
    CurrentMap = newPlayer->getControllerMapping(0);
    cAudioInterface::bxAudio()->func_00289520(cAudioInterface::bxAudio()->Unknown60A4[Unknown8C34]);
    newPlayer->submit();
    newRace->submit();
}
#endif

INCLUDE_RODATA("fe/debugfe", D_0045CE20);

INCLUDE_RODATA("fe/debugfe", D_0045CE30);

INCLUDE_RODATA("fe/debugfe", D_0045CE48);

INCLUDE_RODATA("fe/debugfe", D_0045CE60);

INCLUDE_ASM("fe/debugfe", update__16cDebugMenuScreen);

INCLUDE_ASM("fe/debugfe", draw__16cDebugMenuScreen);

INCLUDE_ASM("fe/debugfe", setGamePath__16cDebugMenuScreeni);
#ifdef SKIP_ASM
// Switches the new race to a game path, remembering the game mode last used on each path.
void cDebugMenuScreen::setGamePath(int path)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
    LastGamePathGameMode[newRace->getGamePath()] = newRace->getGameMode();
    newRace->setGamePath(static_cast<eBEGamePath>(path));
    newRace->setGameMode(static_cast<eBEGameMode>(LastGamePathGameMode[path]));
    newRace->submit();
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017D0A8__Fv);
#ifdef SKIP_ASM
void func_0017D0A8()
{
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    if (network->getIsNetworkGame()) {
        unsigned int address;
        cCommSystem::mCommSystem->netConnLocalAddr(&address);
        char host[32];
        if (address == 0x0A0A3519) { // 10.10.53.25 connects to .35, any other machine to .25
            strcpy(host, "10.10.53.35");
        } else {
            strcpy(host, "10.10.53.25");
        }
        int channel;
        if (network->getIsHost()) {
            channel = cCommSystem::mCommSystem->openDSockChannel(host, cBENetworkInterface::networkOpt.iPort, true);
        } else {
            channel = cCommSystem::mCommSystem->openDSockChannel(host, cBENetworkInterface::networkOpt.iPort, false);
        }
        while (!cCommSystem::mCommSystem->isChannelConnected(channel)) {
            cCommSystem::mCommSystem->update();
            SYNCTASK_run(0);
            THREAD_yieldticks(1);
        }
        cGameComm::construct(channel, cBENetworkInterface::networkOpt.bIsHost);
        func_00266D58(D_004A33F4, address);
        func_00266E30(D_004A33F4);
    }
}
#endif

INCLUDE_RODATA("fe/debugfe", D_0045CEC0);

INCLUDE_RODATA("fe/debugfe", D_0045CED0);

INCLUDE_RODATA("fe/debugfe", D_0045CEE0);

INCLUDE_RODATA("fe/debugfe", D_0045CEF0);

INCLUDE_RODATA("fe/debugfe", D_0045CF08);

INCLUDE_RODATA("fe/debugfe", D_0045CF18);

INCLUDE_RODATA("fe/debugfe", D_0045CF28);

INCLUDE_RODATA("fe/debugfe", D_0045CF38);

INCLUDE_RODATA("fe/debugfe", D_0045CF50);

INCLUDE_RODATA("fe/debugfe", D_0045CF68);

INCLUDE_RODATA("fe/debugfe", D_0045CF78);

INCLUDE_RODATA("fe/debugfe", D_0045CF88);

INCLUDE_RODATA("fe/debugfe", D_0045CF98);

INCLUDE_RODATA("fe/debugfe", D_0045CFA8);

INCLUDE_RODATA("fe/debugfe", D_0045CFB8);

INCLUDE_RODATA("fe/debugfe", D_0045CFD0);

INCLUDE_RODATA("fe/debugfe", D_0045CFE0);

INCLUDE_RODATA("fe/debugfe", D_0045CFF0);

INCLUDE_RODATA("fe/debugfe", D_0045D008);

INCLUDE_RODATA("fe/debugfe", D_0045D018);

INCLUDE_RODATA("fe/debugfe", D_0045D028);

INCLUDE_ASM("fe/debugfe", getMaxAIRiders__16cDebugMenuScreen11eBEGamePath11eBEGameMode12eBEGameEvent);
#ifdef SKIP_ASM
int cDebugMenuScreen::getMaxAIRiders(eBEGamePath path, eBEGameMode mode, eBEGameEvent event)
{
    int maxRiders = 5;
    if (path == kGAMEPATH_MULTIPLAYER) {
        maxRiders = 4;
    }
    switch (mode) {
    case kGAMEMODE_RACE:
    case kGAMEMODE_HALFPIPE:
    case kGAMEMODE_FREERIDE:
    case kGAMEMODE_TIMECHALLENGE:
        maxRiders = 0;
        break;
    case kGAMEMODE_SLOPESTYLE:
    case kGAMEMODE_BIGAIR:
    case kGAMEMODE_TIMETRIAL:
        maxRiders = 1;
        break;
    }
    return maxRiders;
}
#endif

INCLUDE_ASM("fe/debugfe", __12ContinueMenu);
#ifdef SKIP_ASM
ContinueMenu::ContinueMenu() : ContinueItem("Continue")
{
    addItem(&ContinueItem, -1);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017D260__FP8LobbyManPQ26online5Event);
#ifdef SKIP_ASM
// Unnamed: what LobbyMan runs for each event it queues; the debug lobby page sees it first, if it exists.
void func_0017D260(LobbyMan* lobby, online::Event* event)
{
    if (D_004A4E90) {
        D_004A4E90->func_0017D6F0(event);
    }
    func_00259230(event);
}
#endif

INCLUDE_ASM("fe/debugfe", __17cDebugLobbyScreen);
#ifdef SKIP_ASM
cDebugLobbyScreen::cDebugLobbyScreen()
    : Unknown0004(0),
      mAccountMenu(OnCreate(this), OnLogin(this)),
      mPersonaMenu(OnSelectPersona(this), OnCreatePersona(this), OnDeletePersona(this)),
      mLobbyMenu(OnSelectRoom(this)),
      mRoomMenu(OnSelectUser(this), OnChat(this)),
      mChatMenu(OnMessage(this)),
      mChallengeMenu(OnAcceptChallenge(this), OnDeclineChallenge(this)),
      mAbortMenu(OnAbortChallenge(this))
{
    MenuSys.Font = SSXApp->DebugFE->Font;
    MenuSys.Input = SSXApp->Inputs[0];
    MenuSys.BoxTexture = SSXApp->DebugFE->BoxTID;
    D_004A4E90 = this;
}
#endif

INCLUDE_ASM("fe/debugfe", _$_17cDebugLobbyScreen);
#ifdef SKIP_ASM
cDebugLobbyScreen::~cDebugLobbyScreen() {
    D_004A4E90 = 0;
}
#endif

INCLUDE_ASM("fe/debugfe", update__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::update()
{
    cCommSystem::mCommSystem->update();
    D_004A3028->func_0025AC50();
    cMenu* menu = MenuSys.MenuDepth > 0 ? MenuSys.MenuStack[MenuSys.MenuDepth - 1] : 0;
    if (menu) {
        MenuSys.input();
    }
    func_0017DB18();
}
#endif

INCLUDE_RODATA("fe/debugfe", D_0045D060);

INCLUDE_ASM("fe/debugfe", func_0017D6F0__17cDebugLobbyScreenPQ26online5Event);
#ifdef SKIP_ASM
// Pops every open menu (the lobby handlers inline this before opening the next one).
static inline void closeMenus(cMenuSys* menus)
{
    while (menus->MenuDepth) {
        menus->popMenu();
    }
}

void cDebugLobbyScreen::func_0017D6F0(online::Event* event)
{
    switch (event->Type) {
    case 0x115:
        closeMenus(&MenuSys);
        if (SSXApp->Unknown74) {
            Unknown0004 = 0;
            break;
        }
        Unknown0004 = 0x13;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 0x102:
        func_0017DA30(static_cast<online::ErrorEvent*>(event)->Error);
        break;
    case 0xC9:
        if (SSXApp->Unknown74) {
            D_004A3028->Unknown48 = static_cast<const char*>(SSXApp->UserName);
            D_004A3028->Unknown4C = static_cast<const char*>(SSXApp->Password);
            D_004A3028->func_0025C610();
            Unknown0004 = 5;
        } else {
            Unknown0004 = 3;
            MenuSys.pushMenu(&mAccountMenu);
        }
        break;
    case 0xCB:
        Unknown0004 = 5;
        D_004A3028->Unknown48 = static_cast<const char*>(Unknown1C04);
        D_004A3028->Unknown4C = static_cast<const char*>(Unknown1C08);
        D_004A3028->func_0025C610();
        break;
    case 0xD4:
        if (SSXApp->Unknown74) {
            Unknown0004 = 7;
            D_004A3028->func_0025CD28(0);
        } else {
            mPersonaMenu.func_001DB418(D_004A3028);
            MenuSys.pushMenu(&mPersonaMenu);
            Unknown0004 = 6;
        }
        break;
    case 0xDA:
        if (SSXApp->Unknown74) {
            for (int i = 0; i < D_004A3028->func_0025F120(); i++) {
                if (strcmp(D_004A3028->func_0025F150(reinterpret_cast<const char*>(i)), "A.West") == 0) {
                    D_004A3028->func_0025D800(reinterpret_cast<const char*>(i), 0);
                    Unknown0004 = 0xB;
                }
            }
        } else {
            MenuSys.pushMenu(&mLobbyMenu);
            Unknown0004 = 0xA;
        }
        break;
    case 0xD6:
    case 0xD8:
        mPersonaMenu.func_001DB418(D_004A3028);
        MenuSys.pushMenu(&mPersonaMenu);
        Unknown0004 = 6;
        break;
    case 0xDC:
        if (D_004A3028->func_0025F430()) {
            MenuSys.pushMenu(&mRoomMenu);
            Unknown0004 = 0xC;
        } else {
            MenuSys.pushMenu(&mLobbyMenu);
            Unknown0004 = 0xA;
        }
        break;
    case 0xED:
    case 0xF0:
    case 0xF1:
        Unknown0004 = 0x11;
        closeMenus(&MenuSys);
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 0xEF:
        func_0017DE70();
        Unknown0004 = 0x10;
        break;
    case 0xEC:
        if (Unknown0004 == 0xC) {
            closeMenus(&MenuSys);
            Unknown0004 = 0xF;
            Unknown1C0C = static_cast<tUnknownChallengeEvent*>(event)->Player;
            mChallengeMenu.NameItem.Caption = Unknown1C0C;
            MenuSys.pushMenu(&mChallengeMenu);
        } else {
            D_004A3028->func_0025FC28(static_cast<tUnknownChallengeEvent*>(event)->Player);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017DA30__17cDebugLobbyScreeni);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017DA30(int result)
{
    Unknown1C14 = result;
    switch (Unknown0004) {
    case 2:
        Unknown0004 = 0x12;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 4:
        Unknown0004 = 0x14;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 5:
        if (SSXApp->Unknown74) {
            D_004A3028->Unknown48 = static_cast<const char*>(SSXApp->UserName);
            D_004A3028->Unknown4C = static_cast<const char*>(SSXApp->Password);
            D_004A3028->func_0025C610();
        } else {
            Unknown0004 = 0x15;
            MenuSys.pushMenu(&mContinueMenu);
        }
        break;
    case 7:
        Unknown0004 = 0x16;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 8:
        Unknown0004 = 0x16;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 9:
        Unknown0004 = 0x16;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 11:
        Unknown0004 = 0x17;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 13:
        Unknown0004 = 0x18;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    }
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017DB18__17cDebugLobbyScreen);
#ifdef SKIP_ASM
// True while the network connection is idle (state 1).
static inline bool netConnIdle(cCommSystem* comm)
{
    return comm->mNetConnState == 1;
}

void cDebugLobbyScreen::func_0017DB18()
{
    int page;
    do {
        page = Unknown0004;
        switch (page) {
        case 0:
            if (netConnIdle(cCommSystem::mCommSystem)) {
                cCommSystem::mCommSystem->netConnConnect(0);
            }
            Unknown0004 = 1;
            break;
        case 1:
            if (cCommSystem::mCommSystem->mNetConnState != 3 && cCommSystem::mCommSystem->mNetConnState != 4) {
                D_004A3028->func_0025B6D8(0);
                Unknown0004 = 2;
            }
            break;
        case 13:
            if (!MenuSys.isActive()) {
                MenuSys.pushMenu(&mAbortMenu);
            }
            break;
        case 17:
            if (!MenuSys.isActive()) {
                Unknown0004 = 0xC;
                MenuSys.pushMenu(&mRoomMenu);
            }
            break;
        case 24:
            if (!MenuSys.isActive()) {
                MenuSys.pushMenu(&mRoomMenu);
                Unknown0004 = 0xC;
            }
            break;
        case 21:
            if (!MenuSys.isActive()) {
                Unknown0004 = 3;
                MenuSys.pushMenu(&mAccountMenu);
            }
            break;
        case 20:
            if (!MenuSys.isActive()) {
                Unknown0004 = 3;
                MenuSys.pushMenu(&mAccountMenu);
            }
            break;
        case 18:
        case 19:
            if (!MenuSys.isActive()) {
                Unknown0004 = 0;
            }
            break;
        case 22:
            if (!MenuSys.isActive()) {
                mPersonaMenu.func_001DB418(D_004A3028);
                MenuSys.pushMenu(&mPersonaMenu);
                Unknown0004 = 6;
            }
            break;
        case 23:
            if (!MenuSys.isActive()) {
                MenuSys.pushMenu(&mLobbyMenu);
                Unknown0004 = 0xA;
            }
            break;
        case 15:
            if (!MenuSys.MenuDepth) {
                MenuSys.pushMenu(&mChallengeMenu);
            }
            break;
        case 6:
            if (!MenuSys.MenuDepth) {
                MenuSys.pushMenu(&mPersonaMenu);
            }
            break;
        case 10:
            if (!MenuSys.MenuDepth) {
                MenuSys.pushMenu(&mLobbyMenu);
            }
            mLobbyMenu.updaterooms(D_004A3028);
            break;
        case 12:
            if (!MenuSys.MenuDepth) {
                int room = -1; // the argument is a room index (-1: the default room); see lobbyman.h
                D_004A3028->func_0025D800(reinterpret_cast<const char*>(room), 0);
                Unknown0004 = 0xB;
            } else {
                mRoomMenu.updateusers(D_004A3028);
            }
            break;
        case 3:
            if (!MenuSys.MenuDepth) {
                MenuSys.pushMenu(&mAccountMenu);
            }
            break;
        case 14:
            if (!MenuSys.MenuDepth) {
                Unknown0004 = 0xC;
                MenuSys.pushMenu(&mRoomMenu);
            }
            break;
        case 16:
            if (cCommSystem::mCommSystem->isChannelConnected(Unknown1C10)) {
                cGameComm::construct(Unknown1C10, D_004A3028->UnknownB4);
                SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
                unsigned int address;
                cCommSystem::mCommSystem->netConnLocalAddr(&address);
                func_00266D58(D_004A33F4, address);
                func_00266E30(D_004A33F4);
            }
            break;
        }
    } while (Unknown0004 != page);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017DE70__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017DE70()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    race->setGamePath(static_cast<eBEGamePath>(1));
    race->setGameMode(static_cast<eBEGameMode>(4));
    race->setNumberAI(0);
    race->setLocationID(0);
    race->submit();

    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    for (int i = 2; i < 6; i++) {
        players->setRiderCtrlID(i, -1);
        players->setRiderCharID(i, 0);
    }
    players->setPlayerCtrlID(0, 0);
    players->setPlayerCtrlID(1, -1);
    players->submit();

    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    cBENetworkInterface::networkOpt.bIsNetworkGame = true;
    cBENetworkInterface::networkOpt.bIsHost = D_004A3028->UnknownB4;
    network->submit();

    unsigned int address;
    if (cBENetworkInterface::networkOpt.bIsHost) {
        address = D_004A3028->UnknownAC;
    } else {
        address = D_004A3028->UnknownA8;
    }
    char host[256];
    sprintf(host, "%d.%d.%d.%d", address >> 24, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF);
    Unknown1C10 = cCommSystem::mCommSystem->openDSockChannel(host, cBENetworkInterface::networkOpt.iPort,
                                                              cBENetworkInterface::networkOpt.bIsHost);
    Unknown0004 = 0x10;
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E030__17cDebugLobbyScreenPCcT1);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E030(const char* first, const char* second)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    Unknown1C04 = first;
    Unknown1C08 = second;
    Unknown0004 = 4;
    tUnknownNetAccount* account = &D_004A3028->Unknown260;
    account->Unknown00 = first;
    account->Unknown04 = second;
    account->Unknown08 = second;
    account->Unknown0C = "please@get.lost";
    account->Unknown30 = 1950;
    account->Unknown34 = 1;
    account->Unknown28 = 1;
    account->Unknown3C = 0;
    account->Unknown38 = 0;
    account->Unknown2C = 1;
    D_004A3028->func_0025B9C8(account);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E118__17cDebugLobbyScreenPCcT1);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E118(const char* first, const char* second)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    Unknown1C04 = first;
    Unknown1C08 = second;
    Unknown0004 = 5;
    D_004A3028->Unknown48 = static_cast<const char*>(Unknown1C04);
    D_004A3028->Unknown4C = static_cast<const char*>(Unknown1C08);
    D_004A3028->func_0025C610();
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E1C0__17cDebugLobbyScreenPCc);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E1C0(const char* name)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    Unknown0004 = 8;
    D_004A3028->func_0025D1B8(name);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E228__17cDebugLobbyScreeni);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E228(int id)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    Unknown0004 = 9;
    D_004A3028->func_0025D428(id);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E290__17cDebugLobbyScreeni);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E290(int id)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    Unknown0004 = 7;
    D_004A3028->func_0025CD28(id);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E2F8__17cDebugLobbyScreenPCc);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E2F8(const char* room)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    Unknown0004 = 11;
    D_004A3028->func_0025D800(room, 0);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E368__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E368()
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    Unknown0004 = 13;
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E3B8__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E3B8()
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    Unknown0004 = 14;
    MenuSys.pushMenu(&mChatMenu);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E418__17cDebugLobbyScreenPCc);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E418(const char* message)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    MenuSys.pushMenu(&mRoomMenu);
    Unknown0004 = 12;
    D_004A3028->func_0025AAE0(message);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E490__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E490()
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    Unknown0004 = 13;
    D_004A3028->func_0025FB58(Unknown1C0C, 0);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E4F0__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E4F0()
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    MenuSys.pushMenu(&mRoomMenu);
    Unknown0004 = 12;
    D_004A3028->func_0025FC28(Unknown1C0C);
}
#endif

INCLUDE_ASM("fe/debugfe", func_0017E558__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::func_0017E558()
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    MenuSys.pushMenu(&mRoomMenu);
    Unknown0004 = 12;
    D_004A3028->func_0025F628(1, 0);
}
#endif

INCLUDE_RODATA("fe/debugfe", D_0045D248);

INCLUDE_RODATA("fe/debugfe", D_0045D258);

INCLUDE_RODATA("fe/debugfe", D_0045D270);

INCLUDE_RODATA("fe/debugfe", D_0045D288);

INCLUDE_RODATA("fe/debugfe", D_0045D2A0);

INCLUDE_RODATA("fe/debugfe", D_0045D2B8);

INCLUDE_RODATA("fe/debugfe", D_0045D2D0);

INCLUDE_RODATA("fe/debugfe", D_0045D2E8);

INCLUDE_RODATA("fe/debugfe", D_0045D300);

INCLUDE_RODATA("fe/debugfe", D_0045D310);

INCLUDE_RODATA("fe/debugfe", D_0045D328);

INCLUDE_RODATA("fe/debugfe", D_0045D340);

INCLUDE_RODATA("fe/debugfe", D_0045D358);

INCLUDE_RODATA("fe/debugfe", D_0045D378);

INCLUDE_RODATA("fe/debugfe", D_0045D390);

INCLUDE_RODATA("fe/debugfe", D_0045D3A0);

INCLUDE_RODATA("fe/debugfe", D_0045D3C0);

INCLUDE_RODATA("fe/debugfe", D_0045D3D8);

INCLUDE_RODATA("fe/debugfe", D_0045D3F8);

INCLUDE_RODATA("fe/debugfe", D_0045D408);

INCLUDE_RODATA("fe/debugfe", D_0045D418);

INCLUDE_RODATA("fe/debugfe", D_0045D428);

INCLUDE_RODATA("fe/debugfe", D_0045D438);

INCLUDE_ASM("fe/debugfe", func_0017E5C8);

INCLUDE_ASM("fe/debugfe", update__10cHeartBeat);
#ifdef SKIP_ASM
// Moves the heartbeat point two steps along its sine curves and adds each position to the trail.
void cHeartBeat::update()
{
    for (int i = 0; i < 2; i++) {
        t2Vector step(EA::Math::fSin(Phase.x), EA::Math::fSin(Phase.y));
        step.x += 1.9f;
        step.y += 1.9f;
        step.x *= 0.032f;
        step.y *= 0.032f;
        Phase += t2Vector(0.005f, 0.009f);
        Angle += step;
        Phase.x = minradian(Phase.x);
        Phase.y = minradian(Phase.y);
        Angle.x = minradian(Angle.x);
        Angle.y = minradian(Angle.y);
        HistoryIdx = (HistoryIdx + 1) % 64;
        t2Vector point(EA::Math::fSin(Angle.x) * 20.0f + 550.0f, EA::Math::fSin(Angle.y) * 20.0f + 420.0f);
        History[HistoryIdx] = point;
    }
}
#endif

INCLUDE_ASM("fe/debugfe", draw__10cHeartBeati);

INCLUDE_ASM("fe/debugfe", __8cDebugFE);
#ifdef SKIP_ASM
cDebugFE::cDebugFE()
{
}
#endif

INCLUDE_ASM("fe/debugfe", _$_8cDebugFE);
#ifdef SKIP_ASM
cDebugFE::~cDebugFE()
{
}
#endif

INCLUDE_ASM("fe/debugfe", load__8cDebugFE);
#ifdef SKIP_ASM
void cDebugFE::load()
{
    cGraphicsMan::TheGraphicsMan->InitTextures(0);
    Font = new ("DebugFont", 0, 0) cFont("data/fonts/debugfnt.sfn", 0);
    Font->BaseScale = t2Vector(1.6f, 1.6f);
    Font->Scale = Font->BaseScale;
    ParticleTID = -1;
    void* file = FILE_loadz("data/textures/dot.ssh", 0x100);
    if (file) {
        SHAPE* shape = static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0));
        if (shape) {
            ParticleTID = D_004A5B80->AddTexture(shape, "part", static_cast<eGMTexLockType>(0), true, -1);
        }
        delete[] static_cast<char*>(file);
    }
    char* menuFile = FILE_load("data/fonts/menu.ssh", 0x100);
    BoxTID = cGraphicsMan::TheGraphicsMan->AddTexture(static_cast<SHAPE*>(INLINESHAPE_pointer(menuFile, 0)), "menu",
                                                       static_cast<eGMTexLockType>(0), true, -1);
    if (menuFile) {
        delete[] menuFile;
    }
    for (int i = 0; i < 2; i++) {
        Screens[i] = 0;
    }
    ActiveScreen = Screens[0] = new ("DebugMenu", 0, 0) cDebugMenuScreen;
    Screens[1] = new ("LobbyMenu", 0, 0) cDebugLobbyScreen;
    if (SSXApp->Unknown74) {
        ActiveScreen = Screens[1];
    } else {
        ActiveScreen = Screens[0];
    }
}
#endif

INCLUDE_ASM("fe/debugfe", gainFocus__8cDebugFE);
#ifdef SKIP_ASM
void cDebugFE::gainFocus()
{
    cGraphicsMan::TheGraphicsMan->UploadTextures();
    cDepthFog::Enable() = 0;
    cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(0, 0, 0));
}
#endif

INCLUDE_ASM("fe/debugfe", loseFocus__8cDebugFE);
#ifdef SKIP_ASM
bool cDebugFE::loseFocus()
{
    return cFadeScreen::loseFocus();
}
#endif

INCLUDE_ASM("fe/debugfe", purge__8cDebugFE);
#ifdef SKIP_ASM
void cDebugFE::purge()
{
    for (int i = 0; i < 2; i++) {
        delete Screens[i];
    }
    SSXApp->endFE();
    if (BoxTID >= 0) {
        cGraphicsMan::TheGraphicsMan->RemoveTexture(BoxTID);
    }
    if (ParticleTID >= 0) {
        cGraphicsMan::TheGraphicsMan->RemoveTexture(ParticleTID);
    }
    delete Font;
}
#endif

INCLUDE_ASM("fe/debugfe", update__8cDebugFE);
#ifdef SKIP_ASM
// One frame of the debug front end: the fade, the active screen (unless the app is loading a module) and the
// heartbeat.
void cDebugFE::update()
{
    cFadeScreen::update();
    if (SSXApp->LoadingModule == 0) {
        ActiveScreen->update();
    }
    HeartBeat.update();
}
#endif

INCLUDE_ASM("fe/debugfe", render__8cDebugFE);
#ifdef SKIP_ASM
bool cDebugFE::render()
{
    if (!cGraphicsMan::TheGraphicsMan->IsRenderReady()) {
        return false;
    }
    if (!drawFade()) {
        cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(tARGB(1.0f, 0.0f, 0.0f, 0.0f)));
        cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f, false,
                                                              false);
        cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
        cGraphicsMan::TheGraphicsMan->SetPixelTest(2, 3, 0xD);
        cGraphicsMan::TheGraphicsMan->SetBlendMode(5); // GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA
        cGraphicsMan::TheGraphicsMan->SetDepthMask(1);
        HeartBeat.draw(ParticleTID);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(9);
        ActiveScreen->draw();
    }
    cGraphicsMan::TheGraphicsMan->DrawFrame();
    return true;
}
#endif

INCLUDE_RODATA("fe/debugfe", D_0045D4B8);

INCLUDE_RODATA("fe/debugfe", D_0045D4C8);

INCLUDE_RODATA("fe/debugfe", D_0045D4E0);

INCLUDE_RODATA("fe/debugfe", D_0045D4F8);

INCLUDE_RODATA("fe/debugfe", D_0045D510);

INCLUDE_RODATA("fe/debugfe", D_0045D520);

