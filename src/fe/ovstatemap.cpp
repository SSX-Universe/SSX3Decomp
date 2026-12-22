#include "common.h"
#include "fe/ovstatemapclass.h"
#include "fe/ovstatemap.h"
#include "be/beintreward.h"
#include "fe/feasyncfile.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "ui/uitext.h"
#include "ui/uiinput.h"
#include "ui/uiicon.h"
#include "ui/uiscreen.h"
#include "ui/uistate.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "ui/uimenu.h"
#include "ui/uiengine.h"
#include "ui/uisound.h"
#include "bx/hashname.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "fe/ovstates.h"
#include <stdio.h>
#include "ui/uistatestack.h"
#include "ui/uithing.h"
#include "be/beintmission.h"
#include "fe/festatecharequip.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "main/game.h"
#include "argb.h"
#include "path/pathsys.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "util/bxustr.h"
#include "bx/memman.h"
#include "be/beintecon.h"
#include "be/beintscore.h"
#include "be/berules.h"
#include "main/gamemodeman.h"
#include "realmem.h"

// The unhighlighted pair of the map screen's text colours (shared with cOVState_MAP); the real names aren't known.
extern const tARGB kMAPCOLOR_REGULAR_LOCKED;
extern const tARGB kMAPCOLOR_REGULAR;
extern const tARGB kMAPCOLOR_HIGHLIGHTED; // the highlighted text colour
extern cUISoundInterface gUISoundNull; // the silent default sound interface
extern char D_004A25F8[]; // "pghl", the peak goal highlight (defined at the end of this file)
extern char D_004A2600[]; // "ehl", the event highlight

#ifdef SKIP_ASM
// .sdata just before this file's piece in retail: it stays in the asm piece, because starting the C++ piece 4 bytes
// earlier would move the 8-aligned literals below.
eMapStyle cUITemplate_MAP::mMapStyle = kMAPSTYLE_FE_SELECTPEAKEVENT;
#endif
eMapFEStartPoint cUITemplate_MAP::mMapFEStart = kMAPFESTARTPOINT_PEAK;
eMapState cUITemplate_MAP::mMapState = kMAPSTATE_SELECTPEAK;
eMapSelectableEvent cUITemplate_MAP::mSelectedEvent = kMAPEVENT_RACE;
int cUITemplate_MAP::mPeak = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A25A8[] = "MapPic";
char D_004A25B0[] = "maptab";
char D_004A25B8[] = "pdaart";
char D_004A25C0[] = "feart";
char D_004A25C8[] = "pdaxbb";
char D_004A25D0[] = "pdangcb";
char D_004A25D8[] = "PEAKno";
char D_004A25E0[] = "Peak3";
char D_004A25E8[] = "Peak2";
char D_004A25F0[] = "Peak1";
char D_004A25F8[] = "pghl";
char D_004A2600[] = "ehl";
char D_004A2608[] = "SP_Info";
char D_004A2610[] = "Locks";
char D_004A2618[] = "pdaps2x";
char D_004A2620[] = "pdaxba";
char D_004A2628[] = "pdangca";
char D_004A2630[] = "SE_Info";
char D_004A2638[] = "Popup1";
char D_004A2640[] = "Popup2";
char D_004A2648[] = "phl";
char D_004A2650[] = "lock0";
char D_004A2658[] = "lock%d";
char D_004A2660[] = "%d / 5";
char D_004A2668[] = "%d / 2";
char D_004A2670[] = "%d / 1";
char D_004A2678[] = "%d / 14";
char D_004A2680[] = "%d / 12";
char D_004A2688[] = "%d / 24";
char D_004A2690[] = "%d%%";
char D_004A2698[] = "%S %s";
char D_004A26A0[] = "%S Jam";
#endif
#ifndef SKIP_ASM
// The event path names by peak; the C++ build defines them at the end of this file. The asm build has the strings
// in this unit's INCLUDE_RODATA constants.
extern char D_00471348[];
extern char D_00471358[];
extern char D_004713F0[];
extern char D_00471400[];
extern char D_00471410[];
extern char D_00471438[];
extern char D_00471448[];
extern char D_00471478[];
const char* kEventPathPeak1[2] = { D_00471348, D_00471358 };
const char* kEventPathPeak2a[2] = { D_004713F0, D_00471410 };
const char* kEventPathPeak2b[2] = { D_004713F0, D_00471400 };
const char* kEventPathPeak3a[2] = { D_00471438, D_00471448 };
const char* kEventPathPeak3b[2] = { D_00471438, D_00471478 };
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A26D0[] = "SE_Run";
char D_004A26D8[] = "Rival";
char D_004A26E0[] = "N/A";
char D_004A26E8[] = "Map";
char D_004A26F0[] = "%s: %d";
#endif

INCLUDE_ASM("fe/ovstatemap", getMapLocationInfo__Fiii);
#ifdef SKIP_ASM
tMapLocation getMapLocationInfo(int peak, int index, int mode)
{
    if (mode == kMAPEVENT_RACE) {
        return kPeakRaceLocations[peak][index];
    }
    if (mode == kMAPEVENT_FREESTYLE) {
        return kPeakFreestyleLocations[peak][index];
    }
    if (mode == kMAPEVENT_FREERIDE) {
        return kPeakFreerideLocations[peak][index];
    }
    return kPeakRaceLocations[0][0];
}
#endif

INCLUDE_ASM("fe/ovstatemap", init__15cUITemplate_MAP);
#ifdef SKIP_ASM
void cUITemplate_MAP::init()
{
    if (static_cast<unsigned int>(mMapStyle) > kMAPSTYLE_BE_SELECTPEAKEVENT) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        mPeak = race->getLocation()->segmentID;
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", onCreateScreen__15cUITemplate_MAPP9cUIScreenP8cUIState);
#ifdef SKIP_ASM
// The map state is only reset outside the front-end peak-event map, or when the map starts on the peaks.
void cUITemplate_MAP::onCreateScreen(cUIScreen* screen, cUIState* pState)
{
    mpState = pState;
    mpScreen = screen;
    if (mMapStyle == kMAPSTYLE_BE_SELECTPEAKEVENT || mMapStyle == kMAPSTYLE_TRANSPORT || mMapStyle == kMAPSTYLE_EOE_TRANSPORT) {
        cOVStateManager::addPDATemplate();
    }
    if (mMapStyle != kMAPSTYLE_FE_SELECTPEAKEVENT || mMapFEStart == kMAPFESTARTPOINT_PEAK) {
        mMapState = kMAPSTATE_SELECTPEAK;
    }
    setShowInfo(false);
    mTransportPopupActive = false;
    mPopupType = -1;
    mFEAsyncMapFileIndex = SSXApp->GetFEAsyncManager()->GetFreeAsyncFile();
    mMapPicType = 0;
    mpMap = static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32("MapPic")));
    if (mpMap) {
        mpMap->setVisible(false);
    }
    mScreenExiting = false;
    setupPeakUnlock();
    setupEventUnlock();
    setupLayout();
    setupMapPic();
    setupPopup();
    if (static_cast<unsigned int>(mMapStyle) >= 2) {
        setupPeakInfo();
    }
    if (static_cast<unsigned int>(mMapStyle) < 2) {
        mpState->hideObjSafe("femaptab back");
        mpState->hideObjSafe("maptab");
        if (mMapStyle == kMAPSTYLE_FE_SELECTPEAKEVENT) {
            mpState->hideObjSafe("pdaart");
        } else {
            mpState->hideObjSafe("pdatitle");
            mpState->hideObjSafe("pdabuttons");
            mpState->hideObjSafe("locktab1");
            mpState->hideObjSafe("locktab2");
        }
    } else {
        mpState->hideObjSafe("feart");
        mpState->showObjSafe("title_title");
    }
    if (mMapStyle == kMAPSTYLE_EOE_TRANSPORT) {
        mpState->hideObjSafe("pdabtext2");
        mpState->hideObjSafe("pdaps2tri");
        mpState->hideObjSafe("pdaxbb");
        mpState->hideObjSafe("pdangcb");
    }
    mpState->hideObjSafe("PEAKno");
    mpState->hideObjSafe("pdaPEAKno back");
    mpState->hideObjSafe("fePEAKno back");
    mpState->hideObjSafe("SP_GameInfo");
    mpState->hideObjSafe("HelpText");
    mpState->hideObjSafe("peak1outline");
    mpState->hideObjSafe("peak2outline");
    mpState->hideObjSafe("peak3outline   ");
    mpState->hideObjSafe("P1you are here");
    mpState->hideObjSafe("P2you are here");
    mpState->hideObjSafe("P3you are here");
    mpState->hideObjSafe("SP_InfoDataTitle");
}
#endif

INCLUDE_ASM("fe/ovstatemap", onWidgetCreate__15cUITemplate_MAPP8cUIThing);
#ifdef SKIP_ASM
// The peak list runs from the last peak to the first: for a peak event it starts on the first peak (entry 2),
// otherwise on the current location's peak.
void cUITemplate_MAP::onWidgetCreate(cUIThing* pWidget)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (pWidget->getHashName() == GetHashValue32("SP_PeakList")) {
        cUIMenu* menu = static_cast<cUIMenu*>(pWidget);
        if (isSelectPeakEvent()) {
            menu->setSelectedByIndex(2);
        } else {
            menu->setSelectedByIndex(2 - newRace->getLocation()->segmentID);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", onGainTransition__15cUITemplate_MAPb);
#ifdef SKIP_ASM
bool cUITemplate_MAP::onGainTransition(bool bFirstTime)
{
    if (bFirstTime) {
        setupMenuFocus(mMapState);
        setupMenus();
        setupLocationInfo();
        setShowInfo(mShowInfo);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatemap", onGainFocus__15cUITemplate_MAP);
#ifdef SKIP_ASM
void cUITemplate_MAP::onGainFocus()
{
    setupMenuFocus(mMapState);
    cAudioInterface::bxAudio()->EnterMap();
}
#endif

INCLUDE_ASM("fe/ovstatemap", onDestroyScreen__15cUITemplate_MAP);
#ifdef SKIP_ASM
// Unloads the map picture and removes the PDA template that onCreateScreen added for these events.
void cUITemplate_MAP::onDestroyScreen()
{
    SSXApp->GetFEAsyncManager()->UnloadFEAsyncFile(mFEAsyncMapFileIndex);
    if (mMapStyle == kMAPSTYLE_BE_SELECTPEAKEVENT || mMapStyle == kMAPSTYLE_TRANSPORT || mMapStyle == kMAPSTYLE_EOE_TRANSPORT) {
        cOVStateManager::removePDATemplate();
    }
    cAudioInterface::bxAudio()->ExitMap(false);
}
#endif

INCLUDE_ASM("fe/ovstatemap", isMapEventCompleted__15cUITemplate_MAPG12tMapLocation9eBEPeakID);
#ifdef SKIP_ASM
// Game events 4 and 5 count as completed once the peak's event (6-8 or 9-11) is unlocked; the others need a
// medal.
bool cUITemplate_MAP::isMapEventCompleted(tMapLocation currentLoc, eBEPeakID peakID)
{
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBERewardInterface* rewards = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    int character = cBELibrary::getCharacterID(0);
    if (currentLoc.location == kMAX_LOCATIONS) {
        return false;
    }
    if (currentLoc.gameEvent == kGAMEEVENT_RIVALTIME) {
        int gameEvent = kGAMEEVENT_TIME_PEAK1;
        if (peakID == 1) {
            gameEvent = kGAMEEVENT_TIME_PEAK2;
        }
        if (peakID == 2) {
            gameEvent = kGAMEEVENT_TIME_PEAK3;
        }
        return !players->isEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)),
                                       static_cast<eBEGameEvent>(gameEvent));
    }
    if (currentLoc.gameEvent == kGAMEEVENT_RIVALPOINTS) {
        int gameEvent = kGAMEEVENT_POINTS_PEAK1;
        if (peakID == 1) {
            gameEvent = kGAMEEVENT_POINTS_PEAK2;
        }
        if (peakID == 2) {
            gameEvent = kGAMEEVENT_POINTS_PEAK3;
        }
        return !players->isEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)),
                                       static_cast<eBEGameEvent>(gameEvent));
    }
    return rewards->getTrackMedal(0, character, currentLoc.gameEvent, currentLoc.location) != kMEDAL_NONE;
}
#endif

