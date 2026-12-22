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
#include "input/input.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "render/depthfog.h"
#include "render/2drender.h"
#include "argb.h"
#include "eamath.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/beintcharacter.h"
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

// The board names the debug menu shows (one on the PS2), indexed by CurrentHomo.
extern const char* kDebugMenuItemNames[1];
// Unnamed functions of the comm system (0x256088 is also called by cFEStateNetConfig).
void launchNetGui();
void runDnasAuth();

#ifdef SKIP_ASM
// PSP free functions, inlined on the PS2.
static inline bool isSpace(char p)
{
    return p == ' ' || p == '\t' || p == '\n' || p == '\r';
}

static inline bool isFileChar(char p)
{
    return (p >= 'a' && p <= 'z') || (p >= 'A' && p <= 'Z') || (p >= '0' && p <= '9') || p == '_' || p == '.' ||
           p == '-' || p == '/';
}
#endif

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1290[] = "BAM";
char D_004A1298[] = ".big";
char D_004A12A0[] = "BackTID";
char D_004A12A8[] = "back";
char D_004A12B0[] = "mc0:";
char D_004A12B8[] = "Board";
char D_004A12C0[] = "%d";
char D_004A12C8[] = "%s (%s)";
char D_004A12D0[] = "Track: ";
char D_004A12D8[] = "Board: ";
#endif
#ifdef SKIP_ASM
const char* kDebugMenuItemNames[1] = { "Board" };
#else
// The asm build has "Board" in the guarded block above.
const char* kDebugMenuItemNames[1] = { D_004A12B8 };
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A12E8[] = "HDTV: ";
char D_004A12F0[] = "%s";
char D_004A12F8[] = "Host";
char D_004A1300[] = "Join";
char D_004A1308[] = "NetGui";
char D_004A1310[] = "DNAS";
char D_004A1318[] = "Lobby";
char D_004A1320[] = "A.West";
char D_004A1328[] = "Game:";
char D_004A1330[] = "Client";
char D_004A1338[] = "Seed:";
char D_004A1340[] = "part";
char D_004A1348[] = "menu";
#endif

#ifdef SKIP_ASM
cDebugLobbyScreen* gpDebugLobbyScreen; // the open debug lobby screen, which gets the lobby's events (small data)

// The chat menu's canned messages. Retail has them in .rodata after path/patheditmenu's, next to the debug lobby
// screen's inline copies (inline/debugfe_1DAAC8); the asm build takes them from there.
const char* const kChatMessages[14] = {
    "Don't be so humble - you are not that great.",
    "Assassins!",
    "I've had a wonderful time, but this wasn't it.",
    "We didn't lose the game; we just ran out of time.",
    "A clever man commits no minor blunders.",
    "I have often regretted my speech, never my silence.",
    "I'll sleep when I'm dead.",
    "Wise men make proverbs, but fools repeat them.",
    "It is unbecoming for young men to utter maxims.",
    "A man can't be too careful in the choice of his enemies.",
    "He who hesitates is a damned fool.",
    "I am not young enough to know everything.",
    "No Sane man will dance.",
    "If I were two-faced, would I be wearing this one?",
};
#endif

INCLUDE_ASM("fe/debugfe", testWCBAMStartLocation__13cTrackFileMan13eBELocationID);
#ifdef SKIP_ASM
bool cTrackFileMan::testWCBAMStartLocation(eBELocationID loc)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (newRace->getLocationType(loc) == kLOCATIONTYPE_HUB) {
        return true;
    }
    if (loc == kLOCATION_ABC1 || loc == kLOCATION_DBC2 || loc == kLOCATION_EBC3) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/debugfe", getNextWCBAMStartLocation__13cTrackFileMani);
#ifdef SKIP_ASM
// The next location (wrapping) that can start a world circuit or big mountain run, or -1.
int cTrackFileMan::getNextWCBAMStartLocation(int i)
{
    if (NumWCBAMStartLocations == 0) {
        return -1;
    }
    i = (i + 1) % NumLocations;
    while (!LocationInfo[i].bIsWCBAMStart) {
        i = (i + 1) % NumLocations;
    }
    return i;
}
#endif

INCLUDE_ASM("fe/debugfe", getPrevWCBAMStartLocation__13cTrackFileMani);
#ifdef SKIP_ASM
// The previous location (wrapping) that can start a world circuit or big mountain run, or -1.
int cTrackFileMan::getPrevWCBAMStartLocation(int i)
{
    if (NumWCBAMStartLocations == 0) {
        return -1;
    }
    i = (i + NumLocations - 1) % NumLocations;
    while (!LocationInfo[i].bIsWCBAMStart) {
        i = (i + NumLocations - 1) % NumLocations;
    }
    return i;
}
#endif