INCLUDE_ASM("fe/ovstatemap", isMapEventLocked__15cUITemplate_MAP12eBEGameEvent9eBEPeakID);
#ifdef SKIP_ASM
bool cUITemplate_MAP::isMapEventLocked(eBEGameEvent gameEvent, eBEPeakID peakID)
{
    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    // nothing is locked on the selection maps
    if (isSelectPeakEvent())
        return false;
    if (gameEvent == kGAMEEVENT_RIVALTIME)
        return player->isRivalEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)), peakID, true);
    if (gameEvent == kGAMEEVENT_RIVALPOINTS)
        return player->isRivalEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)), peakID, false);
    if (gameEvent >= kGAMEEVENT_TIME_PEAK1 && gameEvent <= kGAMEEVENT_POINTS_PEAK3)
        return player->isEventLocked(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)), gameEvent);
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupMenus__15cUITemplate_MAP);
#ifdef SKIP_ASM
// Tags the peak, goal and location menu items with their indices and colours them by what is unlocked, filling in
// the location items' labels.
// One cUIText* for every widget and one setMiscData(index) after the label chain, as in the PSP build.
void cUITemplate_MAP::setupMenus()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cUIText* text;

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Peak3")));
    if (text) {
        text->setMiscData(2);
        setWidgetUnHiliteColor(text, mbPeakUnlocked[2]);
    }
    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Peak2")));
    if (text) {
        text->setMiscData(1);
        setWidgetUnHiliteColor(text, mbPeakUnlocked[1]);
    }
    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Peak1")));
    if (text) {
        text->setMiscData(0);
        setWidgetUnHiliteColor(text, mbPeakUnlocked[0]);
    }
    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Mountain")));
    if (text) {
        text->setMiscData(3);
        setWidgetUnHiliteColor(text, false);
    }

    char name[32];
    for (int i = 0; i < 3; i++) {
        sprintf(name, "Peak%dRaceGoal", i + 1);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->setMiscData(0);
        setWidgetUnHiliteColor(text, mbEventUnlocked[0]);
        sprintf(name, "Peak%dFreestyleGoal", i + 1);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->setMiscData(1);
        setWidgetUnHiliteColor(text, mbEventUnlocked[1]);
        sprintf(name, "Peak%dFreerideGoal", i + 1);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->setMiscData(2);
        setWidgetUnHiliteColor(text, mbEventUnlocked[2]);
        if (isSelectPeakEvent()) {
            text->setStatic(true);
            text->setVisible(false);
        }
        sprintf(name, "Peak%dEarningsGoal", i + 1);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->setMiscData(3);
        setWidgetUnHiliteColor(text, mbEventUnlocked[3]);
        if (isSelectPeakEvent()) {
            text->setStatic(true);
            text->setVisible(false);
        }
    }

    for (int peak = 0; peak < 3; peak++) {
        for (int event = 0; event < 3; event++) {
            int count;
            char format[24];
            if (event == kMAPEVENT_RACE) {
                count = 4;
                strcpy(format, "Peak%dRaceLoc%d");
            } else if (event == kMAPEVENT_FREESTYLE) {
                count = 5;
                strcpy(format, "Peak%dFreestyleLoc%d");
            } else {
                count = 8;
                strcpy(format, "Peak%dFreerideLoc%d");
            }
            for (int index = 0; index < count; index++) {
                tMapLocation location = kPeakRaceLocations[peak][index];
                unsigned short string[200];
                unsigned short stringformat[24];
                if (event == kMAPEVENT_FREESTYLE) {
                    location = kPeakFreestyleLocations[peak][index];
                }
                if (event == kMAPEVENT_FREERIDE) {
                    location = kPeakFreerideLocations[peak][index];
                }
                if (event == kMAPEVENT_RACE || event == kMAPEVENT_FREESTYLE) {
                    mbLocationEventCompleted[peak][event][index] =
                        isMapEventCompleted(location, static_cast<eBEPeakID>(peak));
                }
                sprintf(name, format, peak + 1, index);
                text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
                if (isSelectPeakEvent() && location.disableInSingleEvent) {
                    mbLocationUnlocked[peak][event][index] = false;
                    if (text) {
                        text->setVisible(false);
                        text->setStatic(true);
                    }
                } else {
                    mbLocationUnlocked[peak][event][index] = !isMapEventLocked(
                        static_cast<eBEGameEvent>(location.gameEvent), static_cast<eBEPeakID>(peak));
                }
                // 0x17 marks an empty slot. Retail tests it twice, reloading the location after the call, as a
                // flag (xori/beqz); the plain comparison keeps 0x17 in a register instead.
                bool empty = location.location == kMAX_LOCATIONS;
                if (!empty) {
                    setWidgetUnHiliteColor(text, mbLocationUnlocked[peak][event][index]);
                }
                empty = location.location == kMAX_LOCATIONS;
                if (!empty) {
                    if (location.useLocationAsLabel == true) {
                        text->setAsciiString(race->getLocationName(location.location));
                    } else if (strcmp(location.labelName, "") != 0) {
                        text->setAsciiString(location.labelName);
                    } else if (location.gameEvent == kGAMEEVENT_RIVALTIME) {
                        strcpy(stringformat, "%S");
                        sprintf(string, stringformat, race->getLocationName(location.location));
                        text->setUnicodeString(string);
                    } else {
                        text->setUnicodeString(getPeakEventName(location.gameEvent));
                    }
                    text->setMiscData(index);
                } else if (text) {
                    text->setStatic(true);
                }
            }
        }
    }

    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_Yes")));
    if (text) {
        text->setMiscData(0);
        text->setColour(kMAPCOLOR_REGULAR);
    }
    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_No")));
    if (text) {
        text->setMiscData(1);
        text->setColour(kMAPCOLOR_REGULAR);
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupEventUnlock__15cUITemplate_MAP);
#ifdef SKIP_ASM
void cUITemplate_MAP::setupEventUnlock()
{
    mbEventUnlocked[0] = true;
    mbEventUnlocked[1] = true;
    mbEventUnlocked[3] = false;
    if (isSelectPeakEvent()) {
        mbEventUnlocked[2] = false;
    } else {
        mbEventUnlocked[2] = true;
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupPeakUnlock__15cUITemplate_MAP);
#ifdef SKIP_ASM
// Every peak starts unlocked. In the multiplayer game path a peak is locked only if it is locked for both
// players' characters.
void cUITemplate_MAP::setupPeakUnlock()
{
    cBENewRaceInterface* newRaceInterface =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* newPlayer =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));

    mbPeakUnlocked[0] = true;
    mbPeakUnlocked[1] = true;
    mbPeakUnlocked[2] = true;

    for (int peak = 1; peak < 3; peak++) {
        if (newRaceInterface->getGamePath() == kGAMEPATH_MULTIPLAYER) {
            if (newPlayer->isPeakLocked(0, static_cast<eBECharacters>(newPlayer->getPlayerCharID(0)),
                                        static_cast<eBEPeakID>(peak)) &&
                newPlayer->isPeakLocked(1, static_cast<eBECharacters>(newPlayer->getPlayerCharID(1)),
                                        static_cast<eBEPeakID>(peak))) {
                mbPeakUnlocked[peak] = false;
            }
        } else {
            if (newPlayer->isPeakLocked(0, static_cast<eBEPeakID>(peak))) {
                mbPeakUnlocked[peak] = false;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupScreenExit__15cUITemplate_MAP);
#ifdef SKIP_ASM
void cUITemplate_MAP::setupScreenExit()
{
    mScreenExiting = true;
    mMapTextureSet = false;
    if (mpMap) {
        mpMap->setVisible(false);
    }
}
#endif

INCLUDE_RODATA("fe/ovstatemap", D_004704C8);

INCLUDE_RODATA("fe/ovstatemap", D_004704D8);

INCLUDE_RODATA("fe/ovstatemap", D_004704E8);

INCLUDE_RODATA("fe/ovstatemap", D_004704F8);

INCLUDE_RODATA("fe/ovstatemap", D_00470508);

INCLUDE_RODATA("fe/ovstatemap", D_00470518);

INCLUDE_RODATA("fe/ovstatemap", D_00470528);

INCLUDE_RODATA("fe/ovstatemap", D_00470538);

INCLUDE_RODATA("fe/ovstatemap", D_00470548);

INCLUDE_RODATA("fe/ovstatemap", D_00470558);

INCLUDE_RODATA("fe/ovstatemap", D_00470568);

INCLUDE_RODATA("fe/ovstatemap", D_00470578);

INCLUDE_RODATA("fe/ovstatemap", D_00470588);

INCLUDE_RODATA("fe/ovstatemap", D_00470598);

INCLUDE_RODATA("fe/ovstatemap", D_004705A8);

INCLUDE_RODATA("fe/ovstatemap", D_004705B8);

INCLUDE_RODATA("fe/ovstatemap", D_004705C8);

INCLUDE_RODATA("fe/ovstatemap", D_004705D8);

INCLUDE_RODATA("fe/ovstatemap", D_004705E8);

INCLUDE_RODATA("fe/ovstatemap", D_00470600);

INCLUDE_RODATA("fe/ovstatemap", D_00470610);

INCLUDE_RODATA("fe/ovstatemap", D_00470620);

INCLUDE_RODATA("fe/ovstatemap", D_00470630);

INCLUDE_RODATA("fe/ovstatemap", D_00470648);

INCLUDE_RODATA("fe/ovstatemap", D_00470660);

INCLUDE_RODATA("fe/ovstatemap", D_00470678);

INCLUDE_RODATA("fe/ovstatemap", D_00470688);

INCLUDE_RODATA("fe/ovstatemap", D_004706A0);

INCLUDE_RODATA("fe/ovstatemap", D_004706B8);

INCLUDE_RODATA("fe/ovstatemap", D_004706C8);

INCLUDE_RODATA("fe/ovstatemap", D_004706D8);

INCLUDE_RODATA("fe/ovstatemap", D_004706E8);

INCLUDE_RODATA("fe/ovstatemap", D_00470700);

INCLUDE_RODATA("fe/ovstatemap", D_00470718);

INCLUDE_RODATA("fe/ovstatemap", D_00470730);

INCLUDE_RODATA("fe/ovstatemap", D_00470748);

INCLUDE_RODATA("fe/ovstatemap", D_00470760);

INCLUDE_ASM("fe/ovstatemap", onWidgetEvent__15cUITemplate_MAPP8cUIThingUi);
#ifdef SKIP_ASM
// Whether the game mode is free ride.
static inline bool isFreerideMode(int mode)
{
    return mode == kGAMEMODE_FREERIDE;
}

// 99.71%: only one nop before the backward branch of an unaligned struct-copy loop differs (the EE assembler's
// short-loop padding, see docs/problematic_functions.md). The peak and goal cases end in `return 0`, and case 7's
// goal menu sets its index with an `if` as in the PSP build.
// Widget events: 5 selects, 6 goes back, 7 toggles the info panel, 1 and 2 highlight and unhighlight. Game state
// 0xE is the cGFUserSelectState; game mode 4 and event 12 are the free ride the map returns to (raw PS2 values).
// cBENewRaceInterface::setNextLocationID and cBERules::reset are written out: retail inlines them here although
// both also have out-of-line copies.
int cUITemplate_MAP::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* newPlayer =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    // cUIEngine::getSoundInterface() in the PSP build: the UI's sounds, or a silent default
    cUISoundInterface* sound = &gUISoundNull;
    cUISoundInterface* engineSound = mpState->getEngine()->mpSound;
    if (engineSound) {
        sound = engineSound;
    }
    if (!pWidget) {
        return 0;
    }

    switch (Event) {
    case cUIState::kONNEXT:
        switch (mMapState) {
        case kMAPSTATE_SELECTPEAK:
            if (!mTransportPopupActive) {
                if (pWidget->getMiscData() < 3 && mbPeakUnlocked[pWidget->getMiscData()]) {
                    sound->playSound(6);
                    // The second and third peaks open with a transport to their first track.
                    bool checkFirstTime = false;
                    eBELocationID location = kLOCATION_DBC2;
                    if (pWidget->getMiscData() == 1) {
                        checkFirstTime = true;
                    } else if (pWidget->getMiscData() == 2) {
                        checkFirstTime = true;
                        location = kLOCATION_EBC3;
                    }
                    if (checkFirstTime && newPlayer->isFirstTimeOnTrack(0, location) && !isSelectPeakEvent()) {
                        if (pWidget->getMiscData() == 1) {
                            mSelectedLocation = kPeakFreerideLocations[pWidget->getMiscData()][4];
                        } else {
                            mSelectedLocation = kPeakFreerideLocations[pWidget->getMiscData()][0];
                        }
                        mTransportPopupActive = true;
                        setShowInfo(false);
                        setupPeakInfo();
                        setupMenuFocus(mMapState);
                        setupLayout();
                        setupPopup();
                    } else {
                        mPeak = pWidget->getMiscData();
                        setupMenuFocus(kMAPSTATE_SELECTGOAL);
                        setupLayout();
                        setupMapPic();
                    }
                } else {
                    sound->playSound(4);
                }
            } else {
                sound->playSound(6);
                if (pWidget->getMiscData() == 0) {
                    cBENewRaceInterface* race =
                        static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
                    cGameModeMan* gameModeMan = SSXApp->getGameManager();
                    cBE::setState(0);
                    cBENewRaceInterface::mNextLocation = mSelectedLocation.location;
                    race->setGameMode(kGAMEMODE_FREERIDE);
                    race->setGameEvent(kGAMEEVENT_FREERIDE);
                    race->submit();
                    gameModeMan->initGameMode(kGAMEEVENT_FREERIDE);
                    cGame* game = SSXApp->getGame();
                    if (game->getCurrentState() == 0xE) {
                        cGFUserSelectState* select = static_cast<cGFUserSelectState*>(game->getCurrentStateInstance());
                        select->overlayDone();
                        select->mNextLocation = mSelectedLocation.location;
                    } else {
                        game->setState(0xE, 1, false);
                        SSXApp->getGame()->getCurrentStateInstance()->overlayDone();
                    }
                    cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                    if (mMapStyle == kMAPSTYLE_PAUSE_MAP) {
                        cPauseState::pop();
                    }
                    cAudioInterface::bxAudio()->StopMapMusic();
                    cAudioInterface::bxAudio()->SetMapLocation(mSelectedLocation.location);
                } else {
                    mTransportPopupActive = false;
                    setupMenuFocus(mMapState);
                    setupLayout();
                    setupPopup();
                }
            }
            return 0;
        case kMAPSTATE_SELECTGOAL:
            if (mbEventUnlocked[pWidget->getMiscData()]) {
                sound->playSound(6);
                mSelectedEvent = static_cast<eMapSelectableEvent>(pWidget->getMiscData());
                setupMenuFocus(kMAPSTATE_SELECTLOCATION);
                setupLayout();
                setupMapPic();
            } else {
                sound->playSound(4);
            }
            return 0;
        case kMAPSTATE_SELECTLOCATION:
            if (isSelectPeakEvent() && mbLocationUnlocked[mPeak][mSelectedEvent][pWidget->getMiscData()]) {
                cBENewRaceInterface* race =
                    static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
                sound->playSound(6);
                if (mMapStyle == kMAPSTYLE_BE_SELECTPEAKEVENT) {
                    cBE::setState(0);
                }
                tMapLocation location = getMapLocationInfo(mPeak, pWidget->getMiscData(), mSelectedEvent);
                eBEGameMode gameMode = race->getGameMode();
                race->setLocationID(location.location);
                race->setGameMode(static_cast<eBEGameMode>(location.gameMode));
                race->setGameEvent(static_cast<eBEGameEvent>(location.gameEvent));
                race->submit();
                if (mMapStyle == kMAPSTYLE_BE_SELECTPEAKEVENT) {
                    if (gameMode != race->getGameMode()) {
                        MEM_fill(&cBERules::mRules, 0, sizeof(cBERules::mRules));
                    }
                    SSXApp->getGame()->exit(true);
                }
                setupScreenExit();
                return 1;
            }
            if (mTransportPopupActive) {
                sound->playSound(6);
                if (pWidget->getMiscData() == 0) {
                    if (static_cast<unsigned int>(mSelectedLocation.gameMode - 5) < 2) {
                        cBENewRaceInterface* race =
                            static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
                        cBE::setState(0);
                        race->setGameMode(static_cast<eBEGameMode>(mSelectedLocation.gameMode));
                        race->setGameEvent(static_cast<eBEGameEvent>(mSelectedLocation.gameEvent));
                        race->submit();
                    } else if (!isFreerideMode(newRace->getGameMode())) {
                        cBENewRaceInterface* race =
                            static_cast<cBENewRaceInterface*>(SSXApp->getBE()->getInterface(kInt_Newrace));
                        cBE::setState(0);
                        race->setGameMode(kGAMEMODE_FREERIDE);
                        race->setGameEvent(kGAMEEVENT_FREERIDE);
                        race->submit();
                    }
                    if (static_cast<unsigned int>(mMapStyle - kMAPSTYLE_TRANSPORT) < 2) {
                        if (SSXApp->getGame()->getCurrentState() == 0xE) {
                            cGFUserSelectState* select =
                                static_cast<cGFUserSelectState*>(SSXApp->getGame()->getCurrentStateInstance());
                            select->overlayDone();
                            select->mNextLocation = mSelectedLocation.location;
                            cBENewRaceInterface::mNextLocation = mSelectedLocation.location;
                        }
                        cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                    } else {
                        cBENewRaceInterface::mNextLocation = mSelectedLocation.location;
                        SSXApp->getGame()->setState(0xE, 1, false);
                        cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                        cPauseState::pop();
                        SSXApp->getGame()->getCurrentStateInstance()->overlayDone();
                    }
                    if (static_cast<unsigned int>(mSelectedLocation.gameMode - 5) < 2) {
                        SSXApp->getGameManager()->initGameMode(mSelectedLocation.gameEvent);
                    }
                    setupScreenExit();
                    cAudioInterface::bxAudio()->StopMapMusic();
                    cAudioInterface::bxAudio()->SetMapLocation(mSelectedLocation.location);
                } else {
                    mTransportPopupActive = false;
                    setupMenuFocus(mMapState);
                    setupLayout();
                    setupPopup();
                }
            } else if (mbLocationUnlocked[mPeak][mSelectedEvent][pWidget->getMiscData()]) {
                sound->playSound(6);
                mTransportPopupActive = true;
                setShowInfo(false);
                mSelectedLocation = getMapLocationInfo(mPeak, pWidget->getMiscData(), mSelectedEvent);
                setupMenuFocus(mMapState);
                setupLayout();
                setupPopup();
            } else {
                sound->playSound(4);
            }
            break;
        }
        break;

    case cUIState::kONPREV:
        if (mTransportPopupActive) {
            mTransportPopupActive = false;
            setupMenuFocus(mMapState);
            setupLayout();
            setupPopup();
            break;
        }
        if (mMapStyle == kMAPSTYLE_TRANSPORT && mMapState == kMAPSTATE_SELECTPEAK) {
            cGFUserSelectState* select = static_cast<cGFUserSelectState*>(SSXApp->getGame()->getCurrentStateInstance());
            select->overlayDone();
            select->mNextLocation = newRace->getLocation()->locationID;
            cAudioInterface::bxAudio()->ExitMap(true);
        } else if (mMapState == kMAPSTATE_SELECTGOAL) {
            setupMenuFocus(kMAPSTATE_SELECTPEAK);
            setupLayout();
            setupMapPic();
            break;
        } else if (mMapState == kMAPSTATE_SELECTLOCATION) {
            setupMenuFocus(kMAPSTATE_SELECTGOAL);
            setupLayout();
            break;
        } else if (mMapStyle == kMAPSTYLE_EOE_TRANSPORT) {
            break;
        }
        setupScreenExit();
        return 1;

    case cUIState::kONOPTION:
        if (isSelectPeakEvent()) {
            break;
        }
        if (mTransportPopupActive) {
            break;
        }
        // The mountain entry (index 3) has no info to show.
        if (mMapState == kMAPSTATE_SELECTPEAK) {
            unsigned char index = 0;
            cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("SP_PeakList")));
            if (menu) {
                index = menu->getSelectedIndex();
            }
            if (index != 3) {
                setShowInfo(!mShowInfo);
                sound->playSound(6);
            }
        } else if (mMapState == kMAPSTATE_SELECTGOAL) {
            char name[32];
            sprintf(name, "SPG_Peak%dGoals", mPeak + 1);
            cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            unsigned char index = 0;
            if (menu) {
                index = menu->getSelectedIndex();
            }
            if (index != 3) {
                setShowInfo(!mShowInfo);
                sound->playSound(6);
            }
        } else {
            setShowInfo(!mShowInfo);
            sound->playSound(6);
        }
        setupLayout();
        setupMapPic();
        break;

    case cUIState::kONGAINFOCUS:
        if (mTransportPopupActive) {
            setWidgetHiliteColor(static_cast<cUIText*>(pWidget), true);
            if (pWidget->getMiscData() == 0) {
                mpState->showObjSafe("ConfirmMenu_Yes_x");
                mpState->hideObjSafe("ConfirmMenu_No_x");
                mpState->showObjSafe("ConfirmMenu_Yes_a");
                mpState->hideObjSafe("ConfirmMenu_No_a");
                mpState->showObjSafe("ConfirmMenu_Yes_na");
                mpState->hideObjSafe("ConfirmMenu_No_na");
            } else {
                mpState->showObjSafe("ConfirmMenu_No_x");
                mpState->hideObjSafe("ConfirmMenu_Yes_x");
                mpState->showObjSafe("ConfirmMenu_No_a");
                mpState->hideObjSafe("ConfirmMenu_Yes_a");
                mpState->showObjSafe("ConfirmMenu_No_na");
                mpState->hideObjSafe("ConfirmMenu_Yes_na");
            }
            break;
        }
        switch (mMapState) {
        case kMAPSTATE_SELECTPEAK:
            setWidgetHiliteColor(static_cast<cUIText*>(pWidget), mbPeakUnlocked[pWidget->getMiscData()]);
            break;
        case kMAPSTATE_SELECTGOAL:
            setWidgetHiliteColor(static_cast<cUIText*>(pWidget), mbEventUnlocked[pWidget->getMiscData()]);
            {
                // Moves the highlight bar level with the widget.
                cUIThing* bar = mpScreen->getObjectByHashName(GetHashValue32(D_004A25F8));
                if (bar) {
                    t3Vector pos;
                    t3Vector barPos;
                    pWidget->getPosition(pos);
                    bar->getPosition(barPos);
                    barPos.Vector.Y = pos.Vector.Y + 100.0f;
                    bar->setPosition(barPos);
                }
            }
            break;
        case kMAPSTATE_SELECTLOCATION:
            setWidgetHiliteColor(static_cast<cUIText*>(pWidget),
                                 mbLocationUnlocked[mPeak][mSelectedEvent][pWidget->getMiscData()]);
            {
                cUIThing* bar = mpScreen->getObjectByHashName(GetHashValue32(D_004A2600));
                if (bar) {
                    t3Vector pos;
                    t3Vector barPos;
                    pWidget->getPosition(pos);
                    bar->getPosition(barPos);
                    barPos.Vector.Y = pos.Vector.Y + 100.0f;
                    bar->setPosition(barPos);
                }
            }
            break;
        default:
            pWidget->setColour(kMAPCOLOR_HIGHLIGHTED);
            break;
        }
        break;

    case cUIState::kONLOSEFOCUS:
        if (mTransportPopupActive) {
            setWidgetUnHiliteColor(static_cast<cUIText*>(pWidget), true);
            break;
        }
        switch (mMapState) {
        case kMAPSTATE_SELECTPEAK:
            setWidgetUnHiliteColor(static_cast<cUIText*>(pWidget), mbPeakUnlocked[pWidget->getMiscData()]);
            break;
        case kMAPSTATE_SELECTGOAL:
            setWidgetUnHiliteColor(static_cast<cUIText*>(pWidget), mbEventUnlocked[pWidget->getMiscData()]);
            break;
        case kMAPSTATE_SELECTLOCATION:
            setWidgetUnHiliteColor(static_cast<cUIText*>(pWidget),
                                   mbLocationUnlocked[mPeak][mSelectedEvent][pWidget->getMiscData()]);
            break;
        default:
            pWidget->setColour(kMAPCOLOR_HIGHLIGHTED);
            break;
        }
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/ovstatemap", onWidgetMenu__15cUITemplate_MAPP7cUIMenuUiUi);
#ifdef SKIP_ASM
// 0x101 is cUIState::onWidgetMenu's result.
int cUITemplate_MAP::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    if (Event == cUIMenu::kONNEXT || Event == cUIMenu::kONMISC || Event == cUIMenu::kONOPTION) {
        return cUIThing::kDONOTHING;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/ovstatemap", onInputBegin__15cUITemplate_MAPP8cUIInput);
#ifdef SKIP_ASM
bool cUITemplate_MAP::onInputBegin(cUIInput* pInput)
{
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatemap", onInputAlways__15cUITemplate_MAPP8cUIInput);
#ifdef SKIP_ASM
// Up or down redraws whichever page of the map is showing.
void cUITemplate_MAP::onInputAlways(cUIInput* pInput)
{
    if (pInput->isUp() || pInput->isDown()) {
        if (mMapState == kMAPSTATE_SELECTPEAK) {
            setupPeakInfo();
            setupLayout();
        }
        if (mMapState == kMAPSTATE_SELECTGOAL) {
            setupPeakGoals();
            setupLayout();
        }
        if (mMapState == kMAPSTATE_SELECTLOCATION) {
            setupLocationInfo();
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", onUpdate__15cUITemplate_MAP);
#ifdef SKIP_ASM
// Fades the map picture in with the peak outlines, and shows the "you are here" marker of the current peak.
void cUITemplate_MAP::onUpdate()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (mMapTextureSet) {
        if (mMapPicAlpha < 1.0f) {
            mMapPicAlpha += 0.1f;
        }
        tARGB colour = mpMap->mColour;
        colour[0] = mMapPicAlpha;
        mpMap->setColour(colour);
        mpMap->setVisible(true);
        if (mMapState == kMAPSTATE_SELECTPEAK) {
            mpState->showObjSafe("peak1outline");
            mpState->showObjSafe("peak2outline");
            mpState->showObjSafe("peak3outline   ");
        } else {
            mpState->showObjSafe("Indicators");
        }
    } else {
        mMapPicAlpha = 0.0f;
        mpMap->setVisible(false);
        if (mMapState == kMAPSTATE_SELECTPEAK) {
            mpState->hideObjSafe("peak1outline");
            mpState->hideObjSafe("peak2outline");
            mpState->hideObjSafe("peak3outline   ");
        } else {
            mpState->hideObjSafe("Indicators");
        }
    }

    if (!mScreenExiting) {
        for (int i = 0; i < 3; i++) {
            char name[32];
            sprintf(name, "P%dyou are here", i + 1);
            if (mMapTextureSet && mMapState == kMAPSTATE_SELECTPEAK && i == race->getLocation()->segmentID
                && !mShowInfo && static_cast<unsigned int>(mMapStyle) >= 2) {
                mpState->showObjSafe(name);
            } else {
                mpState->hideObjSafe(name);
            }
        }

        cFEAsyncManager* async = SSXApp->GetFEAsyncManager();
        if (async->GetFileStatus(mFEAsyncMapFileIndex) == 3 && !mMapTextureSet && mpMap) {
            mpMap->setTexture(async->fileList[mFEAsyncMapFileIndex].texID);
            mMapTextureSet = true;
            mMapPicAlpha = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupLayout__15cUITemplate_MAP);
#ifdef SKIP_ASM
// The kind of event list shown on the location page (0 race, 1 freestyle, otherwise freeride). Unnamed static.

// Shows the pieces of the page for the map state: the peak list, a peak's goals or its events, with their
// subtitle, info panels, peak indicators and (outside the earnings page) the PDA tab buttons.
void cUITemplate_MAP::setupLayout()
{
    char indicators[32];
    char goals[32];
    char locationIndicators[32];
    cUIText* subTitle = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SubTitle")));
    switch (mMapState) {
    case kMAPSTATE_SELECTPEAK: {
        subTitle->setUnicodeStringByID(GetHashValue32("kT_240SelectPeak"));
        mpState->showObjSafe("SelectPeak");
        mpState->hideObjSafe("SP_Info");
        mpState->hideObjSafe("SelectPeakGoal");
        mpState->hideObjSafe("SelectEvent");
        if (!mTransportPopupActive) {
            mpState->showObjSafe("Locks");
        }
        mpState->hideObjSafe("Indicators");
        mpState->hideObjSafe("SP_Info");
        int peak = 0;
        cUIMenu* peakList = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("SP_PeakList")));
        if (peakList) {
            peak = peakList->mScrollItemCurrent;
        }
        if (mShowInfo && peak != 3) {
            mpState->showObjSafe("SP_Info");
        }
        if (peak == 3) {
            mpState->hideObjSafe("maptab");
            mpState->hideObjSafe("pdamaptab back");
            mpState->hideObjSafe("pdabtext1");
            mpState->hideObjSafe("pdaps2x");
            mpState->hideObjSafe("pdaxba");
            mpState->hideObjSafe("pdangca");
        } else if (!isSelectPeakEvent()) {
            mpState->showObjSafe("maptab");
            mpState->showObjSafe("pdamaptab back");
            mpState->showObjSafe("pdabtext1");
            mpState->showObjSafe("pdaps2x");
            mpState->showObjSafe("pdaxba");
            mpState->showObjSafe("pdangca");
        }
        break;
    }
    case kMAPSTATE_SELECTGOAL: {
        subTitle->setUnicodeStringByID(GetHashValue32("kT_FESelPeakGoal"));
        mpState->hideObjSafe("SelectPeak");
        mpState->showObjSafe("SelectPeakGoal");
        mpState->hideObjSafe("SelectEvent");
        mpState->hideObjSafe("Locks");
        mpState->showObjSafe("Indicators");
        mpState->hideObjSafe("peak0indicators");
        mpState->hideObjSafe("peak1indicators");
        mpState->hideObjSafe("peak2indicators");
        sprintf(indicators, "peak%dindicators", mPeak);
        mpState->showObjSafe(indicators);
        mpState->hideObjSafe("SPG_RaceFSEvents");
        mpState->hideObjSafe("SPG_FreerideGoals");
        mpState->hideObjSafe("SPG_EarningsGoals");
        mpState->hideObjSafe("SPG_InfoBack");
        sprintf(goals, "SPG_Peak%dGoals", mPeak + 1);
        int goal = 0;
        cUIMenu* goalList = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32(goals)));
        if (goalList) {
            goal = goalList->mScrollItemCurrent;
        }
        if (mShowInfo || goal == 3) {
            mpState->showObjSafe("SPG_InfoBack");
            switch (goal) {
            case 0:
            case 1:
                mpState->showObjSafe("SPG_RaceFSEvents");
                break;
            case 2:
                mpState->showObjSafe("SPG_FreerideGoals");
                break;
            case 3:
                mpState->showObjSafe("SPG_EarningsGoals");
                break;
            }
        }
        if (goal == 3) {
            mpState->hideObjSafe("maptab");
            mpState->hideObjSafe("pdamaptab back");
            mpState->hideObjSafe("pdabtext1");
            mpState->hideObjSafe("pdaps2x");
            mpState->hideObjSafe("pdaxba");
            mpState->hideObjSafe("pdangca");
        } else if (!isSelectPeakEvent()) {
            mpState->showObjSafe("maptab");
            mpState->showObjSafe("pdamaptab back");
            mpState->showObjSafe("pdabtext1");
            mpState->showObjSafe("pdaps2x");
            mpState->showObjSafe("pdaxba");
            mpState->showObjSafe("pdangca");
        }
        break;
    }
    case kMAPSTATE_SELECTLOCATION:
        if (mSelectedEvent == kMAPEVENT_RACE) {
            mpState->hideObjSafe("Locks");
            subTitle->setUnicodeStringByID(GetHashValue32("kT_FESelRaceEvent"));
        } else if (mSelectedEvent == kMAPEVENT_FREESTYLE) {
            mpState->hideObjSafe("Locks");
            subTitle->setUnicodeStringByID(GetHashValue32("kT_FESelFSEvent"));
        } else {
            mpState->hideObjSafe("Locks");
            subTitle->setUnicodeStringByID(GetHashValue32("kT_FESelFREvent"));
        }
        mpState->hideObjSafe("SelectPeak");
        mpState->hideObjSafe("SelectPeakGoal");
        mpState->showObjSafe("SelectEvent");
        mpState->showObjSafe("Indicators");
        mpState->hideObjSafe("peak0indicators");
        mpState->hideObjSafe("peak1indicators");
        mpState->hideObjSafe("peak2indicators");
        sprintf(indicators, "peak%dindicators", mPeak);
        mpState->showObjSafe(indicators);
        mpState->hideObjSafe("SE_Info");
        if (mShowInfo) {
            mpState->showObjSafe("SE_Info");
        }
        setupLocationInfo();
        mpState->hideObjSafe("peak0indicators");
        mpState->hideObjSafe("peak1indicators");
        mpState->hideObjSafe("peak2indicators");
        sprintf(locationIndicators, "peak%dindicators", mPeak);
        mpState->showObjSafe(locationIndicators);
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupMenuFocus__15cUITemplate_MAP9eMapState);
#ifdef SKIP_ASM
// Hides every menu of the map and gives the focus to the one for the new state (the transport popup's
// confirm menu while it is up). it sets kORIENTATION_VERTICAL.
void cUITemplate_MAP::setupMenuFocus(eMapState menu)
{
    setShowInfo(false);
    mMapState = menu;
    cUIThing* peakList = mpScreen->getObjectByHashName(GetHashValue32("SP_PeakList"));
    if (peakList) {
        peakList->setFocus(false);
        peakList->setVisible(false);
    }
    cUIThing* peak1Goals = mpScreen->getObjectByHashName(GetHashValue32("SPG_Peak1Goals"));
    if (peak1Goals) {
        peak1Goals->setFocus(false);
        peak1Goals->setVisible(false);
    }
    cUIThing* peak2Goals = mpScreen->getObjectByHashName(GetHashValue32("SPG_Peak2Goals"));
    if (peak2Goals) {
        peak2Goals->setFocus(false);
        peak2Goals->setVisible(false);
    }
    cUIThing* peak3Goals = mpScreen->getObjectByHashName(GetHashValue32("SPG_Peak3Goals"));
    if (peak3Goals) {
        peak3Goals->setFocus(false);
        peak3Goals->setVisible(false);
    }
    cUIThing* peak1Race = mpScreen->getObjectByHashName(GetHashValue32("Peak1RaceLocations"));
    if (peak1Race) {
        peak1Race->setFocus(false);
        peak1Race->setVisible(false);
    }
    cUIThing* peak1Freestyle = mpScreen->getObjectByHashName(GetHashValue32("Peak1FreestyleLocations"));
    if (peak1Freestyle) {
        peak1Freestyle->setFocus(false);
        peak1Freestyle->setVisible(false);
    }
    cUIThing* peak1Freeride = mpScreen->getObjectByHashName(GetHashValue32("Peak1FreerideLocations"));
    if (peak1Freeride) {
        peak1Freeride->setFocus(false);
        peak1Freeride->setVisible(false);
    }
    cUIThing* peak2Race = mpScreen->getObjectByHashName(GetHashValue32("Peak2RaceLocations"));
    if (peak2Race) {
        peak2Race->setFocus(false);
        peak2Race->setVisible(false);
    }
    cUIThing* peak2Freestyle = mpScreen->getObjectByHashName(GetHashValue32("Peak2FreestyleLocations"));
    if (peak2Freestyle) {
        peak2Freestyle->setFocus(false);
        peak2Freestyle->setVisible(false);
    }
    cUIThing* peak2Freeride = mpScreen->getObjectByHashName(GetHashValue32("Peak2FreerideLocations"));
    if (peak2Freeride) {
        peak2Freeride->setFocus(false);
        peak2Freeride->setVisible(false);
    }
    cUIThing* peak3Race = mpScreen->getObjectByHashName(GetHashValue32("Peak3RaceLocations"));
    if (peak3Race) {
        peak3Race->setFocus(false);
        peak3Race->setVisible(false);
    }
    cUIThing* peak3Freestyle = mpScreen->getObjectByHashName(GetHashValue32("Peak3FreestyleLocations"));
    if (peak3Freestyle) {
        peak3Freestyle->setFocus(false);
        peak3Freestyle->setVisible(false);
    }
    cUIThing* peak3Freeride = mpScreen->getObjectByHashName(GetHashValue32("Peak3FreerideLocations"));
    if (peak3Freeride) {
        peak3Freeride->setFocus(false);
        peak3Freeride->setVisible(false);
    }
    cUIThing* confirmMenu = mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu"));
    if (confirmMenu) {
        confirmMenu->setFocus(false);
        confirmMenu->setVisible(false);
    }
    if (mTransportPopupActive) {
        mpState->hideObjSafe("Locks");
        confirmMenu->setFocus(true);
        confirmMenu->setVisible(true);
        if (!mPopupType) {
            cUIThing* no = mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_No"));
            no->setVisible(true);
            no->setStatic(false);
        } else {
            cUIThing* no = mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_No"));
            no->setVisible(false);
            no->setStatic(true);
        }
        return;
    }
    switch (mMapState) {
    case kMAPSTATE_SELECTPEAK:
        setupPeakInfo();
        if (peakList) {
            peakList->setOrientation(cUIThing::kORIENTATION_VERTICAL);
            peakList->setFocus(true);
            peakList->setVisible(true);
        }
        if (isSelectPeakEvent()) {
            cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title_title")));
            title->setUnicodeStringByID(GetHashValue32("kT_240SelectPeak"));
        }
        break;
    case kMAPSTATE_SELECTGOAL:
        setupPeakGoals();
        if (mPeak == 0 && peak1Goals) {
            peak1Goals->setOrientation(cUIThing::kORIENTATION_VERTICAL);
            peak1Goals->setVisible(true);
            peak1Goals->setFocus(true);
        } else if (mPeak == 1 && peak2Goals) {
            peak2Goals->setOrientation(cUIThing::kORIENTATION_VERTICAL);
            peak2Goals->setVisible(true);
            peak2Goals->setFocus(true);
        } else if (peak3Goals) {
            peak3Goals->setOrientation(cUIThing::kORIENTATION_VERTICAL);
            peak3Goals->setVisible(true);
            peak3Goals->setFocus(true);
        }
        if (isSelectPeakEvent()) {
            cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title_title")));
            title->setUnicodeStringByID(GetHashValue32("kT_FEHelpSelectMode"));
        }
        break;
    case kMAPSTATE_SELECTLOCATION: {
        cUIThing* locations = 0;
        if (mPeak == 0) {
            if (mSelectedEvent == kMAPEVENT_RACE) {
                locations = peak1Race;
            } else if (mSelectedEvent == kMAPEVENT_FREESTYLE) {
                locations = peak1Freestyle;
            } else if (mSelectedEvent == kMAPEVENT_FREERIDE) {
                locations = peak1Freeride;
            }
        } else if (mPeak == 1) {
            if (mSelectedEvent == kMAPEVENT_RACE) {
                locations = peak2Race;
            } else if (mSelectedEvent == kMAPEVENT_FREESTYLE) {
                locations = peak2Freestyle;
            } else if (mSelectedEvent == kMAPEVENT_FREERIDE) {
                locations = peak2Freeride;
            }
        } else if (mPeak == 2) {
            if (mSelectedEvent == kMAPEVENT_RACE) {
                locations = peak3Race;
            } else if (mSelectedEvent == kMAPEVENT_FREESTYLE) {
                locations = peak3Freestyle;
            } else if (mSelectedEvent == kMAPEVENT_FREERIDE) {
                locations = peak3Freeride;
            }
        }
        if (locations) {
            locations->setOrientation(cUIThing::kORIENTATION_VERTICAL);
            locations->setVisible(true);
            locations->setFocus(true);
        }
        if (isSelectPeakEvent()) {
            cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title_title")));
            title->setUnicodeStringByID(GetHashValue32("kT_240SelectEvent"));
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupMapPic__15cUITemplate_MAP);
#ifdef SKIP_ASM
// Loads the picture the map state needs, if it isn't the one loaded.
void cUITemplate_MAP::setupMapPic()
{
    cFEAsyncManager* pFEAsyncManager = SSXApp->GetFEAsyncManager();
    switch (mMapState) {
    case kMAPSTATE_SELECTPEAK:
        if (mMapPicType != 1) {
            pFEAsyncManager->UnloadFEAsyncFile(mFEAsyncMapFileIndex);
            pFEAsyncManager->Load3PeakPic(mFEAsyncMapFileIndex, true);
            mMapPicType = 1;
            mMapTextureSet = false;
        }
        break;
    case kMAPSTATE_SELECTGOAL:
    case kMAPSTATE_SELECTLOCATION:
        if (mMapPicType != mPeak + 2) {
            pFEAsyncManager->UnloadFEAsyncFile(mFEAsyncMapFileIndex);
            pFEAsyncManager->Load1PeakPic(mPeak, mFEAsyncMapFileIndex, true);
            mMapTextureSet = false;
            mMapPicType = mPeak + 2;
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupPopup__15cUITemplate_MAP);
#ifdef SKIP_ASM
// Shows or hides the confirm popup for moving to another area or peak.
void cUITemplate_MAP::setupPopup()
{
    if (mTransportPopupActive) {
        mpState->showObjSafe("ConfirmPopup");
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu")));
        if (menu) {
            menu->setSelectedByIndex(0);
        }
        if (mTransportPopupActive) {
            mpState->hideObjSafe("Popup1");
            mpState->showObjSafe("Popup2");
            mpState->hideObjSafe("maptab");
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("P2_TransportNow")));
            if (!mMapState) {
                if (text) {
                    text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNGoPeakNow"));
                }
            } else {
                if (text) {
                    text->setUnicodeStringByID(GetHashValue32("kT_MAPTransArea"));
                }
            }
        }
        mpState->hideObjSafe("ConfirmMenu_No_x");
        cUIText* yes = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_Yes")));
        cUIText* no = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_No")));
        if (mPopupType == 1) {
            if (yes) {
                yes->setUnicodeStringByID(GetHashValue32("kT_BTNOK"));
            }
            if (no) {
                no->setVisible(false);
                no->setStatic(true);
            }
            mpState->hideObjSafe("ConfirmMenu_No");
        } else {
            if (yes) {
                yes->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
            }
            if (no) {
                no->setVisible(true);
                no->setStatic(false);
            }
            mpState->showObjSafe("ConfirmMenu_No");
        }
    } else {
        mpState->hideObjSafe("ConfirmPopup");
        mpState->showObjSafe("maptab");
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setShowInfo__15cUITemplate_MAPb);
#ifdef SKIP_ASM
// The tab button offers the map while the info is shown, and the info otherwise.
void cUITemplate_MAP::setShowInfo(bool showInfo)
{
    mShowInfo = showInfo;
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("maptab text")));
    if (mShowInfo) {
        text->setUnicodeStringByID(GetHashValue32("kT_BTNShowMap"));
    } else {
        text->setUnicodeStringByID(GetHashValue32("kT_BTNShowInfo"));
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupPeakInfo__15cUITemplate_MAP);
#ifdef SKIP_ASM
// Structural helper (no PSP counterpart): whether a game event is the given one; the reference parameter gives
// retail's copy of the event before each test in setupPeakInfo.
static inline int isGameEventKind(int gameEvent, const int& kind) { return gameEvent == kind; }

// Fills the peak list's info panel: the trophy checks and locks of each peak, then either the selected peak's
// goals or, for the mountain entry, the whole game's progress.
void cUITemplate_MAP::setupPeakInfo()
{
    cBERewardInterface* rewards = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    cBEMissionInterface* missions = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    int character = cBELibrary::getCharacterID(0);
    char name[32];
    char name2[32];

    if (mTransportPopupActive) {
        mpState->hideObjSafe("SP_PeakList Art");
        mpState->hideObjSafe("phl");
        mpState->hideObjSafe("Locks");
    } else {
        mpState->showObjSafe("SP_PeakList Art");
        mpState->showObjSafe("phl");
        mpState->showObjSafe("Locks");
    }
    mpState->hideObjSafe("peaklistcheck0");
    mpState->hideObjSafe("peaklist emptybox0");
    mpState->hideObjSafe("lock0");

    // A peak is checked once all four of its trophies are owned.
    for (int peak = kPEAK_1; peak < 3; peak++) {
        sprintf(name, "peaklist check%d", peak + 1);
        if (rewards->isTrophyOwned(0, character, peak, 0) && rewards->isTrophyOwned(0, character, peak, 1) &&
            rewards->isTrophyOwned(0, character, peak, 2) && rewards->isTrophyOwned(0, character, peak, 3)) {
            mpState->showObjSafe(name);
        } else {
            mpState->hideObjSafe(name);
        }
    }

    if (isSelectPeakEvent()) {
        cUIThing* mountain = mpScreen->getObjectByHashName(GetHashValue32("Mountain"));
        mountain->setStatic(true);
        mountain->setVisible(false);
    }
    mpState->hideObjSafe("PEAKno");
    mpState->hideObjSafe("pdaPEAKno back");
    mpState->hideObjSafe("fePEAKno back");

    for (int peak = kPEAK_1; peak < 3; peak++) {
        sprintf(name, "lock%d", peak + 1);
        sprintf(name2, "peaklist emptybox%d", peak + 1);
        if (mMapState == kMAPSTATE_SELECTPEAK && !mbPeakUnlocked[peak]) {
            mpState->hideObjSafe(name2);
        } else {
            mpState->hideObjSafe(name);
            if (isSelectPeakEvent()) {
                mpState->hideObjSafe(name2);
            }
        }
    }

    cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("HelpText")));
    help->setVisible(false);
    cUIMenu* peakList = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("SP_PeakList")));
    if (!peakList) {
        return;
    }
    cUIThing* selected = peakList->mpSelected;
    if (!selected) {
        return;
    }

    if (selected->getMiscData() < 3) {
        mpState->hideObjSafe("SP_GameInfo");
        eBEPeakID peak = static_cast<eBEPeakID>(selected->getMiscData());
        help->setVisible(true);
        if (mbPeakUnlocked[peak]) {
            if (isSelectPeakEvent()) {
                help->setUnicodeStringByID(GetHashValue32("kT_FEChoosePeakSelMode"));
            } else {
                help->setUnicodeStringByID(GetHashValue32("kT_MAPHELPOnPeak"));
            }
        } else if (peak == kPEAK_2) {
            if (isSelectPeakEvent()) {
                help->setUnicodeStringByID(GetHashValue32("kT_10HELPUnlockPeak2"));
            } else {
                help->setUnicodeStringByID(GetHashValue32("kT_MAPHELPLockedPeak2"));
            }
        } else if (isSelectPeakEvent()) {
            help->setUnicodeStringByID(GetHashValue32("kT_10HELPUnlockPeak3"));
        } else {
            help->setUnicodeStringByID(GetHashValue32("kT_MAPHELPLockedPeak3"));
        }
        if (isSelectPeakEvent()) {
            return;
        }

        int raceCount = 4;
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_InfoLabelTitle")));
        int completed = 0;
        unsigned short string[200];
        unsigned short* format = SSXApp->getFELocale()->getString("kT_CMNPeakNumGoals");
        sprintf(string, format, peak + 1);
        text->setUnicodeString(string);
        if (peak == kPEAK_3) {
            raceCount = 3;
        }
        for (int i = 0; i < raceCount; i++) {
            tMapLocation location = kPeakRaceLocations[peak][i];
            if (rewards->getTrackMedal(0, character, location.gameEvent, location.location) != kMEDAL_NONE) {
                completed++;
            }
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_RaceGoal")));
        char goal[100];
        sprintf(goal, "%d / %d", completed, raceCount);
        text->setAsciiString(goal);
        if (completed >= raceCount) {
            mpState->showObjSafe("SP_Racecheck");
        } else {
            mpState->hideObjSafe("SP_Racecheck");
        }

        int completedFreestyle = 0;
        for (int i = 0; i < 5; i++) {
            tMapLocation location = kPeakFreestyleLocations[peak][i];
            if (rewards->getTrackMedal(0, character, location.gameEvent, location.location) != kMEDAL_NONE) {
                completedFreestyle++;
            }
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_FreestyleGoal")));
        sprintf(goal, "%d / 5", completedFreestyle);
        text->setAsciiString(goal);
        if (completedFreestyle >= 5) {
            mpState->showObjSafe("SP_Freestylecheck");
        } else {
            mpState->hideObjSafe("SP_Freestylecheck");
        }

        // Free ride: the peak's challenges and collectibles.
        int freeride = 0;
        if (missions->getNumberCompletedMissionsOnPeak(peak) >= rewards->getChallengesMedalTarget(peak, kMEDAL_BRONZE)) {
            freeride++;
        }
        if (missions->getCurrentCollectForPeak(0, peak) >= rewards->getCollectibleMedalTarget(peak, kMEDAL_BRONZE)) {
            freeride++;
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_FreerideGoal")));
        sprintf(goal, "%d / 2", freeride);
        text->setAsciiString(goal);
        if (freeride >= 2) {
            mpState->showObjSafe("SP_Freeridecheck");
        } else {
            mpState->hideObjSafe("SP_Freeridecheck");
        }

        unsigned int earned = econ->getTotalMoneyEarned(0);
        int earnings = static_cast<unsigned int>(rewards->getEarningsTarget(peak)) < earned;
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_EarningsGoal")));
        sprintf(goal, "%d / 1", earnings);
        text->setAsciiString(goal);
        if (earnings > 0) {
            mpState->showObjSafe("SP_Earningscheck");
        } else {
            mpState->hideObjSafe("SP_Earningscheck");
        }
    } else {
        // The mountain: the whole game's progress.
        int golds = 0;
        mpState->showObjSafe("SP_GameInfo");
        mpState->hideObjSafe("SP_Info");
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_GameStat1Label")));
        text->setUnicodeStringByID(GetHashValue32("kT_MAPGoldColon"));
        // Gold or silver medals in the races and freestyle events, leaving out the peak events.
        for (int peak = kPEAK_1; peak < 3; peak++) {
            int raceCount = 4;
            if (peak == kPEAK_3) {
                raceCount = 3;
            }
            for (int i = 0; i < raceCount; i++) {
                tMapLocation location = kPeakRaceLocations[peak][i];
                if (!isGameEventKind(location.gameEvent, 4) && !isGameEventKind(location.gameEvent, 6) &&
                    !isGameEventKind(location.gameEvent, 7) && !isGameEventKind(location.gameEvent, 8)) {
                    int medal = rewards->getTrackMedal(0, character, location.gameEvent, location.location);
                    if (medal == kMEDAL_PLATINUM || medal == kMEDAL_GOLD) {
                        golds++;
                    }
                }
            }
            for (int i = 0; i < 5; i++) {
                tMapLocation location = kPeakFreestyleLocations[peak][i];
                if (!isGameEventKind(location.gameEvent, 5) && !isGameEventKind(location.gameEvent, 9) &&
                    !isGameEventKind(location.gameEvent, 10) && !isGameEventKind(location.gameEvent, 11)) {
                    int medal = rewards->getTrackMedal(0, character, location.gameEvent, location.location);
                    if (medal == kMEDAL_PLATINUM || medal == kMEDAL_GOLD) {
                        golds++;
                    }
                }
            }
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_GameStat1")));
        char stat[100];
        sprintf(stat, "%d / 14", golds);
        text->setAsciiString(stat);
        if (golds >= 14) {
            mpState->showObjSafe("SP_GameStat1check");
        } else {
            mpState->hideObjSafe("SP_GameStat1check");
        }

        // The peak events (game events 4-11) at each peak's three peak locations.
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_GameStat2")));
        int peakEvents = 0;
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_RIVALTIME, kLOCATION_ABC1) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_TIME_PEAK1, kLOCATION_ABC1) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_RIVALPOINTS, kLOCATION_ABC1) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_POINTS_PEAK1, kLOCATION_ABC1) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_RIVALTIME, kLOCATION_DBC2) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_TIME_PEAK2, kLOCATION_DBC2) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_RIVALPOINTS, kLOCATION_DBC2) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_POINTS_PEAK2, kLOCATION_DBC2) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_RIVALTIME, kLOCATION_EBC3) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_TIME_PEAK3, kLOCATION_EBC3) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_RIVALPOINTS, kLOCATION_EBC3) != kMEDAL_NONE) {
            peakEvents++;
        }
        if (rewards->getTrackMedal(0, character, kGAMEEVENT_POINTS_PEAK3, kLOCATION_EBC3) != kMEDAL_NONE) {
            peakEvents++;
        }
        sprintf(stat, "%d / 12", peakEvents);
        text->setAsciiString(stat);
        if (peakEvents >= 12) {
            mpState->showObjSafe("SP_GameStat2check");
        } else {
            mpState->hideObjSafe("SP_GameStat2check");
        }
        float goldsDone = golds;
        float peakEventsDone = peakEvents;

        int missionsDone = 0;
        int missionsTotal = 0;
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_GameStat2Label")));
        text->setUnicodeStringByID(GetHashValue32("kT_MAPRivalChalColon"));
        for (int peak = kPEAK_1; peak < 3; peak++) {
            missionsDone += missions->getNumberCompletedMissionsOnPeak(static_cast<eBEPeakID>(peak));
            missionsTotal += missions->getNumberMissionsOnPeak(static_cast<eBEPeakID>(peak));
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_GameStat3")));
        sprintf(stat, "%d / %d", missionsDone, missionsTotal);
        text->setAsciiString(stat);
        if (missionsDone >= missionsTotal) {
            mpState->showObjSafe("SP_GameStat3check");
        } else {
            mpState->hideObjSafe("SP_GameStat3check");
        }

        int collected = 0;
        int collectTotal = 0;
        for (int peak = kPEAK_1; peak < 3; peak++) {
            collected += missions->getCurrentCollectForPeak(0, static_cast<eBEPeakID>(peak));
            collectTotal += missions->getTotalCollectForPeak(static_cast<eBEPeakID>(peak));
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_GameStat4")));
        sprintf(stat, "%d / %d", collected, collectTotal);
        text->setAsciiString(stat);
        if (collected >= collectTotal) {
            mpState->showObjSafe("SP_GameStat4check");
        } else {
            mpState->hideObjSafe("SP_GameStat4check");
        }
        float missionsDoneF = missionsDone;
        float missionsTotalF = missionsTotal;
        float collectedF = collected;
        float collectTotalF = collectTotal;

        int highlights = 0;
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_GameStat5Label")));
        text->setUnicodeStringByID(GetHashValue32("kT_MAPCareerHighColon"));
        for (int i = 0; i < 8; i++) {
            highlights += score->getCurrentHighlightLevel(i);
        }
        sprintf(stat, "%d / 24", highlights);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_GameStat5")))->setAsciiString(stat);
        if (highlights >= 24) {
            mpState->showObjSafe("SP_GameStat5check");
        } else {
            mpState->hideObjSafe("SP_GameStat5check");
        }

        // Each of the five stats is worth 20%; 100% only when everything is done.
        float complete = (goldsDone * (1.0f / 14.0f) + peakEventsDone * (1.0f / 12.0f) +
                          missionsDoneF / missionsTotalF + collectedF / collectTotalF +
                          highlights * (1.0f / 24.0f)) *
                         20.0f;
        int percent = 100;
        if (complete != 100.0f) {
            percent = static_cast<int>(complete);
            if (complete >= 99.0f) {
                percent = 99;
            }
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SP_GameComplete")));
        sprintf(stat, "%d%%", percent);
        text->setAsciiString(stat);
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", getMedalStr__15cUITemplate_MAPi);
#ifdef SKIP_ASM
unsigned short* cUITemplate_MAP::getMedalStr(int medal)
{
    switch (medal) {
    case 0:
    default:
        return SSXApp->FELocale->getString("kT_CMNPlatinum");
    case 1:
        return SSXApp->FELocale->getString("kT_CMNGold");
    case 2:
        return SSXApp->FELocale->getString("kT_CMNSilver");
    case 3:
        return SSXApp->FELocale->getString("kT_CMNBronze");
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupPeakGoals__15cUITemplate_MAP);
#ifdef SKIP_ASM
// Fills the selected peak's goal panel: the trophy checks, then the goals of the chosen group (races, freestyle
// events, challenges and collectibles, or earnings) with their medals and counts. The challenge and collectible
// targets go from the best tier down, kMEDAL_PLATINUM to kMEDAL_BRONZE.
void cUITemplate_MAP::setupPeakGoals()
{
    unsigned short string[200];
    char name[32];
    cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("HelpText")));
    if (isSelectPeakEvent()) {
        mpState->hideObjSafe("peakgoal emptybox3");
        mpState->hideObjSafe("peakgoal emptybox2");
        mpState->hideObjSafe("peakgoal emptybox1");
        mpState->hideObjSafe("peakgoal emptybox0");
    }
    mpState->showObjSafe("PEAKno");
    if (mMapStyle == kMAPSTYLE_FE_SELECTPEAKEVENT) {
        mpState->showObjSafe("fePEAKno back");
    } else {
        mpState->showObjSafe("pdaPEAKno back");
    }
    cUIText* peakName = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("PEAKno")));
    if (mPeak == kPEAK_1) {
        peakName->setUnicodeStringByID(GetHashValue32("kT_Peak1name"));
    } else if (mPeak == kPEAK_2) {
        peakName->setUnicodeStringByID(GetHashValue32("kT_Peak2name"));
    } else {
        peakName->setUnicodeStringByID(GetHashValue32("kT_Peak3name"));
    }
    cUIText* text;
    unsigned char group = 0;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBERewardInterface* rewards = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    cBEMissionInterface* missions = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    int character = cBELibrary::getCharacterID(0);
    sprintf(name, "SPG_Peak%dGoals", mPeak + 1);
    cUIMenu* goals = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
    if (goals) {
        group = goals->getScrollIndex();
    }
    if (mMapState == kMAPSTATE_SELECTGOAL) {
        char path[24];
        if (group == kMAPEVENT_RACE) {
            sprintf(path, "peak%dracegroup", mPeak + 1);
            showEventPath(path);
        } else if (group == kMAPEVENT_FREESTYLE) {
            sprintf(path, "peak%dfsgroup", mPeak + 1);
            showEventPath(path);
        } else {
            sprintf(path, "peak%dfreeridegroup", mPeak + 1);
            showEventPath(path);
        }
    }
    mpState->hideObjSafe("peakgoal check3");
    mpState->hideObjSafe("peakgoal check2");
    mpState->hideObjSafe("peakgoal check1");
    mpState->hideObjSafe("peakgoal check0");
    if (isSelectPeakEvent()) {
        help->setUnicodeStringByID(GetHashValue32("kT_FEChooseModeSelEvent"));
        return;
    }
    if (rewards->isTrophyOwned(0, character, mPeak, 0)) {
        mpState->showObjSafe("peakgoal check3");
    }
    if (rewards->isTrophyOwned(0, character, mPeak, 1)) {
        mpState->showObjSafe("peakgoal check2");
    }
    if (rewards->isTrophyOwned(0, character, mPeak, 2)) {
        mpState->showObjSafe("peakgoal check1");
    }
    if (rewards->isTrophyOwned(0, character, mPeak, 3)) {
        mpState->showObjSafe("peakgoal check0");
    }
    switch (group) {
    case kMAPEVENT_RACE: {
        int count = 4;
        help->setUnicodeStringByID(GetHashValue32("kT_CMNHELPGetMdlRaceRival"));
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_EventGoalTitle")));
        sprintf(string, SSXApp->getFELocale()->getString("kT_CMNPeakNumRaceGoal"), mPeak + 1);
        text->setUnicodeString(string);
        mpState->hideObjSafe("SPG_Event4check");
        mpState->hideObjSafe("SPG_Event4box");
        mpState->hideObjSafe("SPG_Event4");
        mpState->hideObjSafe("SPG_Event4back");
        if (mPeak == kPEAK_3) {
            count = 3;
            mpState->hideObjSafe("SPG_Event3check");
            mpState->hideObjSafe("SPG_Event3box");
            mpState->hideObjSafe("SPG_Event3");
            mpState->hideObjSafe("SPG_Event3back");
        }
        int completed = 0;
        for (int i = 0; i < count; i++) {
            char check[24];
            unsigned short event[50];
            unsigned short medal[50];
            tMapLocation location = kPeakRaceLocations[mPeak][i];
            if (location.useLocationAsLabel) {
                sprintf(event, race->getLocationName(location.location));
            } else if (strcmp(location.labelName, "")) {
                strcpy(event, location.labelName);
            } else if (location.gameEvent == kGAMEEVENT_RIVALTIME) {
                unsigned short format[20];
                strcpy(format, "%S %s");
                // getStringByHash directly, as setupLocationInfo does: with the getString inline, loop.c hoists
                // its name out of this loop (98.52%).
                sprintf(event, format, race->getLocationName(location.location),
                        SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnRaceCaps")));
            } else {
                strcpy(event, getPeakEventName(location.gameEvent));
            }
            sprintf(check, "SPG_Event%dcheck", i);
            char box[24];
            sprintf(box, "SPG_Event%dbox", i);
            mpState->showObjSafe(box);
            char back[24];
            sprintf(back, "SPG_Event%dback", i);
            mpState->showObjSafe(back);
            strcpy(medal, "");
            int medalLevel = rewards->getTrackMedal(0, character, location.gameEvent, location.location);
            if (medalLevel != kMEDAL_NONE) {
                unsigned short format[8];
                completed++;
                strcpy(format, "[%s]");
                sprintf(medal, format, getMedalStr(medalLevel));
                mpState->showObjSafe(check);
            } else {
                mpState->hideObjSafe(check);
            }
            char label[24];
            sprintf(label, "SPG_Event%d", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(label)));
            unsigned short format[8];
            strcpy(format, "%s %s");
            sprintf(string, format, event, medal);
            text->setUnicodeString(string);
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_EventGoalComp")));
        sprintf(string, SSXApp->getFELocale()->getString("kT_CMNNumComplete"), completed, count);
        text->setUnicodeString(string);
        break;
    }
    case kMAPEVENT_FREESTYLE: {
        int completed = 0;
        help->setUnicodeStringByID(GetHashValue32("kT_CMNHELPGetMdlFSRival"));
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_EventGoalTitle")));
        sprintf(string, SSXApp->getFELocale()->getString("kT_CMNPeakNumFreestyleGoal"), mPeak + 1);
        text->setUnicodeString(string);
        for (int i = 0; i < 5; i++) {
            unsigned short event[50];
            unsigned short medal[50];
            tMapLocation location = kPeakFreestyleLocations[mPeak][i];
            if (location.useLocationAsLabel) {
                sprintf(event, race->getLocationName(location.location));
            } else if (strcmp(location.labelName, "")) {
                strcpy(event, location.labelName);
            } else if (location.gameEvent == kGAMEEVENT_RIVALPOINTS) {
                unsigned short format[20];
                strcpy(format, "%S Jam");
                sprintf(event, format, race->getLocationName(location.location));
            } else {
                strcpy(event, getPeakEventName(location.gameEvent));
            }
            char check[24];
            sprintf(check, "SPG_Event%dcheck", i);
            char box[24];
            sprintf(box, "SPG_Event%dbox", i);
            mpState->showObjSafe(box);
            char back[24];
            sprintf(back, "SPG_Event%dback", i);
            mpState->showObjSafe(back);
            strcpy(medal, "");
            int medalLevel = rewards->getTrackMedal(0, character, location.gameEvent, location.location);
            char medalFormat[16];
            if (medalLevel != kMEDAL_NONE) {
                strcpy(medalFormat, "[%s]");
                completed++;
                sprintf(medal, medalFormat, getMedalStr(medalLevel));
                mpState->showObjSafe(check);
            } else {
                mpState->hideObjSafe(check);
            }
            char label[24];
            sprintf(label, "SPG_Event%d", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(label)));
            char format[16];
            strcpy(format, "%s %s");
            sprintf(string, format, event, medal);
            text->setUnicodeString(string);
            text->setVisible(true);
            char checkbox[24];
            sprintf(checkbox, "SPG_Event%dCheckbox", i);
            mpState->showObjSafe(checkbox);
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_EventGoalComp")));
        sprintf(string, SSXApp->getFELocale()->getString("kT_CMNNumComplete"), completed, 5);
        text->setUnicodeString(string);
        break;
    }
    case kMAPEVENT_FREERIDE: {
        int completed = 0;
        int reached = 0;
        help->setUnicodeStringByID(GetHashValue32("kT_CMNHELPGetMdlChallColl"));
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_FreerideTitle")));
        sprintf(string, SSXApp->getFELocale()->getString("kT_CMNPeakFRGoals"), mPeak + 1);
        text->setUnicodeString(string);
        int current = missions->getNumberCompletedMissionsOnPeak(static_cast<eBEPeakID>(mPeak));
        int total = missions->getNumberMissionsOnPeak(static_cast<eBEPeakID>(mPeak));
        sprintf(string, SSXApp->getFELocale()->getString("kT_CMNChalCompNum"), current, total);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_ChallengesLabel")))
            ->setUnicodeString(string);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_ChallengesCurrent")));
        if (current >= rewards->getChallengesMedalTarget(mPeak, kMEDAL_PLATINUM)) {
            text->setVisible(false);
            reached = 1;
        } else if (current >= rewards->getChallengesMedalTarget(mPeak, kMEDAL_GOLD)) {
            reached = 1;
            sprintf(string, SSXApp->getFELocale()->getString("kT_CMNPlatinumAt"),
                    rewards->getChallengesMedalTarget(mPeak, kMEDAL_PLATINUM));
            text->setUnicodeString(string);
        } else if (current >= rewards->getChallengesMedalTarget(mPeak, kMEDAL_SILVER)) {
            reached = 1;
            sprintf(string, SSXApp->getFELocale()->getString("kT_CMNGoldAt"),
                    rewards->getChallengesMedalTarget(mPeak, kMEDAL_GOLD));
            text->setUnicodeString(string);
        } else if (current >= rewards->getChallengesMedalTarget(mPeak, kMEDAL_BRONZE)) {
            reached = 1;
            sprintf(string, SSXApp->getFELocale()->getString("kT_CMNSilverAt"),
                    rewards->getChallengesMedalTarget(mPeak, kMEDAL_SILVER));
            text->setUnicodeString(string);
        } else {
            sprintf(string, SSXApp->getFELocale()->getString("kT_CMNBronzeAt"),
                    rewards->getChallengesMedalTarget(mPeak, kMEDAL_BRONZE));
            text->setUnicodeString(string);
        }
        if (reached) {
            mpState->showObjSafe("SPG_Challengescheck");
            completed++;
        } else {
            mpState->hideObjSafe("SPG_Challengescheck");
        }
        reached = 0;
        current = missions->getCurrentCollectForPeak(0, static_cast<eBEPeakID>(mPeak));
        total = missions->getTotalCollectForPeak(static_cast<eBEPeakID>(mPeak));
        sprintf(string, SSXApp->getFELocale()->getString("kT_CMNColllectNum"), current, total);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_CollectablesLabel")))
            ->setUnicodeString(string);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_CollectablesCurrent")));
        if (current >= rewards->getCollectibleMedalTarget(mPeak, kMEDAL_PLATINUM)) {
            text->setVisible(false);
            reached = 1;
        } else if (current >= rewards->getCollectibleMedalTarget(mPeak, kMEDAL_GOLD)) {
            reached = 1;
            sprintf(string, SSXApp->getFELocale()->getString("kT_CMNPlatinumAt"),
                    rewards->getCollectibleMedalTarget(mPeak, kMEDAL_PLATINUM));
            text->setUnicodeString(string);
        } else if (current >= rewards->getCollectibleMedalTarget(mPeak, kMEDAL_SILVER)) {
            reached = 1;
            sprintf(string, SSXApp->getFELocale()->getString("kT_CMNGoldAt"),
                    rewards->getCollectibleMedalTarget(mPeak, kMEDAL_GOLD));
            text->setUnicodeString(string);
        } else if (current >= rewards->getCollectibleMedalTarget(mPeak, kMEDAL_BRONZE)) {
            reached = 1;
            sprintf(string, SSXApp->getFELocale()->getString("kT_CMNSilverAt"),
                    rewards->getCollectibleMedalTarget(mPeak, kMEDAL_SILVER));
            text->setUnicodeString(string);
        } else {
            sprintf(string, SSXApp->getFELocale()->getString("kT_CMNBronzeAt"),
                    rewards->getCollectibleMedalTarget(mPeak, kMEDAL_BRONZE));
            text->setUnicodeString(string);
        }
        if (reached) {
            mpState->showObjSafe("SPG_Collectablescheck");
            completed++;
        } else {
            mpState->hideObjSafe("SPG_Collectablescheck");
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_FreerideComp")));
        sprintf(string, SSXApp->getFELocale()->getString("kT_CMNNumComplete"), completed, 2);
        text->setUnicodeString(string);
        break;
    }
    case kMAPEVENT_EARNINGS: {
        unsigned short amount[16];
        help->setUnicodeStringByID(GetHashValue32("kT_CMNHELPEarnCashEvChalColl"));
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_EarningsTitle")));
        sprintf(string, SSXApp->getFELocale()->getString("kT_CMNPeakEarnGoal"), mPeak + 1);
        text->setUnicodeString(string);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_EarningsGoal")));
        int target = rewards->getEarningsTarget(mPeak);
        unsigned short* format = SSXApp->getFELocale()->getString("kT_CMNEarnNum");
        strcpy(amount, getDollarString(target));
        sprintf(string, format, amount);
        text->setUnicodeString(string);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_Earnings")));
        int earned = econ->getTotalMoneyEarned(0);
        format = SSXApp->getFELocale()->getString("kT_CMNYouEarnedNum");
        strcpy(amount, getDollarString(earned));
        sprintf(string, format, amount);
        text->setUnicodeString(string);
        int done;
        if (target > earned) {
            done = 0;
        } else {
            done = 1;
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SPG_EarningsComp")));
        sprintf(string, SSXApp->getFELocale()->getString("kT_CMNNumComplete"), done, 1);
        text->setUnicodeString(string);
        if (done > 0) {
            mpState->showObjSafe("SPG_Earningscheck");
        } else {
            mpState->hideObjSafe("SPG_Earningscheck");
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", showEventPath__15cUITemplate_MAPPc);
#ifdef SKIP_ASM
void cUITemplate_MAP::showEventPath(char* pathName)
{
    tARGB col0(1.0f, 0.8901961445808411f, 0.16470588743686676f, 0.03529411926865578f);
    tARGB col1(1.0f, 0.8705883026123047f, 0.5176470875740051f, 0.13333334028720856f);
    const char* namesA[6] = { "abc1path", "ass1path", "ara1path", "aba1path", "bra0path", "bhp1path" };
    const char* namesB[6] = { "cra3path", "cba2path", "chp2path", "dbc2path", "dss2path", "dra4path" };
    const char* namesC[5] = { "ebc3path", "era5path", "eba3path", "ehp3path", "ess3path" };
    const char* peak1Race[3] = { "abc1path", "ara1path", "bra0path" };
    const char* peak1Freestyle[2] = { "abc1path", "ass1path" };
    const char* peak2Race[2] = { "dbc2path", "dra4path" };
    const char* peak2Freestyle[2] = { "dbc2path", "dss2path" };
    const char* peak3Race[2] = { "ebc3path", "era5path" };
    const char* peak3Freestyle[2] = { "ebc3path", "ess3path" };
    cUIThing* obj;

    if (mpScreen->getObjectByHashName(GetHashValue32(pathName)) || strcmp(pathName, "") == 0) {
        switch (mPeak) {
        case 0:
            for (int i = 0; i < 6; i++) {
                obj = mpScreen->getObjectByHashName(GetHashValue32(namesA[i]));
                if (obj) {
                    if (strcmp(namesA[i], pathName) == 0) {
                        obj->setColour(col0);
                    } else {
                        obj->setColour(col1);
                    }
                }
            }
            break;
        case 1:
            for (int i = 0; i < 6; i++) {
                obj = mpScreen->getObjectByHashName(GetHashValue32(namesB[i]));
                if (obj) {
                    if (strcmp(namesB[i], pathName) == 0) {
                        obj->setColour(col0);
                    } else {
                        obj->setColour(col1);
                    }
                }
            }
            break;
        case 2:
            for (int i = 0; i < 5; i++) {
                obj = mpScreen->getObjectByHashName(GetHashValue32(namesC[i]));
                if (obj) {
                    if (strcmp(namesC[i], pathName) == 0) {
                        obj->setColour(col0);
                    } else {
                        obj->setColour(col1);
                    }
                }
            }
            break;
        }
    } else if (strcmp(pathName, "peak1racepath") == 0) {
        for (int i = 0; i < 6; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesA[i]));
            if (obj) {
                obj->setColour(col1);
                for (int j = 0; j < 3; j++) {
                    if (strcmp(namesA[i], peak1Race[j]) == 0) {
                        obj->setColour(col0);
                    }
                }
            }
        }
    } else if (strcmp(pathName, "peak1fspath") == 0) {
        for (int i = 0; i < 6; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesA[i]));
            if (obj) {
                obj->setColour(col1);
                for (int j = 0; j < 2; j++) {
                    if (strcmp(namesA[i], peak1Freestyle[j]) == 0) {
                        obj->setColour(col0);
                    }
                }
            }
        }
    } else if (strcmp(pathName, "peak2racepath") == 0) {
        for (int i = 0; i < 6; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesB[i]));
            if (obj) {
                obj->setColour(col1);
                for (int j = 0; j < 2; j++) {
                    if (strcmp(namesB[i], peak2Race[j]) == 0) {
                        obj->setColour(col0);
                    }
                }
            }
        }
    } else if (strcmp(pathName, "peak2fspath") == 0) {
        for (int i = 0; i < 6; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesB[i]));
            if (obj) {
                obj->setColour(col1);
                for (int j = 0; j < 2; j++) {
                    if (strcmp(namesB[i], peak2Freestyle[j]) == 0) {
                        obj->setColour(col0);
                    }
                }
            }
        }
    } else if (strcmp(pathName, "peak3racepath") == 0) {
        for (int i = 0; i < 5; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesC[i]));
            if (obj) {
                obj->setColour(col1);
                for (int j = 0; j < 2; j++) {
                    if (strcmp(namesC[i], peak3Race[j]) == 0) {
                        obj->setColour(col0);
                    }
                }
            }
        }
    } else if (strcmp(pathName, "peak3fspath") == 0) {
        for (int i = 0; i < 5; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesC[i]));
            if (obj) {
                obj->setColour(col1);
                for (int j = 0; j < 2; j++) {
                    if (strcmp(namesC[i], peak3Freestyle[j]) == 0) {
                        obj->setColour(col0);
                    }
                }
            }
        }
    } else if (strcmp(pathName, "peak1racegroup") == 0) {
        for (int i = 0; i < 6; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesA[i]));
            if (obj) {
                obj->setColour(col1);
            }
        }
        for (int i = 0; i < 3; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(kPeakRaceLocations[0][i].pathName));
            if (obj) {
                obj->setColour(col0);
            }
        }
    } else if (strcmp(pathName, "peak1fsgroup") == 0) {
        for (int i = 0; i < 6; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesA[i]));
            if (obj) {
                obj->setColour(col1);
            }
        }
        for (int i = 0; i < 4; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(kPeakFreestyleLocations[0][i].pathName));
            if (obj) {
                obj->setColour(col0);
            }
        }
    } else if (strcmp(pathName, "peak1freeridegroup") == 0) {
        for (int i = 0; i < 6; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesA[i]));
            if (obj) {
                obj->setColour(col0);
            }
        }
    } else if (strcmp(pathName, "peak2racegroup") == 0) {
        for (int i = 0; i < 6; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesB[i]));
            if (obj) {
                obj->setColour(col1);
            }
        }
        for (int i = 0; i < 3; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(kPeakRaceLocations[1][i].pathName));
            if (obj) {
                obj->setColour(col0);
            }
        }
    } else if (strcmp(pathName, "peak2fsgroup") == 0) {
        for (int i = 0; i < 6; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesB[i]));
            if (obj) {
                obj->setColour(col1);
            }
        }
        for (int i = 0; i < 4; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(kPeakFreestyleLocations[1][i].pathName));
            if (obj) {
                obj->setColour(col0);
            }
        }
    } else if (strcmp(pathName, "peak2freeridegroup") == 0) {
        for (int i = 0; i < 6; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesB[i]));
            if (obj) {
                obj->setColour(col0);
            }
        }
    } else if (strcmp(pathName, "peak3racegroup") == 0) {
        for (int i = 0; i < 5; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesC[i]));
            if (obj) {
                obj->setColour(col1);
            }
        }
        for (int i = 0; i < 2; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(kPeakRaceLocations[2][i].pathName));
            if (obj) {
                obj->setColour(col0);
            }
        }
    } else if (strcmp(pathName, "peak3fsgroup") == 0) {
        for (int i = 0; i < 5; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesC[i]));
            if (obj) {
                obj->setColour(col1);
            }
        }
        for (int i = 0; i < 4; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(kPeakFreestyleLocations[2][i].pathName));
            if (obj) {
                obj->setColour(col0);
            }
        }
    } else if (strcmp(pathName, "peak3freeridegroup") == 0) {
        for (int i = 0; i < 5; i++) {
            obj = mpScreen->getObjectByHashName(GetHashValue32(namesC[i]));
            if (obj) {
                obj->setColour(col0);
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/ovstatemap", D_004707A0);

INCLUDE_RODATA("fe/ovstatemap", D_004707B0);

INCLUDE_RODATA("fe/ovstatemap", D_004707C0);

INCLUDE_RODATA("fe/ovstatemap", D_004707D8);

INCLUDE_RODATA("fe/ovstatemap", D_004707E8);

INCLUDE_RODATA("fe/ovstatemap", D_004707F8);

INCLUDE_RODATA("fe/ovstatemap", D_00470808);

INCLUDE_RODATA("fe/ovstatemap", D_00470818);

INCLUDE_RODATA("fe/ovstatemap", D_00470828);

INCLUDE_RODATA("fe/ovstatemap", D_00470840);

INCLUDE_RODATA("fe/ovstatemap", D_00470850);

INCLUDE_RODATA("fe/ovstatemap", D_00470860);

INCLUDE_RODATA("fe/ovstatemap", D_00470870);

INCLUDE_RODATA("fe/ovstatemap", D_00470888);

INCLUDE_RODATA("fe/ovstatemap", D_004708A0);

INCLUDE_RODATA("fe/ovstatemap", D_004708B8);

INCLUDE_RODATA("fe/ovstatemap", D_004708D0);

INCLUDE_RODATA("fe/ovstatemap", D_004708E0);

INCLUDE_RODATA("fe/ovstatemap", D_004708F8);

INCLUDE_RODATA("fe/ovstatemap", D_00470908);

INCLUDE_RODATA("fe/ovstatemap", D_00470918);

INCLUDE_RODATA("fe/ovstatemap", D_00470928);

INCLUDE_RODATA("fe/ovstatemap", D_00470938);

INCLUDE_RODATA("fe/ovstatemap", D_00470948);

INCLUDE_RODATA("fe/ovstatemap", D_00470960);

INCLUDE_RODATA("fe/ovstatemap", D_00470978);

INCLUDE_RODATA("fe/ovstatemap", D_00470990);

INCLUDE_RODATA("fe/ovstatemap", D_004709A8);

INCLUDE_RODATA("fe/ovstatemap", D_004709C0);

INCLUDE_RODATA("fe/ovstatemap", D_004709D8);

INCLUDE_RODATA("fe/ovstatemap", D_004709F0);

INCLUDE_RODATA("fe/ovstatemap", D_00470A08);

INCLUDE_RODATA("fe/ovstatemap", D_00470A20);

INCLUDE_RODATA("fe/ovstatemap", D_00470A30);

INCLUDE_RODATA("fe/ovstatemap", D_00470A48);

INCLUDE_RODATA("fe/ovstatemap", D_00470A60);

INCLUDE_RODATA("fe/ovstatemap", D_00470A70);

INCLUDE_RODATA("fe/ovstatemap", D_00470A80);

INCLUDE_RODATA("fe/ovstatemap", D_00470A98);

INCLUDE_RODATA("fe/ovstatemap", D_00470AA8);

INCLUDE_RODATA("fe/ovstatemap", D_00470AB8);

INCLUDE_RODATA("fe/ovstatemap", D_00470AC8);

INCLUDE_RODATA("fe/ovstatemap", D_00470AD8);

INCLUDE_RODATA("fe/ovstatemap", D_00470AE8);

INCLUDE_RODATA("fe/ovstatemap", D_00470AF8);

INCLUDE_RODATA("fe/ovstatemap", D_00470B08);

INCLUDE_RODATA("fe/ovstatemap", D_00470B20);

INCLUDE_RODATA("fe/ovstatemap", D_00470B38);

INCLUDE_RODATA("fe/ovstatemap", D_00470B50);

INCLUDE_RODATA("fe/ovstatemap", D_00470B68);

INCLUDE_RODATA("fe/ovstatemap", D_00470B80);

INCLUDE_RODATA("fe/ovstatemap", D_00470B98);

INCLUDE_RODATA("fe/ovstatemap", D_00470BB0);

INCLUDE_RODATA("fe/ovstatemap", D_00470BC8);

INCLUDE_RODATA("fe/ovstatemap", D_00470BE0);

INCLUDE_RODATA("fe/ovstatemap", D_00470BF8);

INCLUDE_RODATA("fe/ovstatemap", D_00470C10);

INCLUDE_RODATA("fe/ovstatemap", D_00470C20);

INCLUDE_RODATA("fe/ovstatemap", D_00470C30);

INCLUDE_RODATA("fe/ovstatemap", D_00470C48);

INCLUDE_RODATA("fe/ovstatemap", D_00470C60);

INCLUDE_RODATA("fe/ovstatemap", D_00470C70);

INCLUDE_RODATA("fe/ovstatemap", D_00470C88);

INCLUDE_RODATA("fe/ovstatemap", D_00470C98);

INCLUDE_RODATA("fe/ovstatemap", D_00470CB0);

INCLUDE_RODATA("fe/ovstatemap", D_00470CC8);

INCLUDE_RODATA("fe/ovstatemap", D_00470CD8);

INCLUDE_RODATA("fe/ovstatemap", D_00470CE8);

INCLUDE_RODATA("fe/ovstatemap", D_00470D00);

INCLUDE_RODATA("fe/ovstatemap", D_00470D10);

INCLUDE_RODATA("fe/ovstatemap", D_00470D28);

INCLUDE_RODATA("fe/ovstatemap", D_00470D40);

INCLUDE_RODATA("fe/ovstatemap", D_00470D58);

INCLUDE_RODATA("fe/ovstatemap", D_00470D68);

INCLUDE_RODATA("fe/ovstatemap", D_00470D80);

INCLUDE_RODATA("fe/ovstatemap", D_00470D90);

INCLUDE_RODATA("fe/ovstatemap", D_00470DA8);

INCLUDE_RODATA("fe/ovstatemap", D_00470DC0);

INCLUDE_RODATA("fe/ovstatemap", D_00470DD8);

INCLUDE_RODATA("fe/ovstatemap", D_00470DE8);

INCLUDE_RODATA("fe/ovstatemap", D_00470E00);

INCLUDE_RODATA("fe/ovstatemap", D_00470E10);

INCLUDE_RODATA("fe/ovstatemap", D_00470E20);

INCLUDE_RODATA("fe/ovstatemap", D_00470E30);

INCLUDE_RODATA("fe/ovstatemap", D_00470E40);

INCLUDE_RODATA("fe/ovstatemap", D_00470E50);

INCLUDE_RODATA("fe/ovstatemap", D_00470E68);

INCLUDE_RODATA("fe/ovstatemap", D_00470E80);

INCLUDE_RODATA("fe/ovstatemap", D_00470E98);

INCLUDE_RODATA("fe/ovstatemap", D_00470EB0);

INCLUDE_RODATA("fe/ovstatemap", D_00470EC0);

INCLUDE_RODATA("fe/ovstatemap", D_00470ED0);

INCLUDE_RODATA("fe/ovstatemap", D_00470EE0);

INCLUDE_RODATA("fe/ovstatemap", D_00470EF0);

INCLUDE_RODATA("fe/ovstatemap", D_00470F00);

INCLUDE_RODATA("fe/ovstatemap", D_00470F18);

INCLUDE_RODATA("fe/ovstatemap", D_00470F28);

INCLUDE_RODATA("fe/ovstatemap", D_00470F38);

INCLUDE_RODATA("fe/ovstatemap", D_00470F48);

INCLUDE_RODATA("fe/ovstatemap", D_00470F58);

INCLUDE_RODATA("fe/ovstatemap", D_00470F70);

INCLUDE_RODATA("fe/ovstatemap", D_00470F90);

INCLUDE_RODATA("fe/ovstatemap", D_00470FA8);

INCLUDE_RODATA("fe/ovstatemap", D_00470FC0);

INCLUDE_RODATA("fe/ovstatemap", D_00470FD0);

INCLUDE_RODATA("fe/ovstatemap", D_00470FE0);

INCLUDE_RODATA("fe/ovstatemap", D_00470FF0);

INCLUDE_RODATA("fe/ovstatemap", D_00471000);

INCLUDE_RODATA("fe/ovstatemap", D_00471010);

INCLUDE_RODATA("fe/ovstatemap", D_00471020);

INCLUDE_RODATA("fe/ovstatemap", D_00471030);

INCLUDE_RODATA("fe/ovstatemap", D_00471040);

INCLUDE_RODATA("fe/ovstatemap", D_00471058);

INCLUDE_RODATA("fe/ovstatemap", D_00471068);

INCLUDE_RODATA("fe/ovstatemap", D_00471078);

INCLUDE_RODATA("fe/ovstatemap", D_00471088);

INCLUDE_RODATA("fe/ovstatemap", D_004710A0);

INCLUDE_RODATA("fe/ovstatemap", D_004710B8);

INCLUDE_RODATA("fe/ovstatemap", D_004710D0);

INCLUDE_RODATA("fe/ovstatemap", D_004710F0);

INCLUDE_RODATA("fe/ovstatemap", D_00471108);

INCLUDE_RODATA("fe/ovstatemap", D_00471128);

INCLUDE_RODATA("fe/ovstatemap", D_00471140);

INCLUDE_RODATA("fe/ovstatemap", D_00471158);

INCLUDE_RODATA("fe/ovstatemap", D_00471170);

INCLUDE_RODATA("fe/ovstatemap", D_00471188);

INCLUDE_RODATA("fe/ovstatemap", D_004711A0);

INCLUDE_RODATA("fe/ovstatemap", D_004711B8);

INCLUDE_RODATA("fe/ovstatemap", D_004711C8);

INCLUDE_RODATA("fe/ovstatemap", D_004711D8);

INCLUDE_RODATA("fe/ovstatemap", D_004711E8);

INCLUDE_RODATA("fe/ovstatemap", D_00471200);

INCLUDE_RODATA("fe/ovstatemap", D_00471218);

INCLUDE_RODATA("fe/ovstatemap", D_00471230);

INCLUDE_RODATA("fe/ovstatemap", D_00471248);

INCLUDE_RODATA("fe/ovstatemap", D_00471260);

INCLUDE_RODATA("fe/ovstatemap", D_00471278);

INCLUDE_RODATA("fe/ovstatemap", D_00471298);

INCLUDE_RODATA("fe/ovstatemap", D_004712B0);

INCLUDE_RODATA("fe/ovstatemap", D_004712C8);

INCLUDE_RODATA("fe/ovstatemap", D_004712E0);

INCLUDE_RODATA("fe/ovstatemap", D_004712F0);

INCLUDE_RODATA("fe/ovstatemap", D_00471300);

INCLUDE_RODATA("fe/ovstatemap", D_00471318);

INCLUDE_RODATA("fe/ovstatemap", D_00471330);

INCLUDE_RODATA("fe/ovstatemap", D_00471348);

INCLUDE_RODATA("fe/ovstatemap", D_00471358);

INCLUDE_RODATA("fe/ovstatemap", D_00471368);

INCLUDE_RODATA("fe/ovstatemap", D_00471378);

INCLUDE_RODATA("fe/ovstatemap", D_00471388);

INCLUDE_RODATA("fe/ovstatemap", D_00471398);

INCLUDE_RODATA("fe/ovstatemap", D_004713A8);

INCLUDE_RODATA("fe/ovstatemap", D_004713C0);

INCLUDE_RODATA("fe/ovstatemap", D_004713D0);

INCLUDE_RODATA("fe/ovstatemap", D_004713E0);

INCLUDE_RODATA("fe/ovstatemap", D_004713F0);

INCLUDE_RODATA("fe/ovstatemap", D_00471400);

INCLUDE_RODATA("fe/ovstatemap", D_00471410);

INCLUDE_RODATA("fe/ovstatemap", D_00471420);

INCLUDE_RODATA("fe/ovstatemap", D_00471438);

INCLUDE_RODATA("fe/ovstatemap", D_00471448);

INCLUDE_RODATA("fe/ovstatemap", D_00471458);

INCLUDE_RODATA("fe/ovstatemap", D_00471468);

INCLUDE_RODATA("fe/ovstatemap", D_00471478);

INCLUDE_RODATA("fe/ovstatemap", D_00471488);

INCLUDE_RODATA("fe/ovstatemap", D_004714A0);

INCLUDE_RODATA("fe/ovstatemap", D_004714B0);

INCLUDE_RODATA("fe/ovstatemap", D_004714C0);

INCLUDE_RODATA("fe/ovstatemap", D_004714D0);

INCLUDE_RODATA("fe/ovstatemap", D_004714E0);

INCLUDE_RODATA("fe/ovstatemap", D_004714F0);

INCLUDE_RODATA("fe/ovstatemap", D_00471500);

INCLUDE_RODATA("fe/ovstatemap", D_00471510);

INCLUDE_RODATA("fe/ovstatemap", D_00471520);

INCLUDE_RODATA("fe/ovstatemap", D_00471530);

INCLUDE_RODATA("fe/ovstatemap", D_00471548);

INCLUDE_RODATA("fe/ovstatemap", D_00471558);

INCLUDE_RODATA("fe/ovstatemap", D_00471568);

INCLUDE_RODATA("fe/ovstatemap", D_00471580);

INCLUDE_RODATA("fe/ovstatemap", D_00471590);

INCLUDE_RODATA("fe/ovstatemap", D_004715A0);

INCLUDE_RODATA("fe/ovstatemap", D_004715B8);

INCLUDE_RODATA("fe/ovstatemap", D_004715D0);

INCLUDE_RODATA("fe/ovstatemap", D_004715E8);

INCLUDE_RODATA("fe/ovstatemap", D_004715F8);

INCLUDE_RODATA("fe/ovstatemap", D_00471608);

INCLUDE_RODATA("fe/ovstatemap", D_00471628);

INCLUDE_RODATA("fe/ovstatemap", D_00471640);

INCLUDE_RODATA("fe/ovstatemap", D_00471650);

INCLUDE_RODATA("fe/ovstatemap", D_00471668);

INCLUDE_RODATA("fe/ovstatemap", D_00471680);

INCLUDE_RODATA("fe/ovstatemap", D_00471698);

INCLUDE_RODATA("fe/ovstatemap", D_004716B0);

INCLUDE_RODATA("fe/ovstatemap", D_004716C8);

INCLUDE_RODATA("fe/ovstatemap", D_004716D8);

INCLUDE_RODATA("fe/ovstatemap", D_004716E8);

INCLUDE_RODATA("fe/ovstatemap", D_004716F8);

INCLUDE_RODATA("fe/ovstatemap", D_00471710);

INCLUDE_RODATA("fe/ovstatemap", D_00471720);

INCLUDE_RODATA("fe/ovstatemap", D_00471738);

INCLUDE_RODATA("fe/ovstatemap", D_00471748);

INCLUDE_RODATA("fe/ovstatemap", D_00471758);

INCLUDE_RODATA("fe/ovstatemap", D_00471770);

INCLUDE_RODATA("fe/ovstatemap", D_00471780);

INCLUDE_RODATA("fe/ovstatemap", D_00471790);

INCLUDE_RODATA("fe/ovstatemap", D_004717A0);

INCLUDE_RODATA("fe/ovstatemap", D_004717B0);

INCLUDE_ASM("fe/ovstatemap", setupLocationInfo__15cUITemplate_MAP);
#ifdef SKIP_ASM
// Fills the location panel for the selected event: the event boxes and checks, the location and event names,
// the help line (why a locked event is locked), the event path, and the medal and best time or score (or, in
// free ride, the collectibles and big challenges).
void cUITemplate_MAP::setupLocationInfo()
{
    cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("HelpText")));
    if (mMapState == kMAPSTATE_SELECTLOCATION) {
        help->setVisible(true);
    }
    cBEMissionInterface* missions = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBERewardInterface* rewards = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    cBEScoreInterface* score = static_cast<cBEScoreInterface*>(cBE::getBE()->getInterface(kInt_Score));
    int character = cBELibrary::getCharacterID(0);
    char buffer[200];

    if (mTransportPopupActive) {
        mpState->hideObjSafe("Peak Locations Art");
        mpState->hideObjSafe("ehl");
    } else {
        mpState->showObjSafe("Peak Locations Art");
        mpState->showObjSafe("ehl");
    }
    if (mMapState == kMAPSTATE_SELECTLOCATION) {
        mpState->showObjSafe("PEAKno");
        if (mMapStyle == kMAPSTYLE_FE_SELECTPEAKEVENT) {
            mpState->showObjSafe("fePEAKno back");
        } else {
            mpState->showObjSafe("pdaPEAKno back");
        }
    }
    cUIText* peakName = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("PEAKno")));

    tMapLocation location = kPeakRaceLocations[0][0];
    int index = 0;
    char name[32];
    switch (mSelectedEvent) {
    case kMAPEVENT_RACE: {
        sprintf(name, "Peak%dRaceLocations", mPeak + 1);
        index = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32(name)))->getScrollIndex();
        location = kPeakRaceLocations[mPeak][index];
        int count = 4;
        if (mPeak == kPEAK_3) {
            count = 3;
        }
        for (int i = 0; i < 8; i++) {
            if (i < count && !isSelectPeakEvent()) {
                sprintf(buffer, "SE_box%d", i);
                mpState->showObjSafe(buffer);
                sprintf(buffer, "SE_check%d", i);
                if (mbLocationEventCompleted[mPeak][mSelectedEvent][i]) {
                    mpState->showObjSafe(buffer);
                } else {
                    mpState->hideObjSafe(buffer);
                }
            } else {
                sprintf(buffer, "SE_box%d", i);
                mpState->hideObjSafe(buffer);
                sprintf(buffer, "SE_check%d", i);
                mpState->hideObjSafe(buffer);
            }
        }
        break;
    }
    case kMAPEVENT_FREESTYLE:
        sprintf(name, "Peak%dFreestyleLocations", mPeak + 1);
        index = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32(name)))->getScrollIndex();
        location = kPeakFreestyleLocations[mPeak][index];
        for (int i = 0; i < 8; i++) {
            if (i < 5 && !isSelectPeakEvent()) {
                sprintf(buffer, "SE_box%d", i);
                mpState->showObjSafe(buffer);
                sprintf(buffer, "SE_check%d", i);
                if (mbLocationEventCompleted[mPeak][mSelectedEvent][i]) {
                    mpState->showObjSafe(buffer);
                } else {
                    mpState->hideObjSafe(buffer);
                }
            } else {
                sprintf(buffer, "SE_box%d", i);
                mpState->hideObjSafe(buffer);
                sprintf(buffer, "SE_check%d", i);
                mpState->hideObjSafe(buffer);
            }
        }
        break;
    case kMAPEVENT_FREERIDE: {
        sprintf(name, "Peak%dFreerideLocations", mPeak + 1);
        index = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32(name)))->getScrollIndex();
        location = kPeakFreerideLocations[mPeak][index];
        char box[32];
        for (int i = 0; i < 8; i++) {
            sprintf(box, "SE_check%d", i);
            mpState->hideObjSafe(box);
            sprintf(box, "SE_box%d", i);
            mpState->hideObjSafe(box);
        }
        break;
    }
    }

    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SE_Run")));
    text->setAsciiString(race->getLocationName(location.location));
    text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SE_Event")));

    int gameEvent = location.gameEvent;
    if (static_cast<unsigned int>(location.location - 17) < 5) {
        // The stations.
        gameEvent = kGAMEEVENT_FREERIDE;
        if (mMapState == kMAPSTATE_SELECTLOCATION) {
            help->setUnicodeStringByID(GetHashValue32("kT_CMNHELPStations"));
        }
    } else {
        if (strcmp(location.eventDescriptionStr, "") != 0) {
            if (mMapState == kMAPSTATE_SELECTLOCATION) {
                help->setUnicodeStringByID(GetHashValue32(location.eventDescriptionStr));
            }
        } else if (location.gameEvent == kGAMEEVENT_RIVALTIME) {
            if (mbLocationUnlocked[mPeak][mSelectedEvent][index]) {
                help->setUnicodeStringByID(GetHashValue32("kT_HELPChalAvail"));
            } else {
                help->setUnicodeStringByID(GetHashValue32("kT_HELPLockCompRace"));
            }
        } else if (location.gameEvent == kGAMEEVENT_RIVALPOINTS) {
            if (mbLocationUnlocked[mPeak][mSelectedEvent][index]) {
                help->setUnicodeStringByID(GetHashValue32("kT_HELPChalAvail"));
            } else {
                help->setUnicodeStringByID(GetHashValue32("kT_HELPLockCompFree"));
            }
        } else if (static_cast<unsigned int>(location.gameEvent - 6) < 3) {
            if (mbLocationUnlocked[mPeak][mSelectedEvent][index]) {
                help->setUnicodeStringByID(GetHashValue32("kT_HELPChalAvail"));
            } else {
                unsigned short format[16];
                unsigned short where[300];
                unsigned short locked[300];
                unsigned short string[300];
                strcpy(format, "%S");
                sprintf(where, format, race->getLocationName(location.location));
                strcpy(locked, SSXApp->FELocale->getStringByHash(GetHashValue32("kT_HELPLockCompEvent")));
                sprintf(string, locked, where);
                help->setUnicodeStringWrap(string);
            }
        } else if (static_cast<unsigned int>(location.gameEvent - 9) < 3) {
            if (mbLocationUnlocked[mPeak][mSelectedEvent][index]) {
                help->setUnicodeStringByID(GetHashValue32("kT_HELPChalAvail"));
            } else {
                unsigned short where[300];
                unsigned short format[16];
                unsigned short locked[300];
                unsigned short string[300];
                strcpy(format, "%S Jam");
                sprintf(where, format, race->getLocationName(location.location));
                strcpy(locked, SSXApp->FELocale->getStringByHash(GetHashValue32("kT_HELPLockCompEvent")));
                sprintf(string, locked, where);
                help->setUnicodeStringWrap(string);
            }
        }
        if (gameEvent == kGAMEEVENT_FREERIDE) {
            gameEvent = race->getLocationPeakSlot(location.location);
        }
    }

    switch (gameEvent) {
    case kGAMEEVENT_RACE:
        text->setUnicodeStringByID(GetHashValue32("kT_cmnRaceCaps"));
        peakName->setUnicodeStringByID(GetHashValue32("kT_cmnRaceCaps"));
        break;
    case kGAMEEVENT_SLOPESTYLE:
        text->setUnicodeStringByID(GetHashValue32("kT_cmnSlopeCaps"));
        peakName->setUnicodeStringByID(GetHashValue32("kT_cmnSlopeCaps"));
        break;
    case kGAMEEVENT_BIGAIR:
        text->setUnicodeStringByID(GetHashValue32("kT_cmnBigAirCaps"));
        peakName->setUnicodeStringByID(GetHashValue32("kT_cmnBigAirCaps"));
        break;
    case kGAMEEVENT_SUPERPIPE:
        text->setUnicodeStringByID(GetHashValue32("kT_CMNSuperpipe"));
        peakName->setUnicodeStringByID(GetHashValue32("kT_CMNSuperpipe"));
        break;
    case kGAMEEVENT_RIVALTIME:
    case kGAMEEVENT_RIVALPOINTS:
        text->setUnicodeStringByID(GetHashValue32("kT_TITLERivalChallenge"));
        peakName->setAsciiString("Rival");
        break;
    case kGAMEEVENT_TIME_PEAK1:
    case kGAMEEVENT_TIME_PEAK2:
    case kGAMEEVENT_TIME_PEAK3:
        text->setUnicodeStringByID(GetHashValue32("kT_MAPChal10"));
        peakName->setAsciiString("Rival");
        break;
    case kGAMEEVENT_POINTS_PEAK1:
    case kGAMEEVENT_POINTS_PEAK2:
    case kGAMEEVENT_POINTS_PEAK3:
        text->setUnicodeStringByID(GetHashValue32("kT_MAPChal9"));
        peakName->setAsciiString("Rival");
        break;
    case kGAMEEVENT_FREERIDE:
        text->setUnicodeStringByID(GetHashValue32("kT_CMNStateFreeRide"));
        peakName->setUnicodeStringByID(GetHashValue32("kT_CMNStateFreeRide"));
        break;
    }

    if (mMapState == kMAPSTATE_SELECTLOCATION) {
        showEventPath(location.pathName);
    }
    if (mSelectedEvent == kMAPEVENT_FREERIDE) {
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SE_Data1Label")));
        text->setUnicodeStringByID(GetHashValue32("kT_MAPCollectibles"));
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SE_Data1")));
        sprintf(buffer, "%d / %d",
                missions->getCurrentCollectForSection(0, static_cast<eBELocationID>(location.location)),
                missions->getTotalCollectForSection(static_cast<eBELocationID>(location.location)));
        text->setAsciiString(buffer);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SE_Data2Label")));
        text->setUnicodeStringByID(GetHashValue32("kT_MAPBigChallenges"));
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SE_Data2")));
        sprintf(buffer, "%d / %d",
                missions->getNumberCompletedMissionsOnTrack(static_cast<eBELocationID>(location.location)),
                missions->getNumberMissionsOnTrack(static_cast<eBELocationID>(location.location)));
        text->setAsciiString(buffer);
        if (missions->getNumberMissionsOnTrack(static_cast<eBELocationID>(location.location)) == 0) {
            text->setAsciiString("N/A");
        }
    } else {
        mpState->showObjSafe("SE_Data1Label");
        mpState->showObjSafe("SE_Data1");
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SE_Data1Label")));
        text->setUnicodeStringByID(GetHashValue32("kT_MAPMedal"));
        int medal = rewards->getTrackMedal(0, character, location.gameEvent, location.location);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SE_Data1")));
        if (medal != kMEDAL_NONE) {
            text->setUnicodeString(getMedalStr(medal));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_CMNNoMedal"));
        }
        cUIText* label = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SE_Data2Label")));
        cUIText* value = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("SE_Data2")));
        if (mSelectedEvent == kMAPEVENT_RACE) {
            label->setUnicodeStringByID(GetHashValue32("kT_CMNTopTime"));
            int best = score->getHighScore(0, location.location, location.gameEvent);
            value->setAsciiString(getTimeString(best));
            if (best == 0) {
                value->setAsciiString("-");
            }
        } else {
            label->setUnicodeStringByID(GetHashValue32("kT_CMNTopScore"));
            int best = score->getHighScore(0, location.location, location.gameEvent);
            char string[32];
            sprintf(string, "%d", best);
            value->setAsciiString(string);
            if (best == 0) {
                value->setAsciiString("-");
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setWidgetHiliteColor__15cUITemplate_MAPP7cUITextb);
#ifdef SKIP_ASM
void cUITemplate_MAP::setWidgetHiliteColor(cUIText* pText, bool unlocked)
{
    extern const tARGB kMAPCOLOR_HIGHLIGHTED_LOCKED;
    if (pText) {
        if (unlocked) {
            pText->setColour(kMAPCOLOR_HIGHLIGHTED);
        } else {
            pText->setColour(kMAPCOLOR_HIGHLIGHTED_LOCKED);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setWidgetUnHiliteColor__15cUITemplate_MAPP7cUITextb);
#ifdef SKIP_ASM

void cUITemplate_MAP::setWidgetUnHiliteColor(cUIText* pText, bool unlocked)
{
    if (pText) {
        if (unlocked) {
            pText->setColour(kMAPCOLOR_REGULAR);
        } else {
            pText->setColour(kMAPCOLOR_REGULAR_LOCKED);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", onCreateScreen__18cOVState_TRANSPORT);
#ifdef SKIP_ASM
void cOVState_TRANSPORT::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("Map"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
    mMap.onCreateScreen(mpScreen, this);
}
#endif

INCLUDE_ASM("fe/ovstatemap", onWidgetCreate__18cOVState_TRANSPORTP8cUIThing);
#ifdef SKIP_ASM
void cOVState_TRANSPORT::onWidgetCreate(cUIThing* pWidget)
{
    mMap.onWidgetCreate(pWidget);
}
#endif

INCLUDE_ASM("fe/ovstatemap", onGainTransition__18cOVState_TRANSPORTb);
#ifdef SKIP_ASM
bool cOVState_TRANSPORT::onGainTransition(bool bFirstTime)
{
    return mMap.onGainTransition(bFirstTime);
}
#endif

INCLUDE_ASM("fe/ovstatemap", onGainFocus__18cOVState_TRANSPORTP8cUIState);
#ifdef SKIP_ASM
void cOVState_TRANSPORT::onGainFocus(cUIState* pPrevState)
{
    cUIState::onGainFocus(pPrevState);
    mMap.onGainFocus();
}
#endif

INCLUDE_ASM("fe/ovstatemap", onDestroyScreen__18cOVState_TRANSPORT);
#ifdef SKIP_ASM
void cOVState_TRANSPORT::onDestroyScreen()
{
    mMap.onDestroyScreen();
    cOVState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/ovstatemap", onWidgetEvent__18cOVState_TRANSPORTP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_TRANSPORT::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (mMap.onWidgetEvent(pWidget, Event) == 1) {
        getEngine()->mStateStack.pop(1);
        setMode(cUIState::kLOSEFOCUS);
        setPendingDelete(true);
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", onWidgetMenu__18cOVState_TRANSPORTP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_TRANSPORT::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    return mMap.onWidgetMenu(pMenu, Event, index) ? cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND : 0;
}
#endif

INCLUDE_ASM("fe/ovstatemap", onInputBegin__18cOVState_TRANSPORTP8cUIInput);
#ifdef SKIP_ASM
bool cOVState_TRANSPORT::onInputBegin(cUIInput* pInput)
{
    return mMap.onInputBegin(pInput);
}
#endif

INCLUDE_ASM("fe/ovstatemap", onInputAlways__18cOVState_TRANSPORTP8cUIInput);
#ifdef SKIP_ASM
void cOVState_TRANSPORT::onInputAlways(cUIInput* pInput)
{
    mMap.onInputAlways(pInput);
}
#endif

INCLUDE_ASM("fe/ovstatemap", onUpdate__18cOVState_TRANSPORT);
#ifdef SKIP_ASM
void cOVState_TRANSPORT::onUpdate()
{
    cOVState::onUpdate();
    mMap.onUpdate();
}
#endif

INCLUDE_ASM("fe/ovstatemap", onCreateScreen__12cOVState_MAP);
#ifdef SKIP_ASM
// Creates the session map screen, takes an async file slot for the map picture and sets up the screen's pieces.
void cOVState_MAP::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("38session"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
    mFEAsyncMapFileIndex = SSXApp->GetFEAsyncManager()->GetFreeAsyncFile();
    mScreenExiting = false;
    mSessionPopupActive = false;
    mIndicatorSize = 1.0f;
    mIndicatorSizeDiff = 0.16f;
    mpMap = static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32("MapPic")));
    if (mpMap != 0) {
        mpMap->setVisible(false);
    }
    mSessionPointsOnPic = 0;
    mpPlayerIcon = 0;
    for (int i = 0; i < 8; i++) {
        mpSessionIcons[i] = 0;
        mpSessionHighlights[i] = 0;
        mpChallengeIcons[i] = 0;
        mpChallengeHighlights[i] = 0;
    }
    setupMapPic();
    setupPopup();
    setupPlayerIndicator();
    setupLocalSessionList();
}
#endif

INCLUDE_ASM("fe/ovstatemap", onWidgetCreate__12cOVState_MAPP8cUIThing);
#ifdef SKIP_ASM
void cOVState_MAP::onWidgetCreate(cUIThing *) {}
#endif

INCLUDE_ASM("fe/ovstatemap", onGainTransition__12cOVState_MAPb);
#ifdef SKIP_ASM
// Labels the track's session points (the first is the top of the run, the last the bottom unless there are
// only two), hides the unused ones, highlights the point nearest the player and sets up the confirm menu.
bool cOVState_MAP::onGainTransition(bool bFirstTime)
{
    if (bFirstTime) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        cBEMissionInterface* mission =
            static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
        int numSessions = mission->getNumberSessionsOnTrack(race->getLocation()->locationID);
        cUIText* text;
        for (int i = 0; i < 8; i++) {
            char name[32];
            sprintf(name, "SessionPoint%d", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            if (i < numSessions) {
                mbSessionUnlocked[i] = true;
                const unsigned short* format =
                    SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MAPSessionPt"));
                if (format != 0) {
                    unsigned short label[40];
                    sprintf(label, "%s %d", format, i + 1);
                    if (text != 0) {
                        if (i == 0) {
                            text->setUnicodeStringByID(GetHashValue32("kT_CMNTopOfRun"));
                        } else if (i == numSessions - 1 && numSessions != 2) {
                            text->setUnicodeStringByID(GetHashValue32("kT_CMNBottomOfRun"));
                        } else {
                            text->setUnicodeString(label);
                        }
                        text->setMiscData(i + 1);
                    }
                }
            } else {
                mbSessionUnlocked[i] = false;
                text->setVisible(false);
                text->setStatic(true);
            }
        }
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("SessionViewPoints")));
        if (SSXApp->getGame() != 0) {
            t4Vector position = SSXApp->getGame()->getAI()->getRider(0)->getPosition();
            t3Vector point(position.Vector.X, position.Vector.Y, position.Vector.Z);
            int nearest = gPaths.getNearestSessionPoint(point);
            if (nearest == 0) {
                nearest = 1;
            }
            menu->setSelectedByIndex(nearest - 1);
        }
        showIndicators();
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_Yes")));
        if (text != 0) {
            text->setMiscData(0);
            text->setColour(kMAPCOLOR_REGULAR);
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_No")));
        if (text != 0) {
            text->setMiscData(1);
            text->setColour(kMAPCOLOR_REGULAR);
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatemap", onGainFocus__12cOVState_MAPP8cUIState);
#ifdef SKIP_ASM
void cOVState_MAP::onGainFocus(cUIState* pPrevState)
{
    cUIState::onGainFocus(pPrevState);
    cUIThing* pMenu = mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu"));
    if (pMenu) {
        pMenu->setFocus(false);
        pMenu->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", onDestroyScreen__12cOVState_MAP);
#ifdef SKIP_ASM
// Unloads the map picture before the screen goes.
void cOVState_MAP::onDestroyScreen()
{
    SSXApp->GetFEAsyncManager()->UnloadFEAsyncFile(mFEAsyncMapFileIndex);
    cleanupIndicators();
    cOVState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupScreenExit__12cOVState_MAP);
#ifdef SKIP_ASM
// Hides the map and the player marker as the screen starts to leave.
void cOVState_MAP::setupScreenExit()
{
    mMapTextureSet = false;
    mScreenExiting = true;
    if (mpMap) {
        mpMap->setVisible(false);
    }
    if (mpPlayerIcon) {
        mpPlayerIcon->setVisible(false);
    }
}
#endif

INCLUDE_RODATA("fe/ovstatemap", D_004717F8);

INCLUDE_RODATA("fe/ovstatemap", D_00471808);

INCLUDE_RODATA("fe/ovstatemap", D_00471818);

INCLUDE_RODATA("fe/ovstatemap", D_00471828);

INCLUDE_RODATA("fe/ovstatemap", D_00471838);

INCLUDE_RODATA("fe/ovstatemap", D_00471850);

INCLUDE_ASM("fe/ovstatemap", onWidgetEvent__12cOVState_MAPP8cUIThingUi);
#ifdef SKIP_ASM
// Picking a session point asks for confirmation; "yes" moves there, and backing out leaves the map.
void cOVState_MAP::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget == 0) {
        return;
    }
    switch (Event) {
    case cUIState::kONNEXT:
        if (mSessionPopupActive) {
            if (pWidget->getMiscData() == 0) {
                static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission))->nextSessionID =
                    mSelectedSessionPoint;
                cAudioInterface::bxAudio()->NextMapSong();
                cPauseState::pop();
                cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                SSXApp->getGame()->setState(0xF, 0, false);
                cleanupIndicators();
                setupScreenExit();
            } else {
                mSessionPopupActive = false;
                setupPopup();
            }
        } else {
            mSessionPopupActive = true;
            mSelectedSessionPoint = pWidget->getMiscData();
            setupPopup();
            cUIThing* no = mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_No"));
            tARGB colour;
            no->setColour((colour.set(1.0f, 0.0f, 0.0f, 0.0f), colour));
        }
        break;
    case cUIState::kONPREV:
        if (mSessionPopupActive) {
            mSessionPopupActive = false;
            setupPopup();
        } else {
            cleanupIndicators();
            setupScreenExit();
            getEngine()->getStateStack()->pop(1);
            setMode(cUIState::kLOSEFOCUS);
            setPendingDelete(true);
        }
        break;
    case cUIState::kONGAINFOCUS:
        if (mSessionPopupActive) {
            setWidgetHiliteColor(static_cast<cUIText*>(pWidget), true);
            if (pWidget->getMiscData() == 0) {
                showObjSafe("ConfirmMenu_Yes_x");
                hideObjSafe("ConfirmMenu_No_x");
                showObjSafe("ConfirmMenu_Yes_a");
                hideObjSafe("ConfirmMenu_No_a");
                showObjSafe("ConfirmMenu_Yes_na");
                hideObjSafe("ConfirmMenu_No_na");
            } else {
                showObjSafe("ConfirmMenu_No_x");
                hideObjSafe("ConfirmMenu_Yes_x");
                showObjSafe("ConfirmMenu_No_a");
                hideObjSafe("ConfirmMenu_Yes_a");
                showObjSafe("ConfirmMenu_No_na");
                hideObjSafe("ConfirmMenu_Yes_na");
            }
        }
        break;
    case cUIState::kONLOSEFOCUS:
        if (mSessionPopupActive) {
            setWidgetUnHiliteColor(static_cast<cUIText*>(pWidget), true);
        }
        break;
    // Nothing to do; listing it gives retail's jump table.
    case cUIState::kONOPTION:
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", onWidgetMenu__12cOVState_MAPP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Every menu event but 8 and 9 gets cUIState::onWidgetMenu's result. The PSP build calls it; retail has it
// inlined (it only returns 0x101).
int cOVState_MAP::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    return (Event == cUIMenu::kONOPTION || Event == cUIMenu::kONMISC) ? 0 : cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND;
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupMapPic__12cOVState_MAP);
#ifdef SKIP_ASM
// Swaps the map picture for the one of the location now being raced.
void cOVState_MAP::setupMapPic()
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cFEAsyncManager* async = SSXApp->GetFEAsyncManager();
    async->UnloadFEAsyncFile(mFEAsyncMapFileIndex);
    async->LoadLocationPic(newRace->getLocation()->locationID, mFEAsyncMapFileIndex, true);
    mMapTextureSet = false;
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupPopup__12cOVState_MAP);
#ifdef SKIP_ASM
// Shows the confirm popup for the highlighted session point (its number, the player's cash and the $500
// cost) with only a yes button, or hides it and gives the focus back to the session list.
void cOVState_MAP::setupPopup()
{
    cUIMenu* confirmMenu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu")));
    cUIMenu* sessionMenu =
        static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("SessionViewPoints")));
    if (mSessionPopupActive) {
        showObjSafe("ConfirmPopup");
        if (confirmMenu) {
            confirmMenu->setSelectedByIndex(0);
        }
        showObjSafe("Popup1");
        hideObjSafe("Popup2");
        int session = 0;
        if (sessionMenu) {
            sessionMenu->setFocus(false);
            session = sessionMenu->mScrollItemCurrent;
        }
        if (confirmMenu) {
            confirmMenu->setFocus(true);
            confirmMenu->setVisible(true);
        }
        unsigned short title[40];
        const unsigned short* format = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MAPSessionPt"));
        if (format != 0) {
            sprintf(title, "%s: %d", format, session + 1);
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("PopupTitle")));
            if (text != 0) {
                text->setUnicodeString(title);
            }
        }
        cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
        int money = econ->getMoney(0, static_cast<eBECharacters>(cBELibrary::getCharacterID(0)));
        char cash[16];
        sprintf(cash, "$%d", money);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("P1_CashAvailable")));
        if (text) {
            text->setAsciiString(cash);
        }
        sprintf(cash, "$%d", 500);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("P1_SessionCost")));
        if (text) {
            text->setAsciiString(cash);
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("P1_ExtraText")));
        if (text) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNSessArea"));
        }
        hideObjSafe("ConfirmMenu_No_x");
        cUIText* yes = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_Yes")));
        cUIThing* no = mpScreen->getObjectByHashName(GetHashValue32("ConfirmMenu_No"));
        if (yes) {
            yes->setUnicodeStringByID(GetHashValue32("kT_CMNYes"));
        }
        if (no) {
            no->setVisible(true);
            no->setStatic(false);
        }
        showObjSafe("ConfirmMenu_No");
    } else {
        hideObjSafe("ConfirmPopup");
        if (sessionMenu) {
            sessionMenu->setFocus(true);
        }
        if (confirmMenu) {
            confirmMenu->setFocus(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", onInputAlways__12cOVState_MAPP8cUIInput);
#ifdef SKIP_ASM
void cOVState_MAP::onInputAlways(cUIInput* pInput)
{
    if (pInput->isUp() || pInput->isDown()) {
        showIndicators();
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", onUpdate__12cOVState_MAP);
#ifdef SKIP_ASM
// Fades the map picture in once its texture has loaded, and pulses the session highlights.
void cOVState_MAP::onUpdate()
{
    cOVState::onUpdate();
    if (mScreenExiting) {
        return;
    }
    if (mMapTextureSet) {
        if (mMapPicAlpha < 1.0f) {
            mMapPicAlpha += 0.1f;
        }
        tARGB colour = mpMap->mColour;
        colour[0] = mMapPicAlpha;
        mpMap->setColour(colour);
        mpMap->setVisible(true);
    } else {
        mMapPicAlpha = 0.0f;
        mpMap->setVisible(false);
    }

    cFEAsyncManager* async = SSXApp->GetFEAsyncManager();
    if (async->GetFileStatus(mFEAsyncMapFileIndex) == 3 && !mMapTextureSet && mpMap) {
        mpMap->setTexture(async->fileList[mFEAsyncMapFileIndex].texID);
        mMapTextureSet = true;
        mMapPicAlpha = 0.0f;
    }

    if (mIndicatorSizeDiff > 0.0f) {
        if (mIndicatorSize > 21.5f) {
            mIndicatorSizeDiff = -0.16f;
        }
    } else if (mIndicatorSize < 18.0f) {
        mIndicatorSizeDiff = 0.16f;
    }
    mIndicatorSize += mIndicatorSizeDiff;

    for (int i = 0; i < 8; i++) {
        if (mpSessionHighlights[i]) {
            t3Vector pos;
            float offset = (mIndicatorSize - 18.0f) * 0.5f;
            const t3Vector& original = mHighlightOriginalPos[i];
            pos.Vector.X = original.Vector.X - offset;
            pos.Vector.Y = original.Vector.Y - offset;
            mpSessionHighlights[i]->setPosition(pos);
            mpSessionHighlights[i]->setSize(t3Vector(mIndicatorSize, mIndicatorSize, 0.0f));
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setWidgetHiliteColor__12cOVState_MAPP7cUITextb);
#ifdef SKIP_ASM
// The map screen's text colours; the real names aren't known.
extern const tARGB kMAPCOLOR_HIGHLIGHTED_LOCKED;

void cOVState_MAP::setWidgetHiliteColor(cUIText* pText, bool unlocked)
{
    if (unlocked) {
        pText->setColour(kMAPCOLOR_HIGHLIGHTED);
    } else {
        pText->setColour(kMAPCOLOR_HIGHLIGHTED_LOCKED);
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setWidgetUnHiliteColor__12cOVState_MAPP7cUITextb);
#ifdef SKIP_ASM
// The unhighlighted pair of the map screen's text colours; the real names aren't known.
extern const tARGB kMAPCOLOR_REGULAR_LOCKED;
extern const tARGB kMAPCOLOR_REGULAR;

void cOVState_MAP::setWidgetUnHiliteColor(cUIText* pText, bool unlocked)
{
    if (unlocked) {
        pText->setColour(kMAPCOLOR_REGULAR);
    } else {
        pText->setColour(kMAPCOLOR_REGULAR_LOCKED);
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupPlayerIndicator__12cOVState_MAP);
#ifdef SKIP_ASM
// Puts a marker on the map picture where the player is: the picture is 356 x 266 and sits at (252, 97) on the
// screen; the marker is 17 x 17, centred.
void cOVState_MAP::setupPlayerIndicator()
{
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    t3Vector mapPos;
    mpMap->getPosition(mapPos);
    t4Vector riderPos = SSXApp->getGame()->getAI()->getRider(0)->getPosition();
    tBEPictureDB picture = mission->getPictureDBRecord(race->getLocation()->locationID);
    float u = (riderPos.Vector.X - picture.world_topleft_x) / (picture.world_bottomright_x - picture.world_topleft_x);
    if (u < 0.0f) {
        u = -u;
    }
    float v = (riderPos.Vector.Y - picture.world_topleft_y) / (picture.world_bottomright_y - picture.world_topleft_y);
    unsigned int x = static_cast<int>(u * 356.0f);
    if (v < 0.0f) {
        v = -v;
    }
    unsigned int y = static_cast<int>(v * 266.0f);
    mpPlayerIcon = new ("Player Indicator Icon", 0x20000000, 0) cUIIcon(mpScreen, 0);
    mpPlayerIcon->setPosition(t3Vector(static_cast<float>(x + 252) - 5.0f, static_cast<float>(y + 97) - 5.0f, mapPos.Vector.Z));
    mpPlayerIcon->setSize(t3Vector(17.0f, 17.0f, 0.0f));
    mpPlayerIcon->setTextureByHashValue(GetHashValue32("location"));
    mpPlayerIcon->setVisible(false);
    mpPlayerIcon->setDrawLayer(13);
    mpScreen->rootGroupPushBack(mpPlayerIcon);
}
#endif

INCLUDE_ASM("fe/ovstatemap", setupLocalSessionList__12cOVState_MAP);
#ifdef SKIP_ASM
// Puts a dot and a (hidden) highlight on the map picture for each of the track's session start points, placed
// like the player marker (setupPlayerIndicator); the highlights' first positions are kept for the pulse.
void cOVState_MAP::setupLocalSessionList()
{
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    mSessionPointsOnPic = mission->getNumberSessionsOnTrack(race->getLocation()->locationID);
    t3Vector mapPos;
    mpMap->getPosition(mapPos);
    for (int i = 0; i < mSessionPointsOnPic; i++) {
        if (gPaths.isStartpoint(kPATH_START_Session, i + 1)) {
            t3Vector pos = gPaths.getStartpoint(kPATH_START_Session, i + 1)->Pos;
            tBEPictureDB picture = mission->getPictureDBRecord(race->getLocation()->locationID);
            float u = (pos.Vector.X - picture.world_topleft_x) / (picture.world_bottomright_x - picture.world_topleft_x);
            if (u < 0.0f) {
                u = -u;
            }
            float v = (pos.Vector.Y - picture.world_topleft_y) / (picture.world_bottomright_y - picture.world_topleft_y);
            unsigned int x = static_cast<int>(u * 356.0f);
            if (v < 0.0f) {
                v = -v;
            }
            unsigned int y = static_cast<int>(v * 266.0f);

            mpSessionIcons[i] = new ("Map Indicator Icon", 0x20000000, 0) cUIIcon(mpScreen, 0);
            mpSessionIcons[i]->setPosition(
                t3Vector(static_cast<float>(x + 252) - 5.0f, static_cast<float>(y + 97) - 5.0f, mapPos.Vector.Z));
            mpSessionIcons[i]->setSize(t3Vector(18.0f, 18.0f, 0.0f));
            mpSessionIcons[i]->setTextureByHashValue(GetHashValue32("dot_visited"));
            mpSessionIcons[i]->setVisible(false);
            mpSessionIcons[i]->setDrawLayer(11);
            mpScreen->rootGroupPushBack(mpSessionIcons[i]);

            mpSessionHighlights[i] = new ("Map Indicator Highlight", 0x20000000, 0) cUIIcon(mpScreen, 0);
            mHighlightOriginalPos[i] =
                t3Vector(static_cast<float>(x + 252) - 5.0f, static_cast<float>(y + 97) - 5.0f, mapPos.Vector.Z);
            mpSessionHighlights[i]->setPosition(mHighlightOriginalPos[i]);
            mpSessionHighlights[i]->setSize(t3Vector(18.0f, 18.0f, 0.0f));
            mpSessionHighlights[i]->setTextureByHashValue(GetHashValue32("indicator"));
            mpSessionHighlights[i]->setVisible(false);
            mpSessionHighlights[i]->setDrawLayer(12);
            mpScreen->rootGroupPushBack(mpSessionHighlights[i]);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", showIndicators__12cOVState_MAP);
#ifdef SKIP_ASM
// Shows the player marker and the session points; the point picked in the menu shows its highlight instead
// of its icon.
void cOVState_MAP::showIndicators()
{
    if (mpPlayerIcon) {
        mpPlayerIcon->setVisible(true);
    }
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("SessionViewPoints")));
    int selected = 1;
    if (menu->getSelected()) {
        selected = menu->getSelected()->getMiscData();
    }
    for (int i = 0; i < mSessionPointsOnPic; i++) {
        int index = selected - 1;
        if (i == index) {
            if (mpSessionIcons[i]) {
                mpSessionIcons[i]->setVisible(false);
            }
            if (mpSessionHighlights[i]) {
                mpSessionHighlights[i]->setVisible(true);
            }
        } else {
            if (mpSessionIcons[i]) {
                mpSessionIcons[i]->setVisible(true);
            }
            if (mpSessionHighlights[i]) {
                mpSessionHighlights[i]->setVisible(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", hideIndicators__12cOVState_MAP);
#ifdef SKIP_ASM
void cOVState_MAP::hideIndicators()
{
    if (mpPlayerIcon) {
        mpPlayerIcon->setVisible(false);
    }
    for (int i = 0; i < mSessionPointsOnPic; i++) {
        if (mpSessionIcons[i]) {
            mpSessionIcons[i]->setVisible(false);
        }
        if (mpSessionHighlights[i]) {
            mpSessionHighlights[i]->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemap", cleanupIndicators__12cOVState_MAP);
#ifdef SKIP_ASM
// Hides and deletes the player marker and the session point icons.
void cOVState_MAP::cleanupIndicators()
{
    if (mpPlayerIcon) {
        mpPlayerIcon->setVisible(false);
        delete mpPlayerIcon;
        mpPlayerIcon = 0;
    }
    for (int i = 0; i < 8; i++) {
        if (mpSessionIcons[i]) {
            mpSessionIcons[i]->setVisible(false);
            delete mpSessionIcons[i];
            mpSessionIcons[i] = 0;
        }
        if (mpSessionHighlights[i]) {
            mpSessionHighlights[i]->setVisible(false);
            delete mpSessionHighlights[i];
            mpSessionHighlights[i] = 0;
        }
    }
}
#endif

INCLUDE_RODATA("fe/ovstatemap", D_00471890);

INCLUDE_RODATA("fe/ovstatemap", D_004718A0);

INCLUDE_RODATA("fe/ovstatemap", D_004718B8);

INCLUDE_RODATA("fe/ovstatemap", D_004718C8);

INCLUDE_RODATA("fe/ovstatemap", D_004718D8);

INCLUDE_RODATA("fe/ovstatemap", D_004718F0);

INCLUDE_RODATA("fe/ovstatemap", D_00471908);

INCLUDE_RODATA("fe/ovstatemap", D_00471918);

INCLUDE_RODATA("fe/ovstatemap", D_00471930);

INCLUDE_RODATA("fe/ovstatemap", D_00471940);

INCLUDE_RODATA("fe/ovstatemap", D_00471958);

INCLUDE_RODATA("fe/ovstatemap", D_00471968);

INCLUDE_RODATA("fe/ovstatemap", D_00471980);

INCLUDE_RODATA("fe/ovstatemap", D_00471998);

INCLUDE_RODATA("fe/ovstatemap", D_004719B0);

INCLUDE_RODATA("fe/ovstatemap", D_004719C0);

INCLUDE_RODATA("fe/ovstatemap", D_004719D0);

INCLUDE_RODATA("fe/ovstatemap", D_004719E0);

#ifdef SKIP_ASM
// The two highlight names onWidgetEvent addresses (absolutely, so it sees them unsized: they are defined after it).
// The asm build has them in the guarded small data block at the top.
char D_004A25F8[] = "pghl";
char D_004A2600[] = "ehl";
#endif

#ifdef SKIP_ASM
// The event path names by peak (this unit's .sdata; in the asm build at the top). Defined at the end of this file in
// the C++ build so their literals come after the functions' own, as in retail's .rodata.
const char* kEventPathPeak1[2] = { "abc1path", "ass1path" };
const char* kEventPathPeak2a[2] = { "dbc2path", "dra4path" };
const char* kEventPathPeak2b[2] = { "dbc2path", "dss2path" };
const char* kEventPathPeak3a[2] = { "ebc3path", "era5path" };
const char* kEventPathPeak3b[2] = { "ebc3path", "ess3path" };
#endif