INCLUDE_ASM("fe/debugfe", legalTrackMode__13cTrackFileMani11eBEGameMode);
#ifdef SKIP_ASM
// Whether the location's track can be played in the game mode. Mode 3 takes the halfpipes and mode 4 any
// course, so they are written as raw values (the header's TIMETRIAL = 3 and HALFPIPE = 4 are the PSP values).
bool cTrackFileMan::legalTrackMode(int i, eBEGameMode mode)
{
    if (i >= 0 && i < NumLocations) {
        eBELocationID id = LocationInfo[i].locationID;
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
        case kGAMEMODE_HALFPIPE:
            if (id >= kLOCATION_BHP1 && id <= kLOCATION_EHP3) {
                return true;
            }
            break;
        case kGAMEMODE_TIMECHALLENGE:
        case kGAMEMODE_PNTSCHALLENGE:
            if (id >= kLOCATION_ABC1 && id <= kLOCATION_EBC3) {
                return true;
            }
            break;
        case kGAMEMODE_FREERIDE: {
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
    int iCnt = (location + 1) % NumLocations;
    for (int i = 0; i < NumLocations; i++) {
        if (legalTrackMode(iCnt, mode)) {
            return iCnt;
        }
        iCnt = (iCnt + 1) % NumLocations;
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/debugfe", getPrevLocation__13cTrackFileMani11eBEGameMode);
#ifdef SKIP_ASM
// The previous location (wrapping around) legal for the game mode, or -1.
int cTrackFileMan::getPrevLocation(int location, eBEGameMode mode)
{
    int iCnt = (location + NumLocations - 1) % NumLocations;
    for (int i = 0; i < NumLocations; i++) {
        if (legalTrackMode(iCnt, mode)) {
            return iCnt;
        }
        iCnt = (iCnt + NumLocations - 1) % NumLocations;
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/debugfe", scanTrackIndex__13cTrackFileManPCc);
#ifdef SKIP_ASM
// Reads a list of track file names and adds each one the big file has.
void cTrackFileMan::scanTrackIndex(const char* indexname)
{
    int size;
    char* buf = FILE_loadsizez(indexname, &size, 0x100);
    if (buf == 0) {
        return;
    }
    char* p = buf;
    while (true) {
        while (p < buf + size && isSpace(*p)) {
            p++;
        }
        if (p >= buf + size) {
            break;
        }
        if (*p == '"' || *p == '\'') {
            p++;
        }
        if (p >= buf + size) {
            break;
        }
        char* start = p;
        char* ext = 0;
        while (true) {
            while (p < buf + size && isFileChar(*p)) {
                if (ext == 0 && *p == '.') {
                    ext = p;
                }
                p++;
            }
            if ((p < buf + size && *p == '\\') || *p == ':') {
                start = p + 1;
                ext = 0;
                p = start;
            } else {
                break;
            }
        }
        if (ext == 0) {
            ext = p;
        }
        if (p < buf + size && (*p == '"' || *p == '\'')) {
            p++;
        }
        if (ext == start) {
            continue;
        }
        cBXString name(start, ext - start);
        if (checkLocation(name, name)) {
            strcpy(LocationInfo[NumLocations].File, name);
            strcpy(LocationInfo[NumLocations].BigFile, name);
            LocationInfo[NumLocations].locationID = kLOCATION_DEBUG;
            LocationInfo[NumLocations].bIsBAM = false;
            NumLocations++;
        }
    }
    MEM_free(buf);
}
#endif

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
bool cTrackFileMan::checkLocation(const char* sLocationFile, const char* sBigFile)
{
    for (int i = 0; i < NumLocations; i++) {
        if (strcasecmp(sLocationFile, LocationInfo[i].File) == 0 && strcasecmp(sBigFile, LocationInfo[i].BigFile) == 0) {
            return false;
        }
    }
    cBXString path = "data/worlds/" + cBXString(sBigFile);
    cBigFile bigfile(path + ".big", 0x100);
    cWorld::tWorldSectionScan sectionScan;
    sectionScan.sectionName = sLocationFile;
    bool bOK = false;
    if (cWorld::isValidMap(path, 1, &sectionScan)) {
        bOK = sectionScan.bFound;
    }
    return bOK;
}
#endif

INCLUDE_ASM("fe/debugfe", checkLocation__13cTrackFileManiPQ26cWorld17tWorldSectionScanPCc);
#ifdef SKIP_ASM
bool cTrackFileMan::checkLocation(int iNumSectionScan, cWorld::tWorldSectionScan* pSectionScan, const char* sBigFile)
{
    bool unlisted = false;
    int i = 0;
    for (; i < iNumSectionScan; i++) {
        bool found = false;
        for (int j = 0; j < NumLocations; j++) {
            if (strcasecmp(pSectionScan[i].sectionName, LocationInfo[j].File) == 0 &&
                strcasecmp(sBigFile, LocationInfo[j].BigFile) == 0) {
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

    cBXString path = "data/worlds/" + cBXString(sBigFile);
    cBigFile big(path + ".big", 0x100);
    bool valid = cWorld::isValidMap(path, iNumSectionScan, pSectionScan);
    if (!valid) {
        return false;
    }
    // Clear the sections the list already has.
    for (int k = 0; k < iNumSectionScan; k++) {
        if (pSectionScan[k].bFound) {
            for (int j = 0; j < NumLocations; j++) {
                if (strcasecmp(pSectionScan[k].sectionName, LocationInfo[j].File) == 0 &&
                    strcasecmp(sBigFile, LocationInfo[j].BigFile) == 0) {
                    pSectionScan[k].bFound = false;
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

INCLUDE_ASM("fe/debugfe", setActiveImage__14cBackgroundMani);
#ifdef SKIP_ASM
bool cBackgroundMan::setActiveImage(int image)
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
#ifdef SKIP_ASM
// Draws the active background over the whole 640x480 screen.
void cBackgroundMan::renderImage()
{
    if (miActiveImage >= 0 && miActiveImage < miNumImage) {
        cGraphicsMan::TheGraphicsMan->PushViewport();
        cGraphicsMan::TheGraphicsMan->PushView();
        cGraphicsMan::TheGraphicsMan->PushDrawState();
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(9);
        cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_GREATER, 13);
        cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
        cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, false, false);
        cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(9);
        cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_GREATER, 13);
        cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
        // PSP tBxVertex; tBxVertex has its layout.
        tBxVertex verts[4];
        for (int i = 0; i < 4; i++) {
            verts[i].a = 0x80;
            verts[i].r = 0x80;
            verts[i].g = 0x80;
            verts[i].b = 0x80;
            verts[i].one = 1.0f;
        }
        verts[0].p = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        verts[0].u = 0.0f;
        verts[0].v = 0.0f;
        verts[1].p = t4Vector(640.0f, 0.0f, 0.0f, 1.0f);
        verts[1].u = 1.0f;
        verts[1].v = 0.0f;
        verts[2].p = t4Vector(0.0f, 480.0f, 0.0f, 1.0f);
        verts[2].u = 0.0f;
        verts[2].v = 1.0f;
        verts[3].p = t4Vector(640.0f, 480.0f, 0.0f, 1.0f);
        verts[3].u = 1.0f;
        verts[3].v = 1.0f;
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(24);
        cGraphicsMan::TheGraphicsMan->SetTexture(mpiImageTID[miActiveImage], 0);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
        cGraphicsMan::TheGraphicsMan->PopDrawState();
        cGraphicsMan::TheGraphicsMan->PopView();
        cGraphicsMan::TheGraphicsMan->PopViewport();
    }
}
#endif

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
        LastGamePathGameMode[i] = kGAMEMODE_FREERIDE;
    }
    newRace->setGamePath(kGAMEPATH_WORLDCIRCUIT);
    newRace->setGameMode(kGAMEMODE_FREERIDE);
    newRace->setGameEvent(kGAMEEVENT_FREERIDE);
    currentLocation = 0;
    cBENetworkInterface::networkOpt.bIsNetworkGame = false;
    if (EnableOnline) {
        destroyVoipMan();
        BuddyMan::destroy();
        LobbyMan::destroy();
        cCommSystem::destroy();
        cCommSystem::construct();
        cCommSystem::mCommSystem->queryNetConn("mc0:");
        LobbyMan::construct();
        BuddyMan::construct();
        createVoipMan();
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
    SelectedItem = kTrackItem;
    cBENetworkInterface::networkOpt.fLatency = 1.0f / 60.0f;
    cBENetworkInterface::networkOpt.iPort = 3658;
    cBENetworkInterface::networkOpt.bIsHost = false;
    network->submit();
    CurrentNetMode = kNetMode_Disabled;
    CurrentPlayList = 0;
    CurrentBack = -1;
    cBENewPlayerInterface* newPlayer = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    newPlayer->setPlayerCtrlID(0, 0);
    newPlayer->setPlayerCtrlID(1, 1);
    CurrentChar = 2;
    newPlayer->setPlayerCharID(0, CurrentChar);
    CurrentMap = newPlayer->getControllerMapping(0);
    cAudioInterface::bxAudio()->SetActivePlayList(cAudioInterface::bxAudio()->mPlayListNames[CurrentPlayList]);
    newPlayer->submit();
    newRace->submit();
}
#endif

INCLUDE_RODATA("fe/debugfe", D_0045CE20);

INCLUDE_RODATA("fe/debugfe", D_0045CE30);

INCLUDE_RODATA("fe/debugfe", D_0045CE48);

INCLUDE_RODATA("fe/debugfe", D_0045CE60);

INCLUDE_ASM("fe/debugfe", update__16cDebugMenuScreen);
#ifdef SKIP_ASM
// The network mode tests as DevvyDont's //100% body writes them.
static inline bool debugNetOn(int mode)
{
    return mode != cDebugMenuScreen::kNetMode_Disabled && mode < cDebugMenuScreen::kNetMode_NetGui;
}

static inline bool debugCommIdle(cCommSystem* comm)
{
    return comm->mNetConnState == 1;
}

static inline bool debugCommBusy(cCommSystem* comm)
{
    return comm->mNetConnState == 3 || comm->mNetConnState == 4;
}

// Starts the race (or the real front end) on advance, moves the selection up and down (skipping the network lines
// while there is no connection), and changes the selected setting with left and right.
void cDebugMenuScreen::update()
{
    if (SSXApp->getInput(0)->getState(kIS_FEAdvance)) {
        connectNetworkGame();
        if (SelectedItem == kRealFEItem) {
            SSXApp->UseRealFE = true;
            SSXApp->setNextModule(new ("cPreFELoadScreen", 0x100, 0) cPreFELoadScreen);
        } else {
            SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
        }
    }
    int menukey = static_cast<int>(SSXApp->getInput(0)->getValue(kIS_MenuKey));
    if (menukey == kMenuKeyUp && CurrentBack == -1) {
        SelectedItem = (SelectedItem - 1 + kNumItems) % kNumItems;
        if (SelectedItem == kLobbyItem) {
            // Skip the lobby without a connection, and the network line too without the comm system.
            if (!cCommSystem::mCommSystem) {
                SelectedItem = (SelectedItem - 2 + kNumItems) % kNumItems;
            } else if (cCommSystem::mNumNetConn <= 0) {
                SelectedItem = (SelectedItem - 1 + kNumItems) % kNumItems;
            }
        }
        return;
    }
    if (menukey == kMenuKeyDown && CurrentBack == -1) {
        SelectedItem = (SelectedItem + 1) % kNumItems;
        if (SelectedItem == kNetworkItem && !cCommSystem::mCommSystem) {
            SelectedItem = (SelectedItem + 2 + kNumItems) % kNumItems;
        }
        if (SelectedItem == kLobbyItem && (!cCommSystem::mCommSystem || cCommSystem::mNumNetConn <= 0)) {
            SelectedItem = (SelectedItem + 1 + kNumItems) % kNumItems;
        }
        return;
    }
    {
        switch (SelectedItem) {
        case kGamePathItem: {
            cBENewRaceInterface* newRace =
                static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
            int path = newRace->getGamePath();
            if (menukey == kMenuKeyRight) {
                path = (path + 1) % 3;
                if (path == kGAMEPATH_WORLDCIRCUIT) {
                    if (TrackFileMan.getNumWCBAMStartLocation()) {
                        if (!TrackFileMan.isWCBAMStartLocation(currentLocation)) {
                            currentLocation = TrackFileMan.getNextWCBAMStartLocation(currentLocation);
                        }
                        newRace->setLocationID(TrackFileMan.getLocationID(currentLocation));
                    } else {
                        path = (path + 1) % 3;
                    }
                }
                setGamePath(path);
            } else if (menukey == kMenuKeyLeft) {
                path = (path + 2) % 3;
                if (path == kGAMEPATH_WORLDCIRCUIT) {
                    if (TrackFileMan.getNumWCBAMStartLocation()) {
                        if (!TrackFileMan.isWCBAMStartLocation(currentLocation)) {
                            currentLocation = TrackFileMan.getNextWCBAMStartLocation(currentLocation);
                        }
                        newRace->setLocationID(TrackFileMan.getLocationID(currentLocation));
                    } else {
                        path = (path + 2) % 3;
                    }
                }
                setGamePath(path);
            }
            bool moved = false;
            eBEGameMode mode = newRace->getGameMode();
            do {
                while (!newRace->setGameMode(mode)) {
                    mode = static_cast<eBEGameMode>((mode + 1) % 7);
                }
                if (!TrackFileMan.legalTrackMode(currentLocation, mode)) {
                    moved = true;
                    currentLocation = TrackFileMan.getNextLocation(currentLocation, mode);
                }
            } while (currentLocation < 0);
            if (moved) {
                newRace->setLocationID(TrackFileMan.getLocationID(currentLocation));
                if (!TrackFileMan.isBAMLocation(currentLocation)) {
                    cBENewRaceInterface::bIsBamLocation = false;
                }
                if (cBENewRaceInterface::newRace.iLocationIdx == kLOCATION_DEBUG) {
                    newRace->setDebugLocationFile(TrackFileMan.getLocationFile(currentLocation));
                }
            }
            newRace->submit();
            int event = newRace->getGameEvent();
            if (!newRace->setGameEvent(static_cast<eBEGameEvent>(event))) {
                for (event = (event + 1) % kGAMEEVENT_NUM; !newRace->setGameEvent(static_cast<eBEGameEvent>(event));
                     event = (event + 1) % 14) {
                }
                newRace->submit();
            }
            int numAI = newRace->getAIRiders_Num();
            int maxAI = getMaxAIRiders(newRace->getGamePath(), newRace->getGameMode(),
                                       static_cast<eBEGameEvent>(newRace->getGameEvent()));
            if (numAI > maxAI) {
                newRace->setNumberAI(maxAI);
                newRace->submit();
            }
            break;
        }
        case kGameModeItem: {
            cBENewRaceInterface* newRace =
                static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
            if (newRace->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
                newRace->setGameMode(kGAMEMODE_FREERIDE);
                newRace->setNumberAI(0);
                newRace->submit();
            } else {
                eBEGameMode mode = newRace->getGameMode();
                if (menukey == kMenuKeyRight || menukey == kMenuKeyLeft) {
                    bool moved = false;
                    do {
                        do {
                            if (menukey == kMenuKeyRight) {
                                mode = static_cast<eBEGameMode>((mode + 1) % 7);
                            } else if (menukey == kMenuKeyLeft) {
                                mode = static_cast<eBEGameMode>((mode + 6) % 7);
                            }
                        } while (!newRace->setGameMode(mode));
                        if (!TrackFileMan.legalTrackMode(currentLocation, mode)) {
                            moved = true;
                            currentLocation = TrackFileMan.getNextLocation(currentLocation, mode);
                        }
                    } while (currentLocation < 0);
                    if (moved) {
                        newRace->setLocationID(TrackFileMan.getLocationID(currentLocation));
                        if (!TrackFileMan.isBAMLocation(currentLocation)) {
                            cBENewRaceInterface::bIsBamLocation = false;
                        }
                        if (cBENewRaceInterface::newRace.iLocationIdx == kLOCATION_DEBUG) {
                            newRace->setDebugLocationFile(TrackFileMan.getLocationFile(currentLocation));
                        }
                    }
                    newRace->submit();
                    int event = newRace->getGameEvent();
                    if (!newRace->setGameEvent(static_cast<eBEGameEvent>(event))) {
                        for (event = (event + 1) % kGAMEEVENT_NUM; !newRace->setGameEvent(static_cast<eBEGameEvent>(event));
                             event = (event + 1) % 14) {
                        }
                        newRace->submit();
                    }
                    int numAI = newRace->getAIRiders_Num();
                    int maxAI = getMaxAIRiders(newRace->getGamePath(), newRace->getGameMode(),
                                               static_cast<eBEGameEvent>(newRace->getGameEvent()));
                    if (numAI > maxAI) {
                        newRace->setNumberAI(maxAI);
                        newRace->submit();
                    }
                }
            }
            break;
        }
        case kGameEventItem: {
            cBENewRaceInterface* newRace =
                static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
            int event = newRace->getGameEvent();
            if (newRace->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
                newRace->setGameMode(kGAMEMODE_FREERIDE);
                newRace->setNumberAI(0);
            } else if (menukey == kMenuKeyRight || menukey == kMenuKeyLeft) {
                do {
                    if (menukey == kMenuKeyRight) {
                        event = (event + 1) % 14;
                    } else if (menukey == kMenuKeyLeft) {
                        event = (event + 13) % 14;
                    }
                } while (!newRace->setGameEvent(static_cast<eBEGameEvent>(event)));
            }
            newRace->submit();
            int numAI = newRace->getAIRiders_Num();
            int maxAI = getMaxAIRiders(newRace->getGamePath(), newRace->getGameMode(),
                                       static_cast<eBEGameEvent>(newRace->getGameEvent()));
            if (numAI > maxAI) {
                newRace->setNumberAI(maxAI);
                newRace->submit();
            }
            break;
        }
        case kFirstTimeWCItem: {
            cBENewRaceInterface* newRace =
                static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
            cBENewPlayerInterface* newPlayer =
                static_cast<cBENewPlayerInterface*>(SSXApp->getBE()->getInterface(kInt_Newplayer));
            bool firstTime = newPlayer->isFirstTimeWC(0);
            if (newRace->getGamePath() == kGAMEPATH_WORLDCIRCUIT && (menukey == kMenuKeyRight || menukey == kMenuKeyLeft)) {
                if (menukey == kMenuKeyRight) {
                    firstTime = true;
                } else if (menukey == kMenuKeyLeft) {
                    firstTime = false;
                }
                newPlayer->setIsFirstTimeWC(0, firstTime);
                newPlayer->setFirstTimeOnTrack(firstTime, 0, kLOCATION_ABC1);
                newPlayer->submit();
            }
            break;
        }
        case kTrackItem: {
            cBENewRaceInterface* newRace =
                static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
            if (menukey == kMenuKeyRight || menukey == kMenuKeyLeft) {
                if (newRace->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
                    if (menukey == kMenuKeyRight) {
                        currentLocation = TrackFileMan.getNextWCBAMStartLocation(currentLocation);
                    } else if (menukey == kMenuKeyLeft) {
                        currentLocation = TrackFileMan.getPrevWCBAMStartLocation(currentLocation);
                    }
                } else {
                    eBEGameMode mode = newRace->getGameMode();
                    do {
                        if (menukey == kMenuKeyRight) {
                            currentLocation = TrackFileMan.getNextLocation(currentLocation, newRace->getGameMode());
                        } else {
                            currentLocation = TrackFileMan.getPrevLocation(currentLocation, newRace->getGameMode());
                        }
                        if (currentLocation >= 0) {
                            break;
                        }
                        do {
                            mode = static_cast<eBEGameMode>((mode + 1) % 7);
                        } while (!newRace->setGameMode(mode));
                    } while (currentLocation < 0);
                    newRace->submit();
                }
                newRace->setLocationID(TrackFileMan.getLocationID(currentLocation));
                if (!TrackFileMan.isBAMLocation(currentLocation)) {
                    cBENewRaceInterface::bIsBamLocation = false;
                }
                if (cBENewRaceInterface::newRace.iLocationIdx == kLOCATION_DEBUG) {
                    newRace->setDebugLocationFile(TrackFileMan.getLocationFile(currentLocation));
                }
                newRace->submit();
            }
            break;
        }
        case kHomoItem:
            // The PS2 has one board (homo) type, so both directions wrap to it.
            if (menukey == kMenuKeyRight) {
                CurrentHomo = (CurrentHomo + 1) % 1;
            } else if (menukey == kMenuKeyLeft) {
                CurrentHomo = (CurrentHomo + 1 - 1) % 1;
            }
            SSXApp->getBE()->setHomoType(CurrentHomo);
            break;
        case kCharItem: {
            cBENewPlayerInterface* newPlayer =
                static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
            if (menukey == kMenuKeyRight) {
                CurrentChar = (CurrentChar + 1) % 10;
            } else if (menukey == kMenuKeyLeft) {
                CurrentChar = (CurrentChar + 9) % 10;
            }
            newPlayer->setPlayerCharID(0, CurrentChar);
            newPlayer->submit();
            break;
        }
        case kCtrlMapItem: {
            if (menukey == kMenuKeyRight || menukey == kMenuKeyLeft) {
                CurrentMap = !CurrentMap;
            }
            cBENewPlayerInterface* newPlayer =
                static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
            newPlayer->setControllerMapping(0, CurrentMap);
            newPlayer->submit();
            break;
        }
        case kNumAIRidersItem: {
            cBENewRaceInterface* newRace =
                static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
            int number = newRace->getAIRiders_Num();
            int maxAI = getMaxAIRiders(newRace->getGamePath(), newRace->getGameMode(),
                                       static_cast<eBEGameEvent>(newRace->getGameEvent()));
            if (maxAI < number) {
                number = maxAI;
            }
            do {
                if (menukey == kMenuKeyRight) {
                    number = (newRace->getAIRiders_Num() + 1) % (maxAI + 1);
                } else if (menukey == kMenuKeyLeft) {
                    number = (newRace->getAIRiders_Num() + maxAI) % (maxAI + 1);
                }
            } while (!newRace->setNumberAI(number) && (menukey == kMenuKeyRight || menukey == kMenuKeyLeft));
            newRace->submit();
            break;
        }
        case kScreenCalibrationItem:
            if (menukey == kMenuKeyRight) {
                CurrentBack = (CurrentBack + 2) % (BackgroundMan.getNumImages() + 1) - 1;
            } else if (menukey == kMenuKeyLeft) {
                CurrentBack = (CurrentBack + BackgroundMan.getNumImages() + 1) % (BackgroundMan.getNumImages() + 1) - 1;
            }
            BackgroundMan.setActiveImage(CurrentBack);
            break;
        case kHDTVItem:
            if (menukey == kMenuKeyRight || menukey == kMenuKeyLeft) {
                cGraphicsMan::TheGraphicsMan->SetDTV(!cGraphicsMan::TheGraphicsMan->GetDTV());
            }
            break;
        case kPlayListItem:
            if (menukey == kMenuKeyRight) {
                CurrentPlayList = (CurrentPlayList + 1) % cAudioInterface::bxAudio()->mNumPlayLists;
                cAudioInterface::bxAudio()->SetActivePlayList(cAudioInterface::bxAudio()->mPlayListNames[CurrentPlayList]);
            } else if (menukey == kMenuKeyLeft) {
                int count = cAudioInterface::bxAudio()->mNumPlayLists;
                CurrentPlayList = (CurrentPlayList + count - 1) % cAudioInterface::bxAudio()->mNumPlayLists;
                cAudioInterface::bxAudio()->SetActivePlayList(cAudioInterface::bxAudio()->mPlayListNames[CurrentPlayList]);
            }
            break;
        case kNetworkItem: {
            if (menukey == kMenuKeySelect) {
                if (CurrentNetMode == kNetMode_NetGui) {
                    launchNetGui();
                }
                if (CurrentNetMode == kNetMode_DNAS) {
                    runDnasAuth();
                }
            }
            if (!cCommSystem::mCommSystem) {
                return;
            }
            if (menukey == kMenuKeyRight) {
                CurrentNetMode++;
                if (cCommSystem::mNumNetConn <= 0 && (CurrentNetMode == kNetMode_Host || CurrentNetMode == kNetMode_Join)) {
                    CurrentNetMode = kNetMode_NetGui;
                }
            } else if (menukey == kMenuKeyLeft) {
                CurrentNetMode--;
                if (cCommSystem::mNumNetConn <= 0 && (CurrentNetMode == kNetMode_Host || CurrentNetMode == kNetMode_Join)) {
                    CurrentNetMode = kNetMode_Disabled;
                }
            }
            if (CurrentNetMode > kNetMode_DNAS) {
                CurrentNetMode = kNetMode_Disabled;
            }
            if (CurrentNetMode < 0) {
                CurrentNetMode = kNetMode_DNAS;
            }
            cBENetworkInterface* network =
                static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
            cBENetworkInterface::networkOpt.bIsNetworkGame = debugNetOn(CurrentNetMode);
            cBENetworkInterface::networkOpt.bIsHost = CurrentNetMode == kNetMode_Host;
            network->submit();
            if (CurrentNetMode != kNetMode_Disabled) {
                if (CurrentNetMode != kNetMode_NetGui) {
                    if (debugCommIdle(cCommSystem::mCommSystem)) {
                        cCommSystem::mCommSystem->netConnConnect(0);
                        while (debugCommBusy(cCommSystem::mCommSystem)) {
                            cCommSystem::mCommSystem->update();
                            SYNCTASK_run(0);
                            THREAD_yieldticks(1);
                        }
                    }
                }
            } else {
                if (!debugCommIdle(cCommSystem::mCommSystem)) {
                    cCommSystem::mCommSystem->netConnDisconnect();
                }
            }
            break;
        }
        case kLobbyItem:
            if (!cCommSystem::mCommSystem || cCommSystem::mNumNetConn <= 0) {
                return;
            }
            if (menukey == kMenuKeySelect) {
                SSXApp->DebugFE->ActiveScreen = SSXApp->DebugFE->Screens[1];
            }
            break;
        case kRealFEItem:
            break;
        }
    }
    if (menukey == kMenuKeyRight || menukey == kMenuKeyLeft) {
        cBENewPlayerInterface* newPlayer =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        CurrentHomo = SSXApp->getBE()->HomoType;
        CurrentChar = newPlayer->getPlayerCharID(0);
    }
}
#endif

INCLUDE_ASM("fe/debugfe", draw__16cDebugMenuScreen);
#ifdef SKIP_ASM
// Lists the race settings, highlighting the selected line, or shows the chosen background instead.
void cDebugMenuScreen::draw()
{
    if (BackgroundMan.getActiveImage() >= 0) {
        BackgroundMan.renderImage();
    } else {
        cFont* font = SSXApp->DebugFE->Font;
        cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        cBECharacterInterface* character =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        cBENewPlayerInterface* newPlayer =
            static_cast<cBENewPlayerInterface*>(SSXApp->getBE()->getInterface(kInt_Newplayer));
        font->setScale(1.0f, 1.0f);
        float lineHeight = font->getMaxCharHeight();
        tARGB selected(1.0f, 200.0f * (1.0f / 255.0f), 0.0f, 0.0f);
        tARGB normal(1.0f, 200.0f * (1.0f / 255.0f), 200.0f * (1.0f / 255.0f), 200.0f * (1.0f / 255.0f));
        tARGB disabled(1.0f, 100.0f * (1.0f / 255.0f), 100.0f * (1.0f / 255.0f), 100.0f * (1.0f / 255.0f));
        float y = 20.0f;

        font->setColor(SelectedItem == kGamePathItem ? selected : normal);
        font->text(60.0f, y, "Game Path: ");
        font->righttext(580.0f, y, newRace->getPathName());
        y += lineHeight;

        font->setColor(SelectedItem == kGameModeItem ? selected : normal);
        font->text(60.0f, y, "Game Mode: ");
        font->righttext(580.0f, y, newRace->getModeName());
        y += lineHeight;

        font->setColor(SelectedItem == kGameEventItem ? selected : normal);
        font->text(60.0f, y, "Game Event: ");
        font->righttext(580.0f, y, newRace->getEventName());
        y += lineHeight;

        font->setColor(SelectedItem == kFirstTimeWCItem ? selected : normal);
        font->text(60.0f, y, "1st Time WC Flag: ");
        font->righttextf(580.0f, y, "%d", newPlayer->isFirstTimeWC(0));
        y += lineHeight;

        char track[128];
        if (cBENewRaceInterface::bIsBamLocation) {
            sprintf(track, "%s (%s-%s)", newRace->getLocation()->locationName, newRace->getLocation()->bigfileName,
                    newRace->getLocation()->fileName);
        } else {
            sprintf(track, "%s (%s)", newRace->getLocation()->fileName, newRace->getLocation()->fileName);
        }
        font->setColor(SelectedItem == kTrackItem ? selected : normal);
        font->text(60.0f, y, "Track: ");
        font->righttext(580.0f, y, track);
        y += lineHeight;

        font->setColor(SelectedItem == kCharItem ? selected : normal);
        font->text(60.0f, y, "Character: ");
        font->righttext(580.0f, y, character->getName(0));
        y += lineHeight;

        font->setColor(SelectedItem == kCtrlMapItem ? selected : normal);
        font->text(60.0f, y, "Control Map: ");
        font->righttextf(580.0f, y, "%d", newPlayer->getControllerMapping(0));
        y += lineHeight;

        font->setColor(SelectedItem == kHomoItem ? selected : normal);
        font->text(60.0f, y, "Board: ");
        font->righttext(580.0f, y, kDebugMenuItemNames[CurrentHomo]);
        y += lineHeight;

        font->setColor(SelectedItem == kNumAIRidersItem ? selected : normal);
        font->text(60.0f, y, "Number of AI riders: ");
        font->righttextf(580.0f, y, "%d", newRace->getAIRiders_Num());
        y += lineHeight;

        font->setColor(SelectedItem == kScreenCalibrationItem ? selected : normal);
        font->text(60.0f, y, "Screen Calibration: ");
        font->righttextf(580.0f, y, "%d", CurrentBack);
        y += lineHeight;

        font->setColor(SelectedItem == kHDTVItem ? selected : normal);
        font->text(60.0f, y, "HDTV: ");
        font->righttextf(580.0f, y, "%s", cGraphicsMan::TheGraphicsMan->GetDTV() ? "On (480p)" : "Off (NTSC)");
        y += lineHeight;

        font->setColor(SelectedItem == kPlayListItem ? selected : normal);
        font->text(60.0f, y, "Playlist: ");
        font->righttextf(580.0f, y, "%s", cAudioInterface::bxAudio()->mPlayListNames[CurrentPlayList]);
        y += lineHeight;

        unsigned int address = 0;
        if (cCommSystem::mCommSystem) {
            cCommSystem::mCommSystem->netConnLocalAddr(&address);
        }
        char ip[32];
        sprintf(ip, "%d.%d.%d.%d", address >> 24, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF);
        const char* netModes[kNetMode_Num] = { "Disabled", "Host", "Join", "NetGui", "DNAS" };
        if (cCommSystem::mCommSystem) {
            font->setColor(SelectedItem == kNetworkItem ? selected : normal);
        } else {
            font->setColor(SelectedItem == kNetworkItem ? selected : disabled);
        }
        font->func_001DC990(60.0f, y, "Network: %s", ip);
        font->righttextf(580.0f, y, "%s", netModes[CurrentNetMode]);
        y += lineHeight;
        y += 5.0f;

        font->setColor(SelectedItem == kLobbyItem ? selected : disabled);
        font->centertextf(320.0f, y, "Lobby");
        font->setColor(SelectedItem == kRealFEItem ? selected : normal);
        font->centertextf(320.0f, y + lineHeight, "Real Front End");

        if (SSXApp->LoadingModule == 0) {
            font->setColor(tARGB(1.0f, 0.9f, 0.9f, 0.0f));
            font->centertext(320.0f, 420.0f, "press <start> to play");
        }
        font->setColor(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
        font->textf(60.0f, 420.0f, 0.5f, 0.5f, "Anims: %d", 7);
    }
}
#endif

INCLUDE_ASM("fe/debugfe", setGamePath__16cDebugMenuScreeni);
#ifdef SKIP_ASM
// Switches the new race to a game path, remembering the game mode last used on each path.
void cDebugMenuScreen::setGamePath(int newPath)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
    LastGamePathGameMode[newRace->getGamePath()] = newRace->getGameMode();
    newRace->setGamePath(static_cast<eBEGamePath>(newPath));
    newRace->setGameMode(static_cast<eBEGameMode>(LastGamePathGameMode[newPath]));
    newRace->submit();
}
#endif

INCLUDE_ASM("fe/debugfe", connectNetworkGame__16cDebugMenuScreen);
#ifdef SKIP_ASM
void cDebugMenuScreen::connectNetworkGame()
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
        voipStart(VoipMan, address);
        voipStartSession(VoipMan);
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
    int iMaxAIRiders = 5;
    if (path == kGAMEPATH_MULTIPLAYER) {
        iMaxAIRiders = 4;
    }
    switch (mode) {
    case kGAMEMODE_RACE:
    case kGAMEMODE_FREERIDE:
    case kGAMEMODE_TIMECHALLENGE:
    case kGAMEMODE_PNTSCHALLENGE:
        iMaxAIRiders = 0;
        break;
    case kGAMEMODE_SLOPESTYLE:
    case kGAMEMODE_BIGAIR:
    case kGAMEMODE_HALFPIPE:
        iMaxAIRiders = 1;
        break;
    }
    return iMaxAIRiders;
}
#endif

INCLUDE_ASM("fe/debugfe", __12ContinueMenu);
#ifdef SKIP_ASM
ContinueMenu::ContinueMenu() : ContinueItem("Continue")
{
    addItem(&ContinueItem, -1);
}
#endif

INCLUDE_ASM("fe/debugfe", dispatchLobbyEvent__FP8LobbyManPQ26online5Event);
#ifdef SKIP_ASM
// Unnamed: what LobbyMan runs for each event it queues; the debug lobby page sees it first, if it exists.
void dispatchLobbyEvent(LobbyMan* lobby, online::Event* event)
{
    if (gpDebugLobbyScreen) {
        gpDebugLobbyScreen->onLobbyEvent(event);
    }
    postFEEvent(event);
}
#endif

INCLUDE_ASM("fe/debugfe", __17cDebugLobbyScreen);
#ifdef SKIP_ASM
cDebugLobbyScreen::cDebugLobbyScreen()
    : LobbyState(0),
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
    gpDebugLobbyScreen = this;
}
#endif

INCLUDE_ASM("fe/debugfe", _$_17cDebugLobbyScreen);
#ifdef SKIP_ASM
cDebugLobbyScreen::~cDebugLobbyScreen() {
    gpDebugLobbyScreen = 0;
}
#endif

INCLUDE_ASM("fe/debugfe", update__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::update()
{
    cCommSystem::mCommSystem->update();
    LobbyMan::mLobbyMan->update();
    cMenu* menu = MenuSys.MenuDepth > 0 ? MenuSys.MenuStack[MenuSys.MenuDepth - 1] : 0;
    if (menu) {
        MenuSys.input();
    }
    updateConnect();
}
#endif

INCLUDE_RODATA("fe/debugfe", D_0045D060);

INCLUDE_ASM("fe/debugfe", onLobbyEvent__17cDebugLobbyScreenPQ26online5Event);
#ifdef SKIP_ASM
// Pops every open menu (the lobby handlers inline this before opening the next one).
static inline void closeMenus(cMenuSys* menus)
{
    while (menus->MenuDepth) {
        menus->popMenu();
    }
}

void cDebugLobbyScreen::onLobbyEvent(online::Event* event)
{
    switch (event->Type) {
    case 0x115:
        closeMenus(&MenuSys);
        if (SSXApp->AutoLobby) {
            LobbyState = 0;
            break;
        }
        LobbyState = 0x13;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 0x102:
        onLobbyResult(static_cast<online::ErrorEvent*>(event)->Error);
        break;
    case 0xC9:
        if (SSXApp->AutoLobby) {
            LobbyMan::mLobbyMan->accountname = static_cast<const char*>(SSXApp->UserName);
            LobbyMan::mLobbyMan->password = static_cast<const char*>(SSXApp->Password);
            LobbyMan::mLobbyMan->authenticate();
            LobbyState = 5;
        } else {
            LobbyState = 3;
            MenuSys.pushMenu(&mAccountMenu);
        }
        break;
    case 0xCB:
        LobbyState = 5;
        LobbyMan::mLobbyMan->accountname = static_cast<const char*>(UserName);
        LobbyMan::mLobbyMan->password = static_cast<const char*>(Password);
        LobbyMan::mLobbyMan->authenticate();
        break;
    case 0xD4:
        if (SSXApp->AutoLobby) {
            LobbyState = 7;
            LobbyMan::mLobbyMan->selectPersona(0);
        } else {
            mPersonaMenu.setpersonas(LobbyMan::mLobbyMan);
            MenuSys.pushMenu(&mPersonaMenu);
            LobbyState = 6;
        }
        break;
    case 0xDA:
        if (SSXApp->AutoLobby) {
            for (int i = 0; i < LobbyMan::mLobbyMan->getRoomCount(); i++) {
                if (strcmp(LobbyMan::mLobbyMan->getRoomName(i), "A.West") == 0) {
                    LobbyMan::mLobbyMan->joinRoom(i, 0);
                    LobbyState = 0xB;
                }
            }
        } else {
            MenuSys.pushMenu(&mLobbyMenu);
            LobbyState = 0xA;
        }
        break;
    case 0xD6:
    case 0xD8:
        mPersonaMenu.setpersonas(LobbyMan::mLobbyMan);
        MenuSys.pushMenu(&mPersonaMenu);
        LobbyState = 6;
        break;
    case 0xDC:
        if (LobbyMan::mLobbyMan->isInRoom()) {
            MenuSys.pushMenu(&mRoomMenu);
            LobbyState = 0xC;
        } else {
            MenuSys.pushMenu(&mLobbyMenu);
            LobbyState = 0xA;
        }
        break;
    case 0xED:
    case 0xF0:
    case 0xF1:
        LobbyState = 0x11;
        closeMenus(&MenuSys);
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 0xEF:
        startNetworkRace();
        LobbyState = 0x10;
        break;
    case 0xEC:
        if (LobbyState == 0xC) {
            closeMenus(&MenuSys);
            LobbyState = 0xF;
            Challenger = static_cast<tChallengeEvent*>(event)->Player;
            mChallengeMenu.NameItem.Caption = Challenger;
            MenuSys.pushMenu(&mChallengeMenu);
        } else {
            LobbyMan::mLobbyMan->declineChallenge(static_cast<tChallengeEvent*>(event)->Player);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/debugfe", onLobbyResult__17cDebugLobbyScreeni);
#ifdef SKIP_ASM
void cDebugLobbyScreen::onLobbyResult(int result)
{
    LastResult = result;
    switch (LobbyState) {
    case 2:
        LobbyState = 0x12;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 4:
        LobbyState = 0x14;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 5:
        if (SSXApp->AutoLobby) {
            LobbyMan::mLobbyMan->accountname = static_cast<const char*>(SSXApp->UserName);
            LobbyMan::mLobbyMan->password = static_cast<const char*>(SSXApp->Password);
            LobbyMan::mLobbyMan->authenticate();
        } else {
            LobbyState = 0x15;
            MenuSys.pushMenu(&mContinueMenu);
        }
        break;
    case 7:
        LobbyState = 0x16;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 8:
        LobbyState = 0x16;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 9:
        LobbyState = 0x16;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 11:
        LobbyState = 0x17;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    case 13:
        LobbyState = 0x18;
        MenuSys.pushMenu(&mContinueMenu);
        break;
    }
}
#endif

INCLUDE_ASM("fe/debugfe", updateConnect__17cDebugLobbyScreen);
#ifdef SKIP_ASM
// True while the network connection is idle (state 1).
static inline bool netConnIdle(cCommSystem* comm)
{
    return comm->mNetConnState == 1;
}

void cDebugLobbyScreen::updateConnect()
{
    int page;
    do {
        page = LobbyState;
        switch (page) {
        case 0:
            if (netConnIdle(cCommSystem::mCommSystem)) {
                cCommSystem::mCommSystem->netConnConnect(0);
            }
            LobbyState = 1;
            break;
        case 1:
            if (cCommSystem::mCommSystem->mNetConnState != 3 && cCommSystem::mCommSystem->mNetConnState != 4) {
                LobbyMan::mLobbyMan->connect(0);
                LobbyState = 2;
            }
            break;
        case 13:
            if (!MenuSys.isActive()) {
                MenuSys.pushMenu(&mAbortMenu);
            }
            break;
        case 17:
            if (!MenuSys.isActive()) {
                LobbyState = 0xC;
                MenuSys.pushMenu(&mRoomMenu);
            }
            break;
        case 24:
            if (!MenuSys.isActive()) {
                MenuSys.pushMenu(&mRoomMenu);
                LobbyState = 0xC;
            }
            break;
        case 21:
            if (!MenuSys.isActive()) {
                LobbyState = 3;
                MenuSys.pushMenu(&mAccountMenu);
            }
            break;
        case 20:
            if (!MenuSys.isActive()) {
                LobbyState = 3;
                MenuSys.pushMenu(&mAccountMenu);
            }
            break;
        case 18:
        case 19:
            if (!MenuSys.isActive()) {
                LobbyState = 0;
            }
            break;
        case 22:
            if (!MenuSys.isActive()) {
                mPersonaMenu.setpersonas(LobbyMan::mLobbyMan);
                MenuSys.pushMenu(&mPersonaMenu);
                LobbyState = 6;
            }
            break;
        case 23:
            if (!MenuSys.isActive()) {
                MenuSys.pushMenu(&mLobbyMenu);
                LobbyState = 0xA;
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
            mLobbyMenu.updaterooms(LobbyMan::mLobbyMan);
            break;
        case 12:
            if (!MenuSys.MenuDepth) {
                int room = -1; // the argument is a room index (-1: the default room); see lobbyman.h
                LobbyMan::mLobbyMan->joinRoom(room, 0);
                LobbyState = 0xB;
            } else {
                mRoomMenu.updateusers(LobbyMan::mLobbyMan);
            }
            break;
        case 3:
            if (!MenuSys.MenuDepth) {
                MenuSys.pushMenu(&mAccountMenu);
            }
            break;
        case 14:
            if (!MenuSys.MenuDepth) {
                LobbyState = 0xC;
                MenuSys.pushMenu(&mRoomMenu);
            }
            break;
        case 16:
            if (cCommSystem::mCommSystem->isChannelConnected(RaceChannel)) {
                cGameComm::construct(RaceChannel, LobbyMan::mLobbyMan->ishost);
                SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
                unsigned int address;
                cCommSystem::mCommSystem->netConnLocalAddr(&address);
                voipStart(VoipMan, address);
                voipStartSession(VoipMan);
            }
            break;
        }
    } while (LobbyState != page);
}
#endif

INCLUDE_ASM("fe/debugfe", startNetworkRace__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::startNetworkRace()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    race->setGamePath(kGAMEPATH_SINGLEEVENT);
    race->setGameMode(kGAMEMODE_FREERIDE);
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
    cBENetworkInterface::networkOpt.bIsHost = LobbyMan::mLobbyMan->ishost;
    network->submit();

    unsigned int address;
    if (cBENetworkInterface::networkOpt.bIsHost) {
        address = LobbyMan::mLobbyMan->oppoaddr;
    } else {
        address = LobbyMan::mLobbyMan->hostaddr;
    }
    char host[256];
    sprintf(host, "%d.%d.%d.%d", address >> 24, (address >> 16) & 0xFF, (address >> 8) & 0xFF, address & 0xFF);
    RaceChannel = cCommSystem::mCommSystem->openDSockChannel(host, cBENetworkInterface::networkOpt.iPort,
                                                              cBENetworkInterface::networkOpt.bIsHost);
    LobbyState = 0x10;
}
#endif

INCLUDE_ASM("fe/debugfe", createAccount__17cDebugLobbyScreenPCcT1);
#ifdef SKIP_ASM
void cDebugLobbyScreen::createAccount(const char* first, const char* second)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    UserName = first;
    Password = second;
    LobbyState = 4;
    tNetAccount* account = &LobbyMan::mLobbyMan->newaccount;
    account->Name = first;
    account->Password = second;
    account->ConfirmPassword = second;
    account->Mail = "please@get.lost";
    account->BirthYear = 1950;
    account->Gender = 1;
    account->BirthMonth = 1;
    account->ShareInfo = 0;
    account->Inform = 0;
    account->BirthDay = 1;
    LobbyMan::mLobbyMan->createAccount(account);
}
#endif

INCLUDE_ASM("fe/debugfe", login__17cDebugLobbyScreenPCcT1);
#ifdef SKIP_ASM
void cDebugLobbyScreen::login(const char* first, const char* second)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    UserName = first;
    Password = second;
    LobbyState = 5;
    LobbyMan::mLobbyMan->accountname = static_cast<const char*>(UserName);
    LobbyMan::mLobbyMan->password = static_cast<const char*>(Password);
    LobbyMan::mLobbyMan->authenticate();
}
#endif

INCLUDE_ASM("fe/debugfe", createPersona__17cDebugLobbyScreenPCc);
#ifdef SKIP_ASM
void cDebugLobbyScreen::createPersona(const char* name)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    LobbyState = 8;
    LobbyMan::mLobbyMan->createPersona(name);
}
#endif

INCLUDE_ASM("fe/debugfe", deletePersona__17cDebugLobbyScreeni);
#ifdef SKIP_ASM
void cDebugLobbyScreen::deletePersona(int id)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    LobbyState = 9;
    LobbyMan::mLobbyMan->deletePersona(id);
}
#endif

INCLUDE_ASM("fe/debugfe", selectPersona__17cDebugLobbyScreeni);
#ifdef SKIP_ASM
void cDebugLobbyScreen::selectPersona(int id)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    LobbyState = 7;
    LobbyMan::mLobbyMan->selectPersona(id);
}
#endif

INCLUDE_ASM("fe/debugfe", joinRoom__17cDebugLobbyScreenPCc);
#ifdef SKIP_ASM
void cDebugLobbyScreen::joinRoom(const char* room)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    LobbyState = 11;
    LobbyMan::mLobbyMan->joinRoom(reinterpret_cast<int>(room), 0);
}
#endif

INCLUDE_ASM("fe/debugfe", selectUser__17cDebugLobbyScreeni);
#ifdef SKIP_ASM
void cDebugLobbyScreen::selectUser(int user)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    LobbyState = 13;
}
#endif

INCLUDE_ASM("fe/debugfe", openChatMenu__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::openChatMenu()
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    LobbyState = 14;
    MenuSys.pushMenu(&mChatMenu);
}
#endif

INCLUDE_ASM("fe/debugfe", sendChat__17cDebugLobbyScreenPCc);
#ifdef SKIP_ASM
void cDebugLobbyScreen::sendChat(const char* message)
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    MenuSys.pushMenu(&mRoomMenu);
    LobbyState = 12;
    LobbyMan::mLobbyMan->sendChat(message);
}
#endif

INCLUDE_ASM("fe/debugfe", acceptChallenge__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::acceptChallenge()
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    LobbyState = 13;
    LobbyMan::mLobbyMan->acceptChallenge(Challenger, 0);
}
#endif

INCLUDE_ASM("fe/debugfe", declineChallenge__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::declineChallenge()
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    MenuSys.pushMenu(&mRoomMenu);
    LobbyState = 12;
    LobbyMan::mLobbyMan->declineChallenge(Challenger);
}
#endif

INCLUDE_ASM("fe/debugfe", cancelChallenge__17cDebugLobbyScreen);
#ifdef SKIP_ASM
void cDebugLobbyScreen::cancelChallenge()
{
    cMenuSys* menus = &MenuSys;
    while (menus->MenuDepth) {
        menus->popMenu();
    }
    MenuSys.pushMenu(&mRoomMenu);
    LobbyState = 12;
    LobbyMan::mLobbyMan->cancelChallenge(1, 0);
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

INCLUDE_ASM("fe/debugfe", draw__17cDebugLobbyScreen);
#ifdef SKIP_ASM
// Shows what the lobby is doing (or the error and its text, or the challenge's details), the open menu and, once
// connected, this machine's address.
void cDebugLobbyScreen::draw()
{
    cFont* font = SSXApp->DebugFE->Font;
    switch (LobbyState) {
    case 0:
    case 1:
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 200.0f, "Connecting to network");
        break;
    case 2:
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 200.0f, "Connecting to lobby");
        break;
    case 4:
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 200.0f, "Creating account");
        break;
    case 5:
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 200.0f, "Authenticating account");
        break;
    case 8:
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 200.0f, "Creating Persona");
        break;
    case 9:
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 200.0f, "Deleting Persona");
        break;
    case 7:
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 200.0f, "Selecting Persona");
        break;
    case 11:
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 200.0f, "Selecting Room");
        break;
    case 13:
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 100.0f, "Waiting for reponse");
        break;
    case 17:
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 100.0f, "Challenge Declined!");
        break;
    case 18: {
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 100.0f, "Error Connecting!");
        font->setScale(0.8f, 0.8f);
        font->setColor(tARGB(1.0f, 0.9f, 0.9f, 0.9f));
        font->centertext(320.0f, 150.0f, LobbyMan::mLobbyMan->getErrorString(LastResult));
        break;
    }
    case 19: {
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 100.0f, "Disconnected from server!");
        font->setScale(0.8f, 0.8f);
        font->setColor(tARGB(1.0f, 0.9f, 0.9f, 0.9f));
        font->centertext(320.0f, 150.0f, LobbyMan::mLobbyMan->getErrorString(LastResult));
        break;
    }
    case 20: {
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 100.0f, "Error Creating Account!");
        font->setScale(0.8f, 0.8f);
        font->setColor(tARGB(1.0f, 0.9f, 0.9f, 0.9f));
        font->centertext(320.0f, 150.0f, LobbyMan::mLobbyMan->getErrorString(LastResult));
        break;
    }
    case 22: {
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 100.0f, "Persona Error!");
        font->setScale(0.8f, 0.8f);
        font->setColor(tARGB(1.0f, 0.9f, 0.9f, 0.9f));
        font->centertext(320.0f, 150.0f, LobbyMan::mLobbyMan->getErrorString(LastResult));
        break;
    }
    case 21: {
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 100.0f, "Error Authenticating Account!");
        font->setScale(0.8f, 0.8f);
        font->setColor(tARGB(1.0f, 0.9f, 0.9f, 0.9f));
        font->centertext(320.0f, 150.0f, LobbyMan::mLobbyMan->getErrorString(LastResult));
        break;
    }
    case 23: {
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 100.0f, "Error Entering room!");
        font->setScale(0.8f, 0.8f);
        font->setColor(tARGB(1.0f, 0.9f, 0.9f, 0.9f));
        font->centertext(320.0f, 150.0f, LobbyMan::mLobbyMan->getErrorString(LastResult));
        break;
    }
    case 24: {
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 100.0f, "Error Issueing Challenge!");
        font->setScale(0.8f, 0.8f);
        font->setColor(tARGB(1.0f, 0.9f, 0.9f, 0.9f));
        font->centertext(320.0f, 150.0f, LobbyMan::mLobbyMan->getErrorString(LastResult));
        break;
    }
    case 16: {
        font->setScale(1.5f, 1.5f);
        font->setColor(tARGB(1.0f, 0.9f, 0.2f, 0.2f));
        font->centertext(320.0f, 100.0f, "Play Game!");
        font->setScale(0.7f, 0.7f);
        font->setColor(tARGB(1.0f, 0.9f, 0.9f, 0.6f));
        float y = 200.0f;
        font->text(110.0f, y, "Game:");
        font->righttext(530.0f, y, LobbyMan::mLobbyMan->match.Name);
        y += 20.0f;
        font->text(110.0f, y, "Opponent:");
        font->righttext(530.0f, y, LobbyMan::mLobbyMan->opponent);
        y += 20.0f;
        font->text(110.0f, y, "Host/Client:");
        font->righttext(530.0f, y, LobbyMan::mLobbyMan->ishost ? "Host" : "Client");
        y += 20.0f;
        font->text(110.0f, y, "Host Address:");
        unsigned int host = LobbyMan::mLobbyMan->hostaddr;
        font->righttextf(530.0f, y, "%d.%d.%d.%d", host >> 24, (host >> 16) & 0xFF, (host >> 8) & 0xFF, host & 0xFF);
        y += 20.0f;
        font->text(110.0f, y, "Client Address:");
        unsigned int client = LobbyMan::mLobbyMan->oppoaddr;
        font->righttextf(530.0f, y, "%d.%d.%d.%d", client >> 24, (client >> 16) & 0xFF, (client >> 8) & 0xFF,
                         client & 0xFF);
        y += 20.0f;
        font->text(110.0f, y, "Seed:");
        font->righttextf(530.0f, y, "%d", LobbyMan::mLobbyMan->matchseed);
        break;
    }
    }
    font->setScale(0.9f, 0.9f);
    cMenu* menu = MenuSys.MenuDepth > 0 ? MenuSys.MenuStack[MenuSys.MenuDepth - 1] : 0;
    if (menu) {
        MenuSys.render();
    }
    bool connected = cCommSystem::mCommSystem->mNetConnState == 5;
    if (connected) {
        unsigned int address;
        cCommSystem::mCommSystem->netConnLocalAddr(&address);
        font->setScale(0.8f, 0.8f);
        font->setColor(tARGB(1.0f, 0.9f, 0.9f, 0.2f));
        font->centertextf(320.0f, 420.0f, "%d.%d.%d.%d", address >> 24, (address >> 16) & 0xFF, (address >> 8) & 0xFF,
                          address & 0xFF);
    }
}
#endif

INCLUDE_ASM("fe/debugfe", update__10cHeartBeat);
#ifdef SKIP_ASM
// Moves the heartbeat point two steps along its sine curves and adds each position to the trail.
void cHeartBeat::update()
{
    for (int i = 0; i < 2; i++) {
        t2Vector step(EA::Math::fSin(Phase.Vector.X), EA::Math::fSin(Phase.Vector.Y));
        step.Vector.X += 1.9f;
        step.Vector.Y += 1.9f;
        step.Vector.X *= 0.032f;
        step.Vector.Y *= 0.032f;
        Phase += t2Vector(0.005f, 0.009f);
        Angle += step;
        Phase.Vector.X = minradian(Phase.Vector.X);
        Phase.Vector.Y = minradian(Phase.Vector.Y);
        Angle.Vector.X = minradian(Angle.Vector.X);
        Angle.Vector.Y = minradian(Angle.Vector.Y);
        HistoryIdx = (HistoryIdx + 1) % 64;
        t2Vector point(EA::Math::fSin(Angle.Vector.X) * 20.0f + 550.0f, EA::Math::fSin(Angle.Vector.Y) * 20.0f + 420.0f);
        History[HistoryIdx] = point;
    }
}
#endif

INCLUDE_ASM("fe/debugfe", draw__10cHeartBeati);
#ifdef SKIP_ASM
// Draws the trail oldest first, fading in as it gets newer, then the current point.
void cHeartBeat::draw(int tid)
{
    cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_GREATER, 13);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    cGraphicsMan::TheGraphicsMan->SetDepthMask(GM_ZMASK_ON);
    t2Vector size(6.0f, 6.0f);
    cGraphicsMan::TheGraphicsMan->SetTexture(tid, 0);
    for (int i = 1; i < 64; i++) {
        const t2Vector& point = History[(HistoryIdx + i) % 64];
        float t = i / 64.0f;
        G2D->drawRect(point - 0.5f * size, point + 0.5f * size,
                             tARGB(t * t * 0.15f, 0.5f, t * 0.2f + 0.3f, t * (t * 0.5f)), 0.0f);
    }
    G2D->drawRect(History[HistoryIdx] - size, History[HistoryIdx] + size, tARGB(0.5f, 0.25f, 0.25f, 0.5f), 0.0f);
}
#endif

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
            ParticleTID = GrMan->AddTexture(shape, "part", GM_TEXTYPE_DYNAMIC, true, -1);
        }
        delete[] static_cast<char*>(file);
    }
    char* menuFile = FILE_load("data/fonts/menu.ssh", 0x100);
    BoxTID = cGraphicsMan::TheGraphicsMan->AddTexture(static_cast<SHAPE*>(INLINESHAPE_pointer(menuFile, 0)), "menu",
                                                       GM_TEXTYPE_DYNAMIC, true, -1);
    if (menuFile) {
        delete[] menuFile;
    }
    for (int i = 0; i < 2; i++) {
        Screens[i] = 0;
    }
    ActiveScreen = Screens[0] = new ("DebugMenu", 0, 0) cDebugMenuScreen;
    Screens[1] = new ("LobbyMenu", 0, 0) cDebugLobbyScreen;
    if (SSXApp->AutoLobby) {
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
    // PSP: tests the result rather than passing it on (the sltu).
    return cFadeScreen::loseFocus() != 0;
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
        cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_GREATER, 0xD);
        cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
        cGraphicsMan::TheGraphicsMan->SetDepthMask(GM_ZMASK_ON);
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

