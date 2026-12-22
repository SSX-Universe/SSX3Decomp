#include "common.h"
#include "ui/uiinput.h"
#include "ui/uisound.h"
#include "sound/musicsys.h"
#include "ustr.h"
#include "main/ssxapp.h"
#include "be/beintoption.h"
#include "fe/felocale.h"
#include "fe/fefullkeyboard.h"
#include <string.h>
#include "bx/hashname.h"
#include "bx/memman.h"
#include "be/bedbreward.h"
#include "ui/uistatestack.h"
#include "fe/festaterewards.h"
#include "be/beintreward.h"
#include "be/be.h"
#include "ui/uitext.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uimenu.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "fe/fecustom.h"
#include "be/beintplayer.h"
#include "util/bxustr.h"
#include "movie/movieplayer.h"
#include "fe/festatecharequip.h"
#include <stdio.h>
#include "ui/uiinput.h"
#include "fe/fereal.h"
#include "fe/feboltfilemanager.h"
#include "render/graphicsman.h"
#include "shape.h"
#include "ui/uiicon.h"
#include "fe/fepopup.h"
#include "be/beintecon.h"
#include "be/beintstat.h"
#include "be/beintnewrace.h"
#include "be/beintmission.h"

#ifdef SKIP_ASM
extern cUISoundInterface gUISoundNull; // the silent default sound interface
#endif

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1EE0[] = "%S";
char D_004A1EE8[] = "slash";
char D_004A1EF0[] = "/";
char D_004A1EF8[] = "R1_ps2";
char D_004A1F00[] = "L1_ps2";
char D_004A1F08[] = "Numb 1";
char D_004A1F10[] = "Numb 2";
char D_004A1F18[] = "Numb 3";
char D_004A1F20[] = "Front";
char D_004A1F28[] = "peak1";
char D_004A1F30[] = "peak2";
char D_004A1F38[] = "peak3";
char D_004A1F40[] = "pass";
char D_004A1F48[] = "mdl_0";
char D_004A1F50[] = "mdl_1";
char D_004A1F58[] = "mdl_2";
char D_004A1F60[] = "mdl_3";
char D_004A1F68[] = "mdl_4";
char D_004A1F70[] = "1check";
char D_004A1F78[] = "2check";
char D_004A1F80[] = "3check";
char D_004A1F88[] = "4check";
char D_004A1F90[] = "5check";
char D_004A1F98[] = "race";
char D_004A1FA0[] = "explore";
char D_004A1FA8[] = "check";
char D_004A1FB0[] = "nocheck";
char D_004A1FB8[] = "trophy";
char D_004A1FC0[] = "event_0";
char D_004A1FC8[] = "event_1";
char D_004A1FD0[] = "event_2";
char D_004A1FD8[] = "event_3";
char D_004A1FE0[] = "event_4";
char D_004A1FE8[] = "bitmap";
char D_004A1FF0[] = "stats";
char D_004A1FF8[] = "trph";
char D_004A2000[] = "art";
char D_004A2008[] = "video";
char D_004A2010[] = "poster";
char D_004A2018[] = "toys";
char D_004A2020[] = "%d / %d";
#endif

#ifdef SKIP_ASM
const char* kGalleryIconNames[4][8] = {
    {"ic_0_0", "ic_0_1", "ic_0_2", "ic_0_3", "ic_0_4", "ic_0_5", "ic_0_6", "ic_0_7"},
    {"ic_1_0", "ic_1_1", "ic_1_2", "ic_1_3", "ic_1_4", "ic_1_5", "ic_1_6", "ic_1_7"},
    {"ic_2_0", "ic_2_1", "ic_2_2", "ic_2_3", "ic_2_4", "ic_2_5", "ic_2_6", "ic_2_7"},
    {"ic_3_0", "ic_3_1", "ic_3_2", "ic_3_3", "ic_3_4", "ic_3_5", "ic_3_6", "ic_3_7"},
};
const char* kGalleryBackgroundNames[4][8] = {
    {"bg_0_0", "bg_0_1", "bg_0_2", "bg_0_3", "bg_0_4", "bg_0_5", "bg_0_6", "bg_0_7"},
    {"bg_1_0", "bg_1_1", "bg_1_2", "bg_1_3", "bg_1_4", "bg_1_5", "bg_1_6", "bg_1_7"},
    {"bg_2_0", "bg_2_1", "bg_2_2", "bg_2_3", "bg_2_4", "bg_2_5", "bg_2_6", "bg_2_7"},
    {"bg_3_0", "bg_3_1", "bg_3_2", "bg_3_3", "bg_3_4", "bg_3_5", "bg_3_6", "bg_3_7"},
};
const char* kPeakRoomTextModelNames[6] = {"txtmdl_0", "txtmdl_1", "txtmdl_2", "txtmdl_3", "txtmdl_4", 0};
const char* kPeakRoomTextBlockNames[6] = {
    "0text blocks", "1text blocks", "2text blocks", "3text blocks", "4text blocks", 0,
};
const char* kPeakRoomModelNames[6] = {"mdl_0", "mdl_1", "mdl_2", "mdl_3", "mdl_4", 0};
const char* kPeakRoomModelBackNames[6] = {"mdl_back0", "mdl_back1", "mdl_back2", "mdl_back3", "mdl_back4", 0};
const char* kPeakRoomCheckNames[6] = {"1check", "2check", "3check", "4check", "5check", 0};
const char* kPeakRoomNoCheckNames[10] = {
    "1nocheck", "2nocheck", "3nocheck", "4nocheck", "5nocheck", 0, "trph_race", "trph_freestyle", "trph_explore",
    "trph_earn",
};
const char* kPeakRoomEventNames[4] = {"race", "freestyle", "explore", "earnings"};
const char* kPeakRoomTrophyNames[4] = {"trph_race", "trph_freestyle", "trph_explore", "trph_earn"};
const char* kTrophyRoomTrophyNames[6] = {"trophy", "event_0", "event_1", "event_2", "event_3", "event_4"};
const char* kTrophyRoomTextBlockNames[6] = {
    "0text blocks", "1text blocks", "2text blocks", "3text blocks", "4text blocks", "5text blocks",
};
#else
// The asm build has the strings in .rodata and small data (fe/fefullkeyboard's and the guarded block above).
extern char D_004A1CE0[];
extern char D_004A1CE8[];
extern char D_004A1CF0[];
extern char D_004A1CF8[];
extern char D_004A1D00[];
extern char D_004A1D08[];
extern char D_004A1D10[];
extern char D_004A1D18[];
extern char D_004A1D20[];
extern char D_004A1D28[];
extern char D_004A1D30[];
extern char D_004A1D38[];
extern char D_004A1D40[];
extern char D_004A1D48[];
extern char D_004A1D50[];
extern char D_004A1D58[];
extern char D_004A1D60[];
extern char D_004A1D68[];
extern char D_004A1D70[];
extern char D_004A1D78[];
extern char D_004A1D80[];
extern char D_004A1D88[];
extern char D_004A1D90[];
extern char D_004A1D98[];
extern char D_004A1DA0[];
extern char D_004A1DA8[];
extern char D_004A1DB0[];
extern char D_004A1DB8[];
extern char D_004A1DC0[];
extern char D_004A1DC8[];
extern char D_004A1DD0[];
extern char D_004A1DD8[];
extern char D_004A1DE0[];
extern char D_004A1DE8[];
extern char D_004A1DF0[];
extern char D_004A1DF8[];
extern char D_004A1E00[];
extern char D_004A1E08[];
extern char D_004A1E10[];
extern char D_004A1E18[];
extern char D_004A1E20[];
extern char D_004A1E28[];
extern char D_004A1E30[];
extern char D_004A1E38[];
extern char D_004A1E40[];
extern char D_004A1E48[];
extern char D_004A1E50[];
extern char D_004A1E58[];
extern char D_004A1E60[];
extern char D_004A1E68[];
extern char D_004A1E70[];
extern char D_004A1E78[];
extern char D_004A1E80[];
extern char D_004A1E88[];
extern char D_004A1E90[];
extern char D_004A1E98[];
extern char D_004A1EA0[];
extern char D_004A1EA8[];
extern char D_004A1EB0[];
extern char D_004A1EB8[];
extern char D_004A1EC0[];
extern char D_004A1EC8[];
extern char D_004A1ED0[];
extern char D_004A1ED8[];
extern const char D_004674A8[];
extern const char D_004674B8[];
extern const char D_004674C8[];
extern const char D_004674D8[];
extern const char D_004674E8[];
extern const char D_004674F8[];
extern const char D_00467508[];
extern const char D_00467518[];
extern const char D_00467528[];
extern const char D_00467538[];
extern char D_004A1F48[];
extern char D_004A1F50[];
extern char D_004A1F58[];
extern char D_004A1F60[];
extern char D_004A1F68[];
extern const char D_00467548[];
extern const char D_00467558[];
extern const char D_00467568[];
extern const char D_00467578[];
extern const char D_00467588[];
extern char D_004A1F70[];
extern char D_004A1F78[];
extern char D_004A1F80[];
extern char D_004A1F88[];
extern char D_004A1F90[];
extern const char D_00467598[];
extern const char D_004675A8[];
extern const char D_004675B8[];
extern const char D_004675C8[];
extern const char D_004675D8[];
extern const char D_004675E8[];
extern const char D_004675F8[];
extern const char D_00467608[];
extern const char D_00467618[];
extern char D_004A1F98[];
extern const char D_00467628[];
extern char D_004A1FA0[];
extern const char D_00467638[];
extern char D_004A1FB8[];
extern char D_004A1FC0[];
extern char D_004A1FC8[];
extern char D_004A1FD0[];
extern char D_004A1FD8[];
extern char D_004A1FE0[];
extern const char D_004676B8[];
const char* kGalleryIconNames[4][8] = {
    {D_004A1CE0, D_004A1CE8, D_004A1CF0, D_004A1CF8, D_004A1D00, D_004A1D08, D_004A1D10, D_004A1D18},
    {D_004A1D20, D_004A1D28, D_004A1D30, D_004A1D38, D_004A1D40, D_004A1D48, D_004A1D50, D_004A1D58},
    {D_004A1D60, D_004A1D68, D_004A1D70, D_004A1D78, D_004A1D80, D_004A1D88, D_004A1D90, D_004A1D98},
    {D_004A1DA0, D_004A1DA8, D_004A1DB0, D_004A1DB8, D_004A1DC0, D_004A1DC8, D_004A1DD0, D_004A1DD8},
};
const char* kGalleryBackgroundNames[4][8] = {
    {D_004A1DE0, D_004A1DE8, D_004A1DF0, D_004A1DF8, D_004A1E00, D_004A1E08, D_004A1E10, D_004A1E18},
    {D_004A1E20, D_004A1E28, D_004A1E30, D_004A1E38, D_004A1E40, D_004A1E48, D_004A1E50, D_004A1E58},
    {D_004A1E60, D_004A1E68, D_004A1E70, D_004A1E78, D_004A1E80, D_004A1E88, D_004A1E90, D_004A1E98},
    {D_004A1EA0, D_004A1EA8, D_004A1EB0, D_004A1EB8, D_004A1EC0, D_004A1EC8, D_004A1ED0, D_004A1ED8},
};
const char* kPeakRoomTextModelNames[6] = {D_004674A8, D_004674B8, D_004674C8, D_004674D8, D_004674E8, 0};
const char* kPeakRoomTextBlockNames[6] = {D_004674F8, D_00467508, D_00467518, D_00467528, D_00467538, 0};
const char* kPeakRoomModelNames[6] = {D_004A1F48, D_004A1F50, D_004A1F58, D_004A1F60, D_004A1F68, 0};
const char* kPeakRoomModelBackNames[6] = {D_00467548, D_00467558, D_00467568, D_00467578, D_00467588, 0};
const char* kPeakRoomCheckNames[6] = {D_004A1F70, D_004A1F78, D_004A1F80, D_004A1F88, D_004A1F90, 0};
const char* kPeakRoomNoCheckNames[10] = {D_00467598, D_004675A8, D_004675B8, D_004675C8, D_004675D8, 0, D_004675E8, D_004675F8, D_00467608, D_00467618};
const char* kPeakRoomEventNames[4] = {D_004A1F98, D_00467628, D_004A1FA0, D_00467638};
const char* kPeakRoomTrophyNames[4] = {D_004675E8, D_004675F8, D_00467608, D_00467618};
const char* kTrophyRoomTrophyNames[6] = {D_004A1FB8, D_004A1FC0, D_004A1FC8, D_004A1FD0, D_004A1FD8, D_004A1FE0};
const char* kTrophyRoomTextBlockNames[6] = {D_004674F8, D_00467508, D_00467518, D_00467528, D_00467538, D_004676B8};
#endif

INCLUDE_ASM("fe/festaterewards", getNumMedals__Fii);
#ifdef SKIP_ASM
extern tEventLocationInfo gMedalsInfo[3][4][5];
// The tint given to the selected reward icon (PSP name).
extern tARGB gSelectedColour;
// The tint given to the icons of a gallery row (PSP name).
extern tARGB gUnselectedColour;

int getNumMedals(int a, int b)
{
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (gMedalsInfo[a][b][i].mGameEvent >= 0) {
            count++;
        } else {
            break;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("fe/festaterewards", setChallengeName__FP7cUITextiii);
#ifdef SKIP_ASM
// Writes one trophy medal's challenge name into the text.
void setChallengeName(cUIText* text, int peak, int trophy, int medal)
{
    if (trophy == 3) {
        text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNEarnings"));
    } else if (trophy == 2) {
        if (medal == 0) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNCollectibles"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_TITLEBigChallenges"));
        }
    } else {
        cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        int gameEvent = gMedalsInfo[peak][trophy][medal].mGameEvent;
        int location = gMedalsInfo[peak][trophy][medal].mLocationID;
        if (gameEvent == kGAMEEVENT_RIVALTIME) {
            unsigned short string[200];
            unsigned short format[32];
            if (peak == 0) {
                strcpy(format, "Happiness %s");
            } else if (peak == 1) {
                strcpy(format, "Ruthless %s");
            } else if (peak == 2) {
                strcpy(format, "Throne %s");
            }
            sprintf(string, format, SSXApp->FELocale->getStringByHash(GetHashValue32("kT_cmnRaceCaps")));
            text->setUnicodeString(string);
        } else if (gameEvent == kGAMEEVENT_RIVALPOINTS) {
            if (peak == 0) {
                text->setAsciiString("Happiness Jam");
            } else if (peak == 1) {
                text->setAsciiString("Ruthless Jam");
            } else if (peak == 2) {
                text->setAsciiString("Throne Jam");
            }
        } else if (gameEvent == kGAMEEVENT_TIME_PEAK1) {
            text->setUnicodeStringByID(GetHashValue32("kT_EventPk1Race"));
        } else if (gameEvent == kGAMEEVENT_TIME_PEAK2) {
            text->setUnicodeStringByID(GetHashValue32("kT_EventPk2Race"));
        } else if (gameEvent == kGAMEEVENT_TIME_PEAK3) {
            text->setUnicodeStringByID(GetHashValue32("kT_EventAllPeakRace"));
        } else if (gameEvent == kGAMEEVENT_POINTS_PEAK1) {
            text->setUnicodeStringByID(GetHashValue32("kT_EventPk1Jam"));
        } else if (gameEvent == kGAMEEVENT_POINTS_PEAK2) {
            text->setUnicodeStringByID(GetHashValue32("kT_EventPk2Jam"));
        } else if (gameEvent == kGAMEEVENT_POINTS_PEAK3) {
            text->setUnicodeStringByID(GetHashValue32("kT_EventAllPeakJam"));
        } else {
            text->setAsciiString(newRace->getLocationName(location));
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", setChallengeStats__FP7cUITextiiiii);
#ifdef SKIP_ASM
// Formats one trophy medal's statistics into the text.
void setChallengeStats(cUIText* text, int userNum, int character, int peak, int trophy, int medal)
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    if (trophy == 3) {
        cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
        int money = econ->getTotalMoneyEarned(userNum, static_cast<eBECharacters>(character));
        unsigned short string[104];
        unsigned short value[104];
        unsigned short* format = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_CMNYouEarnedNum"));
        sprintf(value, "%S", getDollarString(money));
        if (format) {
            sprintf(string, format, value);
            text->setUnicodeString(string);
        }
    } else if (trophy == 2) {
        cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
        if (medal == 0) {
            int total = mission->getTotalCollectForPeak(static_cast<eBEPeakID>(peak));
            int count = mission->getCollectiblesForPeak(userNum, static_cast<eBECharacters>(character),
                                               static_cast<eBEPeakID>(peak));
            unsigned short* format = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_CMNColllectNum"));
            if (format) {
                unsigned short string[104];
                sprintf(string, format, count, total);
                text->setUnicodeString(string);
            }
        } else {
            int total = mission->getNumberMissionsOnPeak(static_cast<eBEPeakID>(peak));
            int count = mission->getNumberCompletedMissionsOnPeakByChar(userNum,
                                                                        static_cast<eBECharacters>(character),
                                                                        static_cast<eBEPeakID>(peak));
            unsigned short* format = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_CMNChalCompNum"));
            if (format) {
                unsigned short string[104];
                sprintf(string, format, count, total);
                text->setUnicodeString(string);
            }
        }
    } else if (trophy == 0) {
        int location = gMedalsInfo[peak][trophy][medal].mLocationID;
        unsigned int time = reward->getTrackHighScore(userNum, character, gMedalsInfo[peak][trophy][medal].mGameEvent, location);
        unsigned short string[104];
        char value[208];
        int minutes = time / 60;
        int seconds = time % 60;
        sprintf(value, "%02.0f:%02.0f", static_cast<float>(minutes), static_cast<float>(seconds));
        unsigned short* format = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_OVRCMNYourBestTime"));
        if (format) {
            sprintf(string, format, value);
            text->setUnicodeString(string);
        }
    } else if (trophy == 1) {
        int location = gMedalsInfo[peak][trophy][medal].mLocationID;
        int score = reward->getTrackHighScore(userNum, character, gMedalsInfo[peak][trophy][medal].mGameEvent, location);
        unsigned short* format = SSXApp->FELocale->getStringByHash(GetHashValue32("kT_OVRCMNYourBestScore"));
        if (format) {
            unsigned short string[104];
            sprintf(string, format, score);
            text->setUnicodeString(string);
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", getChallengeMedal__Fiiiii);
#ifdef SKIP_ASM
int getChallengeMedal(int userNum, int character, int peak, int trophy, int medal)
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    if (trophy == 2) {
        if (medal == 0) {
            return reward->getCollectiblesMedal(userNum, character, peak);
        }
        return reward->getBigChallengesMedal(userNum, character, peak);
    }
    if (trophy == 3) {
        return reward->getEarningsMedal(userNum, character, peak);
    }
    int location = gMedalsInfo[peak][trophy][medal].mLocationID;
    return reward->getTrackMedal(userNum, character, gMedalsInfo[peak][trophy][medal].mGameEvent, location);
}
#endif

INCLUDE_RODATA("fe/festaterewards", D_00466BB8);

INCLUDE_RODATA("fe/festaterewards", D_00466BD0);

INCLUDE_RODATA("fe/festaterewards", D_00466BE8);

INCLUDE_RODATA("fe/festaterewards", D_00466C00);

INCLUDE_RODATA("fe/festaterewards", D_00466C10);

INCLUDE_RODATA("fe/festaterewards", D_00466C20);

INCLUDE_RODATA("fe/festaterewards", D_00466C30);

INCLUDE_RODATA("fe/festaterewards", D_00466C40);

INCLUDE_RODATA("fe/festaterewards", D_00466C50);

INCLUDE_RODATA("fe/festaterewards", D_00466C60);

INCLUDE_RODATA("fe/festaterewards", D_00466C70);

INCLUDE_RODATA("fe/festaterewards", D_00466C80);

INCLUDE_RODATA("fe/festaterewards", D_00466C90);

INCLUDE_RODATA("fe/festaterewards", D_00466CA8);

INCLUDE_RODATA("fe/festaterewards", D_00466CB8);

INCLUDE_RODATA("fe/festaterewards", D_00466CC8);

INCLUDE_RODATA("fe/festaterewards", D_00466CE0);

INCLUDE_RODATA("fe/festaterewards", D_00466CF8);

INCLUDE_RODATA("fe/festaterewards", D_00466D10);

INCLUDE_RODATA("fe/festaterewards", D_00466D28);

INCLUDE_RODATA("fe/festaterewards", D_00466D38);

INCLUDE_RODATA("fe/festaterewards", D_00466D50);

INCLUDE_ASM("fe/festaterewards", __25cFEStateRewardGalleryBaseP9cUIEnginecbi);
#ifdef SKIP_ASM
cFEStateRewardGalleryBase::cFEStateRewardGalleryBase(cUIEngine* pEngine, char userNum, bool inStore, int rewardType)
    : cFEState(pEngine)
{
    mHashName = 47;
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    mRewardType = rewardType;
    mMaxRewardRows = 4;
    mMaxRewardColumns = 8;
    mIconsFileIndex = -2;
    mLoadingState = 0;
    mFirstVisibleRow = 0;
    mpMenu = 0;
    mpHilighter = 0;
    mHorizHilighterOffset = 0.0f;
    mVertHilighterOffset = 0.0f;
    mpSelected = 0;
    mpHelpText = 0;
    mpPageNumberText = 0;
    mpRewardNameText = 0;
    mpRewardCostText = 0;
    mpAvailableCashText = 0;
    mpNumRewards = 0;
    mpTotalRewards = 0;
    mpArrowUp = 0;
    mpArrowDown = 0;
    mNumTotalRewards = 0;
    mNumUnlockedRewards = 0;
    mNumIcons = 0;
    for (int row = 0; row < 4; row++) {
        for (int column = 0; column < 8; column++) {
            mpIcons[row][column] = 0;
            mpIconBacks[row][column] = 0;
        }
    }
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    mCharID = player->getPlayerCharID(mUserNum);
    if (inStore) {
        // The store (peak) of the hub the rider was last in (getStoreNum in the PSP build).
        switch (player->getLastHub(cBELibrary::getRiderIndex(mUserNum))) {
        case 0x11:
            mStoreNum = 1;
            break;
        case 0x12:
            mStoreNum = 1;
            break;
        case 0x13:
            mStoreNum = 2;
            break;
        case 0x14:
            mStoreNum = 2;
            break;
        case 0x15:
            mStoreNum = 3;
            break;
        default:
            mStoreNum = 1;
            break;
        }
    } else {
        mStoreNum = -1;
    }
    player->discard();
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    mMoney = econ->getMoney(mUserNum, static_cast<eBECharacters>(mCharID));
}
#endif

INCLUDE_ASM("fe/festaterewards", onCreateScreen__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("129 rewardgallery"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    for (int i = 0; i < 180; i++) {
        mIcons[i].mName[0] = 0;
        mIcons[i].mID = -1;
    }
    mNumIcons = 0;
    loadRewards();
    if (((mLoadingState >> 3) & 1) == 0) {
        loadIcons();
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onGainFocus__25cFEStateRewardGalleryBaseP8cUIState);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::onGainFocus(cUIState* pPrevState)
{
    if (mpIcons[0][0]) {
        t3Vector iconPos;
        mpIcons[0][0]->getAbsPosition(iconPos);
        if (mpHilighter) {
            t3Vector hilighterPos;
            mpHilighter->getAbsPosition(hilighterPos);
            mVertHilighterOffset = hilighterPos.Vector.Y - iconPos.Vector.Y;
            mHorizHilighterOffset = hilighterPos.Vector.X - iconPos.Vector.X;
        }
    }
    mFirstVisibleRow = 0;
    if ((mLoadingState >> 3) & 1) {
        if ((mLoadingState >> 1) & 1) {
            if (!mpSelected) {
                mpSelected = mpIcons[0][0];
            }
            updateList();
            updateHelpText(0);
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onUpdate__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::onUpdate()
{
    updateRewardsLoad();
    updateIconsLoad();
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/festaterewards", onInputBegin__25cFEStateRewardGalleryBaseP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateRewardGalleryBase::onInputBegin(cUIInput* pInput)
{
    // cUIEngine::getSoundInterface() in the PSP build: the UI's sounds, or a silent default
    cUIEngine* engine = getEngine();
    cUISoundInterface* sound = &gUISoundNull;
    if (engine->mpSound) {
        sound = engine->mpSound;
    }
    if (pInput->isPrevious()) {
        sound->playSound(3);
        for (int row = 0; row < 4; row++) {
            for (int column = 0; column < 8; column++) {
                if (mpIcons[row][column]) {
                    mpIcons[row][column]->setVisible(false);
                }
            }
        }
        mpScreen->playFrame(mpScreen->getFrameByLabel(GetHashValue32("TransitionOut")), cUIThread::kTHREAD_NORMAL);
        cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, mStoreNum >= 0);
        getEngine()->getStateStack()->push(previous);
        return true;
    }
    int selected = mpSelected ? mpSelected->getMiscData() : 0;
    int row = selected / mMaxRewardColumns;
    int column = selected % mMaxRewardColumns;
    bool moved = false;
    int firstRow = mFirstVisibleRow;
    if (pInput->isNext()) {
        int index = mFirstVisibleRow * mMaxRewardColumns + selected;
        if (mNumTotalRewards > 0) {
            if (isRewardOwned(index)) {
                if (mRewardType != 8) {
                    sound->playSound(6);
                    showReward(index);
                } else {
                    sound->playSound(4);
                }
            } else if (mStoreNum >= 0) {
                const void* reward = getReward(index);
                int storeNum = mStoreNum;
                if (storeNum == getRewardStoreNum(reward) && mMoney >= getRewardCost(reward)) {
                    sound->playSound(6);
                    showBuyPopup(index);
                } else {
                    sound->playSound(4);
                }
            } else {
                sound->playSound(4);
            }
            return true;
        }
        sound->playSound(4);
        return true;
    }
    if (pInput->isLeft()) {
        column--;
        if (column < 0) {
            column = mMaxRewardColumns - 1;
        }
        moved = true;
    } else if (pInput->isRight()) {
        column++;
        if (column >= mMaxRewardColumns ||
            (mFirstVisibleRow + row) * mMaxRewardColumns + column >= mNumTotalRewards) {
            column = 0;
        }
        moved = true;
    } else if (pInput->isUp()) {
        row--;
        if (row < 0) {
            row = mMaxRewardRows - 1;
        }
        moved = true;
    } else if (pInput->isDown()) {
        row++;
        if (row >= mMaxRewardRows || mFirstVisibleRow + row > mNumRows) {
            row = 0;
        }
        moved = true;
    } else if (pInput->isLShift1()) {
        firstRow -= mMaxRewardRows;
        if (firstRow < 0) {
            firstRow = (mNumRows - 1) / mMaxRewardRows * mMaxRewardRows;
        }
        moved = true;
    } else if (pInput->isRShift1()) {
        firstRow += mMaxRewardRows;
        if (firstRow >= mNumRows) {
            firstRow = 0;
        }
        moved = true;
    }
    if (moved) {
        int local = row * mMaxRewardColumns + column;
        int index = local + firstRow * mMaxRewardColumns;
        if (index >= mNumTotalRewards) {
            index = mNumTotalRewards - 1;
        }
        local = index - firstRow * mMaxRewardColumns;
        if (selected != local || firstRow != mFirstVisibleRow) {
            mFirstVisibleRow = firstRow;
            mpSelected = mpIcons[local / mMaxRewardColumns][local % mMaxRewardColumns];
            updateList();
            updateHelpText(index);
            if (pInput->isUp() || pInput->isDown()) {
                sound->playSound(2);
            } else {
                sound->playSound(1);
            }
            return true;
        }
        sound->playSound(4);
        return true;
    }
    return false;
}
#endif

INCLUDE_RODATA("fe/festaterewards", D_00466D88);

INCLUDE_RODATA("fe/festaterewards", D_00466DA0);

INCLUDE_RODATA("fe/festaterewards", D_00466DB0);

INCLUDE_RODATA("fe/festaterewards", D_00466DC0);

INCLUDE_RODATA("fe/festaterewards", D_00466DD8);

INCLUDE_RODATA("fe/festaterewards", D_00466DE8);

INCLUDE_RODATA("fe/festaterewards", D_00466DF8);

INCLUDE_RODATA("fe/festaterewards", D_00466E08);

INCLUDE_RODATA("fe/festaterewards", D_00466E18);

INCLUDE_RODATA("fe/festaterewards", D_00466E30);

INCLUDE_RODATA("fe/festaterewards", D_00466E40);

INCLUDE_RODATA("fe/festaterewards", D_00466E50);

INCLUDE_RODATA("fe/festaterewards", D_00466E60);

INCLUDE_RODATA("fe/festaterewards", D_00466E70);

INCLUDE_RODATA("fe/festaterewards", D_00466E88);

INCLUDE_RODATA("fe/festaterewards", D_00466EA0);

INCLUDE_RODATA("fe/festaterewards", D_00466EB0);

INCLUDE_RODATA("fe/festaterewards", D_00466EC0);

INCLUDE_RODATA("fe/festaterewards", D_00466ED0);

INCLUDE_RODATA("fe/festaterewards", D_00466EE8);

INCLUDE_RODATA("fe/festaterewards", D_00466EF8);

INCLUDE_RODATA("fe/festaterewards", D_00466F10);

INCLUDE_RODATA("fe/festaterewards", D_00466F20);

INCLUDE_RODATA("fe/festaterewards", D_00466F30);

INCLUDE_ASM("fe/festaterewards", onWidgetCreate__25cFEStateRewardGalleryBaseP8cUIThing);
#ifdef SKIP_ASM
// The widget names of the gallery's icons and their backgrounds, by row and column.

void cFEStateRewardGalleryBase::onWidgetCreate(cUIThing* pWidget)
{
    unsigned int name = pWidget->getHashName();
    if (name == GetHashValue32("helptext")) {
        mpHelpText = static_cast<cUIText*>(pWidget);
        pWidget->setVisible(false);
    } else if (name == GetHashValue32("arrow_up")) {
        mpArrowUp = pWidget;
    } else if (name == GetHashValue32("arrow_down")) {
        mpArrowDown = pWidget;
    } else if (name == GetHashValue32("orange select bar")) {
        mpHilighter = pWidget;
        pWidget->setVisible(false);
    } else if (name == GetHashValue32("max_rewards")) {
        mpTotalRewards = static_cast<cUIText*>(pWidget);
        char value[16];
        sprintf(value, "%d", mNumTotalRewards);
        mpTotalRewards->setAsciiString(value);
    } else if (name == GetHashValue32("num_rewards")) {
        mpNumRewards = static_cast<cUIText*>(pWidget);
        char value[16];
        sprintf(value, "%d", mNumUnlockedRewards);
        mpNumRewards->setAsciiString(value);
    } else if (name == GetHashValue32("slash")) {
        static_cast<cUIText*>(pWidget)->setAsciiString("/");
    } else if (name == GetHashValue32("Menu0000")) {
        mpMenu = pWidget;
    } else if (name == GetHashValue32("Poster icon")) {
        cUIIcon* icon = static_cast<cUIIcon*>(pWidget);
        switch (mRewardType) {
        case 3:
            icon->setElement(getEngine()->getElement(GetHashValue32("poster icon")));
            break;
        case 4:
            icon->setElement(getEngine()->getElement(GetHashValue32("trading card icon")));
            break;
        case 5:
            icon->setElement(getEngine()->getElement(GetHashValue32("art icon")));
            break;
        case 6:
            icon->setElement(getEngine()->getElement(GetHashValue32("video icon")));
            break;
        case 7:
            icon->setElement(getEngine()->getElement(GetHashValue32("toys icon")));
            break;
        }
    } else if (name == GetHashValue32("screentitle")) {
        cUIText* text = static_cast<cUIText*>(pWidget);
        switch (mRewardType) {
        case 3:
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNPosters"));
            break;
        case 4:
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNTradeCard"));
            break;
        case 5:
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNArt"));
            break;
        case 6:
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNVideos"));
            break;
        case 7:
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNToys"));
            break;
        case 8:
            text->setUnicodeStringByID(GetHashValue32("kT_TITLECheatCharacter"));
            break;
        }
    } else if (name == GetHashValue32("Page of text")) {
        mpPageNumberText = static_cast<cUIText*>(pWidget);
        mpPageNumberText->setAsciiString("");
    } else if (name == GetHashValue32("reward name colon")) {
        cUIText* text = static_cast<cUIText*>(pWidget);
        if (mRewardType == 3) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNPosterColon"));
        } else if (mRewardType == 4) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNCardColon"));
        } else if (mRewardType == 5) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNArtColon"));
        } else if (mRewardType == 6) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNVideoColon"));
        } else if (mRewardType == 7) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNToyColon"));
        } else if (mRewardType == 8) {
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNCheatCharColon"));
        }
    } else if (name == GetHashValue32("reward name")) {
        mpRewardNameText = static_cast<cUIText*>(pWidget);
        mpRewardNameText->setAsciiString("");
    } else if (name == GetHashValue32("reward cost")) {
        mpRewardCostText = static_cast<cUIText*>(pWidget);
        mpRewardCostText->setAsciiString("");
    } else if (name == GetHashValue32("you have amount")) {
        mpAvailableCashText = static_cast<cUIText*>(pWidget);
        updateAvailableCash();
    } else {
        for (int row = 0; row < mMaxRewardRows; row++) {
            for (int column = 0; column < mMaxRewardColumns; column++) {
                if (name == GetHashValue32(kGalleryIconNames[row][column])) {
                    pWidget->setMiscData(row * mMaxRewardColumns + column);
                    pWidget->setVisible(false);
                    mpIcons[row][column] = static_cast<cUIIcon*>(pWidget);
                } else if (name == GetHashValue32(kGalleryBackgroundNames[row][column])) {
                    mpIconBacks[row][column] = pWidget;
                    pWidget->setVisible(false);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onPopupEvent__25cFEStateRewardGalleryBaseP8cUIStateUi);
#ifdef SKIP_ASM
// Popup events 0x15 and 0x16; hash name 7 is the buy popup.
void cFEStateRewardGalleryBase::onPopupEvent(cUIState* pPopup, unsigned int Event)
{
    switch (Event) {
    case 0x15:
        if (pPopup->getHashName() != 7) {
            setVisible(false);
        }
        break;
    case 0x16:
        if (!isVisible()) {
            setVisible(true);
        }
        if (pPopup->getHashName() == 7 && static_cast<cUIStateBuyPopup*>(pPopup)->mAccept) {
            buyReward(mFirstVisibleRow * mMaxRewardColumns + mpSelected->getMiscData());
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconID__25cFEStateRewardGalleryBasePCc);
#ifdef SKIP_ASM
int cFEStateRewardGalleryBase::getIconID(const char* name)
{
    for (int i = 0; i < mNumIcons; i++) {
        if (strcmp(mIcons[i].mName, name) == 0) {
            return mIcons[i].mID;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festaterewards", loadIcons__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::loadIcons()
{
    cFEBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    if (getIconsFileName()) {
        mIconsFileIndex = files->requestFile(mCharID, getIconsFileName(), 9, 1, 0);
        mLoadingState = (mLoadingState & ~8) | 4;
    } else {
        mLoadingState = (mLoadingState | 8) & ~4;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateIconsLoad__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::updateIconsLoad()
{
    if (((mLoadingState >> 3) & 1) == 0) {
        cFEBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
        if (files->isLoaded(mCharID, mIconsFileIndex)) {
            allocIcons(static_cast<tShapeFile*>(files->getData(mCharID, mIconsFileIndex)));
            files->releaseFile(mCharID, mIconsFileIndex);
            mIconsFileIndex = -1;
            mLoadingState = (mLoadingState & ~4) | 8;
            if ((mLoadingState >> 1) & 1) {
                mpSelected = mpIcons[0][0];
                updateList();
                updateHelpText(0);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", allocIcons__25cFEStateRewardGalleryBaseP10tShapeFile);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::allocIcons(tShapeFile* file)
{
    if (!file) {
        mNumIcons = 0;
    } else {
        mNumIcons = file->ImageCount;
        for (int i = 0; i < mNumIcons; i++) {
            SHAPE_name(file, i, mIcons[i].mName);
            mIcons[i].mName[4] = 0;
            mIcons[i].mID = cGraphicsMan::TheGraphicsMan->AddTexture(
                static_cast<SHAPE*>(INLINESHAPE_pointer(file, i)), mIcons[i].mName, GM_TEXTYPE_DYNAMIC,
                true, -1);
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", purgeIcons__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::purgeIcons()
{
    for (int i = 0; i < mNumIcons; i++) {
        if (mIcons[i].mID >= 0) {
            cGraphicsMan::TheGraphicsMan->RemoveTexture(mIcons[i].mID);
        }
        mIcons[i].mID = -1;
        mIcons[i].mName[0] = 0;
    }
    if (mIconsFileIndex >= 0) {
        SSXApp->m_pAptFE->mBoltFiles.releaseFile(mCharID, mIconsFileIndex);
        mIconsFileIndex = -1;
    }
    mLoadingState &= ~8;
}
#endif

INCLUDE_ASM("fe/festaterewards", loadRewards__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::loadRewards()
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    if (!reward->isRewardsLoaded()) {
        mLoadingState = (mLoadingState & ~2) | 1;
        reward->loadRewards();
    } else {
        mLoadingState = (mLoadingState & ~1) | 2;
        allocRewards();
        mNumRows = (mNumTotalRewards + mMaxRewardColumns - 1) / mMaxRewardColumns;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateRewardsLoad__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::updateRewardsLoad()
{
    if (((mLoadingState >> 1) & 1) == 0) {
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        if (reward->isRewardsLoaded()) {
            mLoadingState = (mLoadingState & ~1) | 2;
            allocRewards();
            mNumRows = (mNumTotalRewards + mMaxRewardColumns - 1) / mMaxRewardColumns;
            if ((mLoadingState >> 3) & 1) {
                mpSelected = mpIcons[0][0];
                updateList();
                updateHelpText(0);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", buyReward__25cFEStateRewardGalleryBasei);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::buyReward(int rIndex)
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    reward->buyReward(mUserNum, mCharID, mRewardType, rIndex, true);
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    mMoney = econ->getMoney(mUserNum, static_cast<eBECharacters>(mCharID));
    updateRewardInfo();
    updateHelpText(rIndex);
    updateAvailableCash();
    updateHighlither();
}
#endif

INCLUDE_ASM("fe/festaterewards", showReward__25cFEStateRewardGalleryBasei);
#ifdef SKIP_ASM
// Opens the selected reward in a popup: a picture preview, or a player for a video.
void cFEStateRewardGalleryBase::showReward(int rIndex)
{
    cUIState* popup = 0;
    const void* reward = getReward(rIndex);
    switch (mRewardType) {
    case 3:
    case 4:
    case 5:
    case 7: {
        cFEStatePreviewReward* preview =
            new ("cFEStatePreviewReward", 0, 0) cFEStatePreviewReward(getEngine(), this, mUserNum);
        popup = preview;
        preview->setReward(mRewardType, reward);
        break;
    }
    case 6: {
        cFEStateVideoPlayer* player =
            new ("cFEStateVideoPlayer", 0, 0) cFEStateVideoPlayer(getEngine(), this, mUserNum);
        popup = player;
        player->setVideoSourceFiles(static_cast<const tVideoInfo*>(reward)->mpVideoFileName, 0);
        break;
    }
    }
    if (popup) {
        getEngine()->getStateStack()->pushPopup(popup);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", showBuyPopup__25cFEStateRewardGalleryBasei);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::showBuyPopup(int rIndex)
{
    const void* reward = getReward(rIndex);
    cUIStateBuyPopup* popup = new ("cUIStateBuyPopup", 0, 0) cUIStateBuyPopup(getEngine(), this, mUserNum);
    const char* name = getRewardName(reward);
    int cost = getRewardCost(reward);
    popup->mInfo.initBuyReward(mRewardType, name, cost, mMoney);
    getEngine()->getStateStack()->pushPopup(popup);
}
#endif

INCLUDE_ASM("fe/festaterewards", isRewardOwned__25cFEStateRewardGalleryBasei);
#ifdef SKIP_ASM
bool cFEStateRewardGalleryBase::isRewardOwned(int rIndex)
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    return reward->isRewardOwned(mUserNum, mCharID, mRewardType, rIndex);
}
#endif

INCLUDE_ASM("fe/festaterewards", updateHelpText__25cFEStateRewardGalleryBasei);
#ifdef SKIP_ASM
// The help line under the gallery: what selecting the reward does, or why it can't be bought here.
void cFEStateRewardGalleryBase::updateHelpText(int rIndex)
{
    if (!mpHelpText) {
        return;
    }
    mpHelpText->setVisible(false);
    const void* reward = getReward(rIndex);
    if (!reward) {
        return;
    }
    int storeNum = getRewardStoreNum(reward);
    mpHelpText->setVisible(true);
    if (mRewardType == 8) {
        if (isRewardOwned(rIndex)) {
            mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPSelectCheatChar"));
        } else if (storeNum < 0) {
            mpHelpText->setUnicodeStringByID(
                GetHashValue32(static_cast<const tCheatCharInfo*>(reward)->mpHelpStringID));
        } else if (mStoreNum >= 0) {
            if (storeNum != mStoreNum) {
                if (storeNum == 1) {
                    mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPBuyInPeak1"));
                } else if (storeNum == 2) {
                    mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPBuyInPeak2"));
                } else {
                    mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPBuyInPeak3"));
                }
            } else if (getRewardCost(reward) > mMoney) {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPSaveCashItem"));
            } else {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPBuyItem"));
            }
        } else {
            mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPBuyInCTM"));
        }
    } else {
        if (isRewardOwned(rIndex)) {
            mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPViewItem"));
        } else if (mStoreNum >= 0) {
            if (storeNum != mStoreNum) {
                if (storeNum == 1) {
                    mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPBuyInPeak1"));
                } else if (storeNum == 2) {
                    mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPBuyInPeak2"));
                } else {
                    mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPBuyInPeak3"));
                }
            } else if (getRewardCost(reward) > mMoney) {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPSaveCashItem"));
            } else {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPBuyItem"));
            }
        } else {
            mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPBuyInCTM"));
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateRow__25cFEStateRewardGalleryBasei);
#ifdef SKIP_ASM
// Draws one visible row: each owned reward's picture, otherwise a dollar sign where it can be bought here
// and a question mark where it can't.
void cFEStateRewardGalleryBase::updateRow(int rowNum)
{
    int index = (mFirstVisibleRow + rowNum) * mMaxRewardColumns;
    for (int i = 0; i < mMaxRewardColumns; i++, index++) {
        if (index < mNumTotalRewards) {
            mpIcons[rowNum][i]->setVisible(true);
            mpIconBacks[rowNum][i]->setVisible(true);
            if (isRewardOwned(index)) {
                int textureID = getIconID(index);
                if (textureID >= 0) {
                    mpIcons[rowNum][i]->setTexture(textureID);
                } else {
                    const cTextureElement* element = getTextureElement(index);
                    if (element) {
                        mpIcons[rowNum][i]->setElement(element);
                    }
                }
            } else {
                const void* reward = getReward(index);
                const cTextureElement* element;
                if (mStoreNum >= 0 && getRewardStoreNum(reward) == mStoreNum) {
                    element = getEngine()->getElement(GetHashValue32("dollar sign"));
                } else {
                    element = getEngine()->getElement(GetHashValue32("questmark"));
                }
                mpIcons[rowNum][i]->setElement(element);
            }
            mpIcons[rowNum][i]->setColour(gUnselectedColour);
        } else {
            mpIcons[rowNum][i]->setVisible(false);
            mpIconBacks[rowNum][i]->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateList__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
// Redraws every visible row and the counters.
void cFEStateRewardGalleryBase::updateList()
{
    for (int i = 0; i < mMaxRewardRows; i++) {
        updateRow(i);
    }
    updateArrows();
    updateHighlither();
    updateCounter();
    updatePageNumber();
    updateRewardInfo();
}
#endif

INCLUDE_ASM("fe/festaterewards", updatePageNumber__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
// Writes the "page x of y" line (blank without the localised format) and shows the shoulder button prompts
// when there is more than one page.
void cFEStateRewardGalleryBase::updatePageNumber()
{
    if (mpPageNumberText) {
        cUILocaleInterface* locale = mpScreen->getEngine()->getLocaleInterface();
        if (locale) {
            unsigned short* format = locale->getStringByHash(GetHashValue32("kT_OVRCMNPageOf"));
            if (format) {
                unsigned short text[104];
                int numPages = (mNumRows + mMaxRewardRows - 1) / mMaxRewardRows;
                int page = (mFirstVisibleRow + mMaxRewardRows - 1) / mMaxRewardRows + 1;
                sprintf(text, format, page, numPages);
                mpPageNumberText->setUnicodeString(text);
                cUIThing* prompt = mpScreen->getObjectByHashName(GetHashValue32("R1_ps2"));
                if (prompt) {
                    prompt->setVisible(numPages >= 2);
                }
                prompt = mpScreen->getObjectByHashName(GetHashValue32("L1_ps2"));
                if (prompt) {
                    prompt->setVisible(numPages >= 2);
                }
                return;
            }
        }
        mpPageNumberText->setAsciiString("");
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateRewardInfo__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::updateRewardInfo()
{
    if (!mpSelected) {
        if (mpRewardNameText) {
            mpRewardNameText->setAsciiString("");
        }
        if (mpRewardCostText) {
            mpRewardCostText->setAsciiString("");
        }
    } else {
        int index = mFirstVisibleRow * mMaxRewardColumns + mpSelected->getMiscData();
        const void* reward = getReward(index);
        if (mpRewardNameText) {
            mpRewardNameText->setAsciiString(getRewardName(reward));
        }
        if (mpRewardCostText) {
            int cost = getRewardCost(reward);
            if (cost > 0 && !isRewardOwned(index)) {
                mpRewardCostText->setAsciiString(getDollarString(cost));
            } else {
                mpRewardCostText->setAsciiString("");
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateAvailableCash__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::updateAvailableCash()
{
    if (mpAvailableCashText) {
        mpAvailableCashText->setAsciiString(getDollarString(mMoney));
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateCounter__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::updateCounter()
{
    char text[32];
    if (mpTotalRewards) {
        sprintf(text, "%d", mNumUnlockedRewards);
        mpTotalRewards->setAsciiString(text);
    }
    if (mpNumRewards) {
        sprintf(text, "%d", mNumTotalRewards);
        mpNumRewards->setAsciiString(text);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateHighlither__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
// Moves the highlighter onto the selected icon, shows the reward's picture there if it is owned and tints it.
void cFEStateRewardGalleryBase::updateHighlither()
{
    if (mpHilighter) {
        if (mpSelected) {
            t3Vector iconPos;
            t3Vector position;
            mpSelected->getAbsPosition(iconPos);
            mpHilighter->getAbsPosition(position);
            position.Vector.Y = iconPos.Vector.Y + mVertHilighterOffset;
            position.Vector.X = iconPos.Vector.X + mHorizHilighterOffset;
            mpHilighter->setPosition(position);
            mpHilighter->setVisible(true);
        } else {
            mpHilighter->setVisible(false);
        }
    }
    if (mpSelected) {
        int index = mFirstVisibleRow * mMaxRewardColumns + mpSelected->getMiscData();
        if (isRewardOwned(index)) {
            int textureID = getIconID(index);
            if (textureID < 0) {
                mpSelected->setElement(getTextureElement(index));
            } else {
                mpSelected->setTexture(textureID);
            }
        }
        mpSelected->setColour(gSelectedColour);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateArrows__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::updateArrows()
{
    if (mpArrowUp) {
        mpArrowUp->setVisible(mFirstVisibleRow > 0);
    }
    if (mpArrowDown) {
        mpArrowDown->setVisible(mFirstVisibleRow + mMaxRewardRows < mNumRows);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", __28cFEStateRewardGalleryPostersP9cUIEnginecb);
#ifdef SKIP_ASM
cFEStateRewardGalleryPosters::cFEStateRewardGalleryPosters(cUIEngine* engine, char userNum, bool inStore)
    : cFEStateRewardGalleryBase(engine, userNum, inStore, 3)
{
    mNumTotalRewards = 0;
    mpDBPosters = 0;
    for (int i = 0; i < 43; i++) {
        mpPosters[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconsFileName__28cFEStateRewardGalleryPosters);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryPosters::getIconsFileName()
{
    return "data/char/rwrdps2.big|poster_icon.ssh";
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconID__28cFEStateRewardGalleryPostersi);
#ifdef SKIP_ASM
int cFEStateRewardGalleryPosters::getIconID(int index)
{
    char name[5];
    strncpy(name, mpPosters[index]->mpIconName, 4);
    name[4] = 0;
    return cFEStateRewardGalleryBase::getIconID(name);
}
#endif

INCLUDE_ASM("fe/festaterewards", allocRewards__28cFEStateRewardGalleryPosters);
#ifdef SKIP_ASM
void cFEStateRewardGalleryPosters::allocRewards()
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    int num = reward->getTotalNumPosters();
    mNumTotalRewards = 0;
    mpDBPosters = cBERewardInterface::getDB()->mpPosters;
    for (int i = 0; i < num; i++) {
        mpPosters[mNumTotalRewards++] = &mpDBPosters[i];
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", purgeRewards__28cFEStateRewardGalleryPosters);
#ifdef SKIP_ASM
void cFEStateRewardGalleryPosters::purgeRewards()
{
    mNumTotalRewards = 0;
    mpDBPosters = 0;
    for (int i = 0; i < 43; i++) {
        mpPosters[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", __33cFEStateRewardGalleryTradingCardsP9cUIEnginecb);
#ifdef SKIP_ASM
cFEStateRewardGalleryTradingCards::cFEStateRewardGalleryTradingCards(cUIEngine* engine, char userNum, bool inStore)
    : cFEStateRewardGalleryBase(engine, userNum, inStore, 4)
{
    mpDBTradingCards = 0;
    for (int i = 0; i < 116; i++) {
        mpTradingCards[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconsFileName__33cFEStateRewardGalleryTradingCards);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryTradingCards::getIconsFileName()
{
    return "data/char/rwrdps2.big|tradingcard_icon.ssh";
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconID__33cFEStateRewardGalleryTradingCardsi);
#ifdef SKIP_ASM
int cFEStateRewardGalleryTradingCards::getIconID(int index)
{
    char name[5];
    strncpy(name, mpTradingCards[index]->mpIconName, 4);
    name[4] = 0;
    return cFEStateRewardGalleryBase::getIconID(name);
}
#endif

INCLUDE_ASM("fe/festaterewards", allocRewards__33cFEStateRewardGalleryTradingCards);
#ifdef SKIP_ASM
void cFEStateRewardGalleryTradingCards::allocRewards()
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    int num = reward->getTotalNumTradingCards();
    mNumTotalRewards = 0;
    mpDBTradingCards = cBERewardInterface::getDB()->mpTradingCards;
    for (int i = 0; i < num; i++) {
        mpTradingCards[mNumTotalRewards++] = &mpDBTradingCards[i];
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", purgeRewards__33cFEStateRewardGalleryTradingCards);
#ifdef SKIP_ASM
void cFEStateRewardGalleryTradingCards::purgeRewards()
{
    mNumTotalRewards = 0;
    mpDBTradingCards = 0;
    for (int i = 0; i < 116; i++) {
        mpTradingCards[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", __32cFEStateRewardGalleryConceptArtsP9cUIEnginecb);
#ifdef SKIP_ASM
cFEStateRewardGalleryConceptArts::cFEStateRewardGalleryConceptArts(cUIEngine* engine, char userNum, bool inStore)
    : cFEStateRewardGalleryBase(engine, userNum, inStore, 5)
{
    mpDBConceptArts = 0;
    for (int i = 0; i < 100; i++) {
        mpConceptArts[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconsFileName__32cFEStateRewardGalleryConceptArts);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryConceptArts::getIconsFileName()
{
    return "data/char/rwrdps2.big|gallery_icon.ssh";
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconID__32cFEStateRewardGalleryConceptArtsi);
#ifdef SKIP_ASM
int cFEStateRewardGalleryConceptArts::getIconID(int index)
{
    char name[5];
    strncpy(name, mpConceptArts[index]->mpIconName, 4);
    name[4] = 0;
    return cFEStateRewardGalleryBase::getIconID(name);
}
#endif

INCLUDE_ASM("fe/festaterewards", allocRewards__32cFEStateRewardGalleryConceptArts);
#ifdef SKIP_ASM
void cFEStateRewardGalleryConceptArts::allocRewards()
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    int num = reward->getTotalNumConceptArts();
    mNumTotalRewards = 0;
    mpDBConceptArts = cBERewardInterface::getDB()->mpConceptArts;
    for (int i = 0; i < num; i++) {
        mpConceptArts[mNumTotalRewards++] = &mpDBConceptArts[i];
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", purgeRewards__32cFEStateRewardGalleryConceptArts);
#ifdef SKIP_ASM
void cFEStateRewardGalleryConceptArts::purgeRewards()
{
    mNumTotalRewards = 0;
    mpDBConceptArts = 0;
    for (int i = 0; i < 100; i++) {
        mpConceptArts[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", __27cFEStateRewardGalleryVideosP9cUIEnginecb);
#ifdef SKIP_ASM
cFEStateRewardGalleryVideos::cFEStateRewardGalleryVideos(cUIEngine* engine, char userNum, bool inStore)
    : cFEStateRewardGalleryBase(engine, userNum, inStore, 6)
{
    mpDBVideos = 0;
    for (int i = 0; i < 2; i++) {
        mpVideos[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconsFileName__27cFEStateRewardGalleryVideos);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryVideos::getIconsFileName()
{
    return "data/char/rwrdps2.big|video_icon.ssh";
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconID__27cFEStateRewardGalleryVideosi);
#ifdef SKIP_ASM
int cFEStateRewardGalleryVideos::getIconID(int index)
{
    char name[5];
    strncpy(name, mpVideos[index]->mpIconName, 4);
    name[4] = 0;
    return cFEStateRewardGalleryBase::getIconID(name);
}
#endif

INCLUDE_ASM("fe/festaterewards", allocRewards__27cFEStateRewardGalleryVideos);
#ifdef SKIP_ASM
void cFEStateRewardGalleryVideos::allocRewards()
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    int num = reward->getTotalNumVideos();
    mNumTotalRewards = 0;
    mpDBVideos = cBERewardInterface::getDB()->mpVideos;
    for (int i = 0; i < num; i++) {
        mpVideos[mNumTotalRewards++] = &mpDBVideos[i];
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", purgeRewards__27cFEStateRewardGalleryVideos);
#ifdef SKIP_ASM
void cFEStateRewardGalleryVideos::purgeRewards()
{
    mNumTotalRewards = 0;
    mpDBVideos = 0;
    for (int i = 0; i < 2; i++) {
        mpVideos[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", __25cFEStateRewardGalleryToysP9cUIEnginecb);
#ifdef SKIP_ASM
cFEStateRewardGalleryToys::cFEStateRewardGalleryToys(cUIEngine* engine, char userNum, bool inStore)
    : cFEStateRewardGalleryBase(engine, userNum, inStore, 7)
{
    mpDBToys = 0;
    for (int i = 0; i < 28; i++) {
        mpToys[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconsFileName__25cFEStateRewardGalleryToys);
#ifdef SKIP_ASM
const char* cFEStateRewardGalleryToys::getIconsFileName()
{
    return "data/char/rwrdps2.big|toy_icon.ssh";
}
#endif

INCLUDE_ASM("fe/festaterewards", getIconID__25cFEStateRewardGalleryToysi);
#ifdef SKIP_ASM
int cFEStateRewardGalleryToys::getIconID(int index)
{
    char name[5];
    strncpy(name, mpToys[index]->mpIconName, 4);
    name[4] = 0;
    return cFEStateRewardGalleryBase::getIconID(name);
}
#endif

INCLUDE_ASM("fe/festaterewards", allocRewards__25cFEStateRewardGalleryToys);
#ifdef SKIP_ASM
void cFEStateRewardGalleryToys::allocRewards()
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    int num = reward->getTotalNumToys();
    mNumTotalRewards = 0;
    mpDBToys = cBERewardInterface::getDB()->mpToys;
    for (int i = 0; i < num; i++) {
        mpToys[mNumTotalRewards++] = &mpDBToys[i];
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", purgeRewards__25cFEStateRewardGalleryToys);
#ifdef SKIP_ASM
void cFEStateRewardGalleryToys::purgeRewards()
{
    mNumTotalRewards = 0;
    mpDBToys = 0;
    for (int i = 0; i < 28; i++) {
        mpToys[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", __31cFEStateRewardGalleryCheatCharsP9cUIEnginecb);
#ifdef SKIP_ASM
cFEStateRewardGalleryCheatChars::cFEStateRewardGalleryCheatChars(cUIEngine* engine, char userNum, bool inStore)
    : cFEStateRewardGalleryBase(engine, userNum, inStore, 8)
{
    mpDBCheatChars = 0;
    for (int i = 0; i < 28; i++) {
        mpCheatChars[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", allocRewards__31cFEStateRewardGalleryCheatChars);
#ifdef SKIP_ASM
void cFEStateRewardGalleryCheatChars::allocRewards()
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    int num = reward->getTotalNumCheatChars();
    mNumTotalRewards = 0;
    mpDBCheatChars = cBERewardInterface::getDB()->mpCheatChars;
    for (int i = 0; i < num; i++) {
        mpCheatChars[mNumTotalRewards++] = &mpDBCheatChars[i];
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", purgeRewards__31cFEStateRewardGalleryCheatChars);
#ifdef SKIP_ASM
void cFEStateRewardGalleryCheatChars::purgeRewards()
{
    mNumTotalRewards = 0;
    mpDBCheatChars = 0;
    for (int i = 0; i < 28; i++) {
        mpCheatChars[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", getTextureElement__31cFEStateRewardGalleryCheatCharsi);
#ifdef SKIP_ASM
const cTextureElement* cFEStateRewardGalleryCheatChars::getTextureElement(int index)
{
    return getEngine()->getElement(GetHashValue32(mpCheatChars[index]->mpIconName));
}
#endif

INCLUDE_ASM("fe/festaterewards", __21cFEStatePreviewRewardP9cUIEngineP8cUIStatec);
#ifdef SKIP_ASM
cFEStatePreviewReward::cFEStatePreviewReward(cUIEngine* engine, cUIState* parentState, char userNum)
    : cFEState(engine, parentState)
{
    mHashName = 48;
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    for (int i = 0; i < 3; i++) {
        mpIcon[i] = 0;
        mpGroup[i] = 0;
    }
    mpReward = 0;
    mCharID = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                  ->getPlayerCharID(mUserNum);
    mRewardType = -1;
    mTextureFileIndex = -1;
    mTextureID = -1;
    mOrientation = -1;
}
#endif

INCLUDE_ASM("fe/festaterewards", _$_21cFEStatePreviewReward);
#ifdef SKIP_ASM
cFEStatePreviewReward::~cFEStatePreviewReward()
{
    if (mTextureID >= 0) {
        cGraphicsMan::TheGraphicsMan->RemoveTexture(mTextureID);
    }
    if (mTextureFileIndex >= 0) {
        SSXApp->m_pAptFE->mBoltFiles.releaseFile(mCharID, mTextureFileIndex);
    }
    mTextureFileIndex = -1;
    mTextureID = -1;
}
#endif

INCLUDE_ASM("fe/festaterewards", onCreateScreen__21cFEStatePreviewReward);
#ifdef SKIP_ASM
// The menu on this screen has its direction sound turned off.
void cFEStatePreviewReward::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("130rewardposter"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu")));
    if (menu) {
        menu->mDisableDirSound = true;
    }
}
#endif

INCLUDE_RODATA("fe/festaterewards", D_00466F78);

INCLUDE_RODATA("fe/festaterewards", D_00466F90);

INCLUDE_RODATA("fe/festaterewards", D_00466FB0);

INCLUDE_RODATA("fe/festaterewards", D_00466FC8);

INCLUDE_RODATA("fe/festaterewards", D_00466FE0);

INCLUDE_RODATA("fe/festaterewards", D_00466FF8);

INCLUDE_RODATA("fe/festaterewards", D_00467010);

INCLUDE_RODATA("fe/festaterewards", D_00467028);

INCLUDE_RODATA("fe/festaterewards", D_00467040);

INCLUDE_RODATA("fe/festaterewards", D_00467050);

INCLUDE_RODATA("fe/festaterewards", D_00467060);

INCLUDE_RODATA("fe/festaterewards", D_00467070);

INCLUDE_RODATA("fe/festaterewards", D_00467098);

INCLUDE_RODATA("fe/festaterewards", D_004670C8);

INCLUDE_RODATA("fe/festaterewards", D_004670F0);

INCLUDE_RODATA("fe/festaterewards", D_00467118);

INCLUDE_RODATA("fe/festaterewards", D_00467140);

INCLUDE_RODATA("fe/festaterewards", D_00467150);

INCLUDE_RODATA("fe/festaterewards", D_00467160);

INCLUDE_RODATA("fe/festaterewards", D_00467170);

INCLUDE_RODATA("fe/festaterewards", D_00467188);

INCLUDE_RODATA("fe/festaterewards", D_00467198);

INCLUDE_RODATA("fe/festaterewards", D_004671A8);

INCLUDE_RODATA("fe/festaterewards", D_004671C0);

INCLUDE_ASM("fe/festaterewards", onWidgetCreate__21cFEStatePreviewRewardP8cUIThing);
#ifdef SKIP_ASM
void cFEStatePreviewReward::onWidgetCreate(cUIThing* widget)
{
    if (widget == 0) {
        return;
    }
    unsigned int name = widget->getHashName();
    if (name == GetHashValue32("Poster icon")) {
        cUIIcon* icon = static_cast<cUIIcon*>(widget);
        switch (mRewardType) {
        case 3:
            icon->setElement(getEngine()->getElement(GetHashValue32("poster icon")));
            break;
        case 4:
            icon->setElement(getEngine()->getElement(GetHashValue32("trading card icon")));
            break;
        case 5:
            icon->setElement(getEngine()->getElement(GetHashValue32("art icon")));
            break;
        case 7:
            icon->setElement(getEngine()->getElement(GetHashValue32("toys icon")));
            break;
        }
    } else if (name == GetHashValue32("screentitle")) {
        cUIText* text = static_cast<cUIText*>(widget);
        switch (mRewardType) {
        case 3:
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNPosters"));
            break;
        case 4:
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNTradeCard"));
            break;
        case 5:
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNArt"));
            break;
        case 6:
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNVideo"));
            break;
        case 7:
            text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNToys"));
            break;
        }
    } else if (name == GetHashValue32("reward name")) {
        switch (mRewardType) {
        case 4:
            widget->setVisible(false);
            break;
        case 3:
        case 5:
        case 7:
            // The reward's name is the first member of every reward record.
            static_cast<cUIText*>(widget)->setAsciiString(*static_cast<const char* const*>(mpReward));
            break;
        case 6:
            break;
        }
    } else if (name == GetHashValue32("Square shape")) {
        mpGroup[0] = widget;
        widget->setVisible(false);
    } else if (name == GetHashValue32("Horizontal shape")) {
        mpGroup[1] = widget;
        widget->setVisible(false);
    } else if (name == GetHashValue32("Vertical shape")) {
        mpGroup[2] = widget;
        widget->setVisible(false);
    } else if (name == GetHashValue32("Square bitmap")) {
        mpIcon[0] = static_cast<cUIIcon*>(widget);
    } else if (name == GetHashValue32("Horizontal bitmap")) {
        mpIcon[1] = static_cast<cUIIcon*>(widget);
    } else if (name == GetHashValue32("Vertical bitmap")) {
        mpIcon[2] = static_cast<cUIIcon*>(widget);
    }
    if (mOrientation >= 0 && mpIcon[mOrientation] && mpGroup[mOrientation]) {
        mpIcon[mOrientation]->setTexture(mTextureID);
        mpGroup[mOrientation]->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetMenu__21cFEStatePreviewRewardP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStatePreviewReward::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg)
{
    switch (event) {
    case cUIMenu::kONNEXT:
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festaterewards", onUpdate__21cFEStatePreviewReward);
#ifdef SKIP_ASM
void cFEStatePreviewReward::onUpdate()
{
    if (mTextureFileIndex >= 0) {
        updateTextureLoad();
    }
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/festaterewards", onInputBegin__21cFEStatePreviewRewardP8cUIInput);
#ifdef SKIP_ASM
bool cFEStatePreviewReward::onInputBegin(cUIInput* input)
{
    if (input->isPrevious()) {
        // cUIEngine::getSoundInterface() in the PSP build: the UI's sounds, or a silent default
        cUIEngine* engine = getEngine();
        cUISoundInterface* sound = engine->mpSound ? engine->mpSound : &gUISoundNull;
        if (sound) {
            sound->playSound(3);
        }
        for (int i = 0; i < 3; i++) {
            if (mpIcon[i]) {
                mpIcon[i]->setVisible(false);
            }
        }
        mpScreen->playFrame(mpScreen->getFrameByLabel(GetHashValue32("TransitionOut")), cUIThread::kTHREAD_NORMAL);
        getEngine()->getStateStack()->pop(1);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festaterewards", setReward__21cFEStatePreviewRewardiPCv);
#ifdef SKIP_ASM
// Reward types 3, 4, 5 and 7 are pictures. Which picture struct goes with which type value is inferred from their
// order (no PSP evidence); all four share one layout, so the code is the same either way.
void cFEStatePreviewReward::setReward(int rewardType, const void* reward)
{
    mRewardType = rewardType;
    mpReward = reward;
    switch (rewardType) {
    case 3:
        loadTexture(static_cast<const tPosterInfo*>(reward)->mpTextureFileName);
        break;
    case 4:
        loadTexture(static_cast<const tTradingCardInfo*>(reward)->mpTextureFileName);
        break;
    case 5:
        loadTexture(static_cast<const tConceptArtInfo*>(reward)->mpTextureFileName);
        break;
    case 7:
        loadTexture(static_cast<const tToyInfo*>(reward)->mpTextureFileName);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", loadTexture__21cFEStatePreviewRewardPCc);
#ifdef SKIP_ASM
void cFEStatePreviewReward::loadTexture(const char* textureFileName)
{
    mTextureFileIndex = SSXApp->m_pAptFE->mBoltFiles.requestFile(mCharID, textureFileName, 9, 1, 0);
}
#endif

INCLUDE_ASM("fe/festaterewards", updateTextureLoad__21cFEStatePreviewReward);
#ifdef SKIP_ASM
void cFEStatePreviewReward::updateTextureLoad()
{
    cFEBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    if (files->isLoaded(mCharID, mTextureFileIndex)) {
        tShapeFile* file = static_cast<tShapeFile*>(files->getData(mCharID, mTextureFileIndex));
        SHAPE* shape = static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0));
        int width = shape->width;
        int height = shape->height;
        if (height < width) {
            mOrientation = 1;
        } else if (width < height) {
            mOrientation = 2;
        } else {
            mOrientation = 0;
        }
        char name[16];
        SHAPE_name(file, 0, name);
        name[4] = 0;
        mTextureID = cGraphicsMan::TheGraphicsMan->AddTexture(shape, name, GM_TEXTYPE_DYNAMIC, true, -1);
        files->releaseFile(mCharID, mTextureFileIndex);
        mTextureFileIndex = -1;
        if (mpIcon[mOrientation] && mpGroup[mOrientation]) {
            mpIcon[mOrientation]->setTexture(mTextureID);
            mpGroup[mOrientation]->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", __19cFEStateVideoPlayerP9cUIEngineP8cUIStatec);
#ifdef SKIP_ASM
cFEStateVideoPlayer::cFEStateVideoPlayer(cUIEngine* engine, cUIState* parentState, char userNum)
    : cFEState(engine, parentState)
{
    mUserNum = userNum;
    mVideoFileName[0] = 0;
    mAudioFileName[0] = 0;
    mUpdatedOnce = false;
    mRenderOnce = false;
    mStopPending = false;
    mpMoviePlayer = 0;
    setHashName(6); // retail stores the number 6, not a hash
    mInterruptible = true;
    // Retail forms both buffer addresses before the call.
    const char* videoFileName = mVideoFileName;
    const char* audioFileName = mAudioFileName;
    mOptions.SetDefaults();
    mOptions.sVideoFileName = videoFileName;
    mOptions.sAudioFileName = audioFileName;
}
#endif

INCLUDE_ASM("fe/festaterewards", _$_19cFEStateVideoPlayer);
#ifdef SKIP_ASM
cFEStateVideoPlayer::~cFEStateVideoPlayer()
{
    if (mpMoviePlayer) {
        delete mpMoviePlayer;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onCreateScreen__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::onCreateScreen()
{
    mpMoviePlayer = new ("MoviePlayer", 0, 0) cMoviePlayer;
    Start();
}
#endif

INCLUDE_ASM("fe/festaterewards", onDestroyScreen__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::onDestroyScreen()
{
    if (mpMoviePlayer != 0) {
        delete mpMoviePlayer;
    }
    mpMoviePlayer = 0;
}
#endif

INCLUDE_ASM("fe/festaterewards", onRender2D__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::onRender2D()
{
    if (mpMoviePlayer != 0) {
        mRenderOnce = true;
        mpMoviePlayer->asyncRender(false);
    }
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/festaterewards", onUpdate__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::onUpdate()
{
    if (mpMoviePlayer != 0) {
        mUpdatedOnce = true;
        mpMoviePlayer->asyncUpdate();
        if ((mStopPending && mRenderOnce) || mpMoviePlayer->mbMovieFinished) {
            Stop();
        }
    }
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/festaterewards", onInputBegin__19cFEStateVideoPlayerP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateVideoPlayer::onInputBegin(cUIInput* input)
{
    if (mInterruptible) {
        if (input->isNext() || input->isPrevious()) {
            mStopPending = true;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festaterewards", setVideoSourceFiles__19cFEStateVideoPlayerPCcT1);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::setVideoSourceFiles(const char* videoFileName, const char* audioFileName)
{
    strcpy(mVideoFileName, videoFileName);
    if (audioFileName) {
        strcpy(mAudioFileName, audioFileName);
    } else {
        mAudioFileName[0] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", Start__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
// Starts the movie.
void cFEStateVideoPlayer::Start()
{
    cAudioInterface::bxAudio()->GetMusicSys()->MUSIC_Pause();
    mOptions.bSoundOn = true;
    mpMoviePlayer->init(mOptions);
    mpMoviePlayer->asyncPlay();
    mRenderOnce = false;
    mUpdatedOnce = false;
}
#endif

INCLUDE_ASM("fe/festaterewards", Stop__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::Stop()
{
    MUSIC_Resume(cAudioInterface::bxAudio()->GetMusicSys());
    mStopPending = false;
    getEngine()->getStateStack()->pop(1);
}
#endif

INCLUDE_ASM("fe/festaterewards", __20cFEStateMountainRoomP9cUIEnginec);
#ifdef SKIP_ASM
cFEStateMountainRoom::cFEStateMountainRoom(cUIEngine* engine, char userNum) : cFEState(engine)
{
    mHashName = 43;
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    mpPassGroup = 0;
    mpPassIcon = 0;
    mpHelpText = 0;
    for (int i = 4; i >= 0; i--) {
        mpRaceMarkers[i] = 0;
    }
    cUIIcon** raceBackCountry = mpRaceBackCountryMarkers;
    cUIIcon** freestyleBackCountry = mpFreestyleBackCountryMarkers;
    cUIIcon** superPipe = mpSuperPipeMarkers;
    cUIIcon** bigAir = mpBigAirMarkers;
    for (int i = 2; i >= 0; i--) {
        mpSlopeStyleMarkers[i] = 0;
    }
    for (int i = 2; i >= 0; i--) {
        raceBackCountry[i] = 0;
    }
    for (int i = 2; i >= 0; i--) {
        freestyleBackCountry[i] = 0;
    }
    for (int i = 2; i >= 0; i--) {
        superPipe[i] = 0;
    }
    for (int i = 2; i >= 0; i--) {
        bigAir[i] = 0;
    }
    mpDoneElem = 0;
    mpNotDoneElem = 0;
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    mCharID = player->getPlayerCharID(mUserNum);
    // The last unlocked peak.
    for (int peak = 0; peak < 3; peak++) {
        if (!player->isPeakLocked(mUserNum, static_cast<eBECharacters>(mCharID), static_cast<eBEPeakID>(peak))) {
            mPeakNum = peak;
        }
    }
    cBEStatInterface* stat = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    mLevel = stat->getStatLevel(cBELibrary::getRiderIndex(mUserNum));
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    mpPeakPassInfo = reward->getPeakPass(mPeakNum, mCharID);
    mTextureFileIndex = -1;
    mFrontTextureID = -1;
    mpNotDoneElem = engine->getElement(GetHashValue32("dot_loc arrow"));
    mpDoneElem = engine->getElement(GetHashValue32("dot_visit arrow"));
    loadPeakPass();
}
#endif

INCLUDE_ASM("fe/festaterewards", _$_20cFEStateMountainRoom);
#ifdef SKIP_ASM
cFEStateMountainRoom::~cFEStateMountainRoom()
{
    if (mTextureFileIndex >= 0) {
        SSXApp->m_pAptFE->mBoltFiles.releaseFile(mCharID, mTextureFileIndex);
        mTextureFileIndex = -1;
    }
    if (mFrontTextureID >= 0) {
        cGraphicsMan::TheGraphicsMan->RemoveTexture(mFrontTextureID);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onCreateScreen__20cFEStateMountainRoom);
#ifdef SKIP_ASM
// Numbers the three peaks. SetFrontEndMusicState(7) changes the music state.
void cFEStateMountainRoom::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("125mountainroom"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIText* number1 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Numb 1")));
    if (number1) {
        number1->setAsciiString("1");
    }
    cUIText* number2 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Numb 2")));
    if (number2) {
        number2->setAsciiString("2");
    }
    cUIText* number3 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Numb 3")));
    if (number3) {
        number3->setAsciiString("3");
    }
    cAudioInterface::bxAudio()->SetFrontEndMusicState(7);
}
#endif

INCLUDE_ASM("fe/festaterewards", onGainFocus__20cFEStateMountainRoomP8cUIState);
#ifdef SKIP_ASM
void cFEStateMountainRoom::onGainFocus(cUIState* state)
{
    updateMarkers();
    cFEState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetCreate__20cFEStateMountainRoomP8cUIThing);
#ifdef SKIP_ASM

void cFEStateMountainRoom::onWidgetCreate(cUIThing* widget)
{
    unsigned int name = widget->getHashName();
    if (name == GetHashValue32("screentitle")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_TITLETrophyRoom"));
    } else if (name == GetHashValue32("Group peak pass")) {
        mpPassGroup = widget;
        widget->setVisible(false);
    } else if (name == GetHashValue32("Front")) {
        mpPassFrontGroup = widget;
        widget->setVisible(false);
    } else if (name == GetHashValue32("peak pass")) {
        mpPassIcon = static_cast<cUIIcon*>(widget);
    } else if (name == GetHashValue32("level numb back") || name == GetHashValue32("level numb front")) {
        // The third character of the texture name is the level.
        char textureName[20] = "nm1w";
        textureName[2] = mLevel + '0';
        static_cast<cUIIcon*>(widget)->setElement(getEngine()->getElement(GetHashValue32(textureName)));
    } else if (name == GetHashValue32("mrk_race_0")) {
        mpRaceMarkers[0] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_race_1")) {
        mpRaceMarkers[1] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_race_2")) {
        mpRaceMarkers[2] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_race_3")) {
        mpRaceMarkers[3] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_race_4")) {
        mpRaceMarkers[4] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_slopestyle_0")) {
        mpSlopeStyleMarkers[0] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_slopestyle_1")) {
        mpSlopeStyleMarkers[1] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_slopestyle_2")) {
        mpSlopeStyleMarkers[2] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_superpipe_0")) {
        mpSuperPipeMarkers[0] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_superpipe_1")) {
        mpSuperPipeMarkers[1] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_superpipe_2")) {
        mpSuperPipeMarkers[2] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_racebackcountry_0")) {
        mpRaceBackCountryMarkers[0] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_racebackcountry_1")) {
        mpRaceBackCountryMarkers[1] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_racebackcountry_2")) {
        mpRaceBackCountryMarkers[2] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_freestylebackcountry_0")) {
        mpFreestyleBackCountryMarkers[0] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_freestylebackcountry_1")) {
        mpFreestyleBackCountryMarkers[1] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_freestylebackcountry_2")) {
        mpFreestyleBackCountryMarkers[2] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_bigair_0")) {
        mpBigAirMarkers[0] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_bigair_1")) {
        mpBigAirMarkers[1] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("mrk_bigair_2")) {
        mpBigAirMarkers[2] = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("Peak pass text")) {
        widget->setMiscData(0);
    } else if (name == GetHashValue32("peak1")) {
        widget->setMiscData(1);
    } else if (name == GetHashValue32("peak2")) {
        widget->setMiscData(2);
    } else if (name == GetHashValue32("peak3")) {
        widget->setMiscData(3);
    } else if (name == GetHashValue32("helptext")) {
        mpHelpText = static_cast<cUIText*>(widget);
        widget->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onInputBegin__20cFEStateMountainRoomP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateMountainRoom::onInputBegin(cUIInput* input)
{
    bool shown = mpPassGroup != 0 && mpPassGroup->isVisible();
    if (shown) {
        if (input->isPrevious()) {
            // cUIEngine::getSoundInterface() in the PSP build: the UI's sounds, or a silent default
            cUIEngine* engine = getEngine();
            cUISoundInterface* sound = engine->mpSound;
            if (!sound) {
                sound = &gUISoundNull;
            }
            sound->playSound(3);
            mpPassGroup->setVisible(false);
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetMenu__20cFEStateMountainRoomP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateMountainRoom::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg)
{
    int result = 0x101;
    if (event < 10) {
        if (event < 8) {
            result = 0x101;
        } else {
            return cUIThing::kDEFAULTFRAMEJUMP;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetEvent__20cFEStateMountainRoomP8cUIThingUi);
#ifdef SKIP_ASM
// Accept moves to the state for the chosen item (item 0 is handled by showPassFront), back returns, and
// event 1 shows the item's help line.
void cFEStateMountainRoom::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT:
        if (widget->getMiscData() == 0) {
            showPassFront();
        } else {
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData() - 1);
            getEngine()->getStateStack()->push(next);
        }
        break;
    case cUIState::kONPREV: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case cUIState::kONGAINFOCUS:
        if (mpHelpText != 0) {
            unsigned int hash = 0;
            switch (widget->getMiscData()) {
            case 0:
                hash = GetHashValue32("kT_HELPViewPass");
                break;
            case 1:
                hash = GetHashValue32("kT_HELPViewTrophies");
                break;
            case 2:
                if (mPeakNum > 0) {
                    hash = GetHashValue32("kT_HELPViewTrophies");
                } else {
                    hash = GetHashValue32("kT_MAPHELPLockedPeak2");
                }
                break;
            case 3:
                if (mPeakNum > 1) {
                    hash = GetHashValue32("kT_HELPViewTrophies");
                } else {
                    hash = GetHashValue32("kT_MAPHELPLockedPeak3");
                }
                break;
            }
            mpHelpText->setVisible(true);
            mpHelpText->setUnicodeStringByID(hash);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onUpdate__20cFEStateMountainRoom);
#ifdef SKIP_ASM
void cFEStateMountainRoom::onUpdate()
{
    if (~mTextureFileIndex) {
        updateTextureLoad();
    }
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/festaterewards", loadPeakPass__20cFEStateMountainRoom);
#ifdef SKIP_ASM
void cFEStateMountainRoom::loadPeakPass()
{
    if (mTextureFileIndex < 0 && mpPeakPassInfo) {
        mTextureFileIndex =
            SSXApp->m_pAptFE->mBoltFiles.requestFile(mCharID, mpPeakPassInfo->mpTextureFileName, 10, 1, 0);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateTextureLoad__20cFEStateMountainRoom);
#ifdef SKIP_ASM
void cFEStateMountainRoom::updateTextureLoad()
{
    cFEBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    if (mpPassIcon && files->isLoaded(mCharID, mTextureFileIndex)) {
        tShapeFile* file = static_cast<tShapeFile*>(files->getData(mCharID, mTextureFileIndex));
        mFrontTextureID = cGraphicsMan::TheGraphicsMan->AddTexture(
            static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0)), "pass", GM_TEXTYPE_DYNAMIC, true, -1);
        mpPassIcon->setTexture(mFrontTextureID);
        if (isPassVisible() && !isPassFrontVisible()) {
            showPassFront();
        }
        files->releaseFile(mCharID, mTextureFileIndex);
        mTextureFileIndex = -1;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", showPassFront__20cFEStateMountainRoom);
#ifdef SKIP_ASM
void cFEStateMountainRoom::showPassFront()
{
    mpPassGroup->setVisible(true);
    if (mFrontTextureID >= 0) {
        mpPassFrontGroup->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateMarkers__20cFEStateMountainRoom);
#ifdef SKIP_ASM
// Shows one marker per trophy medal, grouped by game event, with the done or not-done element.
void cFEStateMountainRoom::updateMarkers()
{
    int numRace = 0;
    int numSlopeStyle = 0;
    int numSuperPipe = 0;
    int numBigAir = 0;
    int numRaceBackCountry = 0;
    int numFreestyleBackCountry = 0;
    for (int peak = 0; peak < 3; peak++) {
        for (int trophy = 0; trophy < 4; trophy++) {
            if (trophy == 2 || trophy == 3) {
                continue;
            }
            for (int medal = 0; medal < 5; medal++) {
                int gameEvent = gMedalsInfo[peak][trophy][medal].mGameEvent;
                if (gameEvent < 0) {
                    break;
                }
                // 64-bit: the extension's extra loop instruction keeps the marker base load inside the loop.
                unsigned long level = getChallengeMedal(mUserNum, mCharID, peak, trophy, medal);
                if (gameEvent == kGAMEEVENT_RACE) {
                    if (level < 4) {
                        mpRaceMarkers[numRace]->setElement(mpDoneElem);
                    } else {
                        mpRaceMarkers[numRace]->setElement(mpNotDoneElem);
                    }
                    mpRaceMarkers[numRace++]->setVisible(true);
                } else if (gameEvent == kGAMEEVENT_SLOPESTYLE) {
                    if (level < 4) {
                        mpSlopeStyleMarkers[numSlopeStyle]->setElement(mpDoneElem);
                    } else {
                        mpSlopeStyleMarkers[numSlopeStyle]->setElement(mpNotDoneElem);
                    }
                    mpSlopeStyleMarkers[numSlopeStyle++]->setVisible(true);
                } else if (gameEvent == kGAMEEVENT_SUPERPIPE) {
                    if (level < 4) {
                        mpSuperPipeMarkers[numSuperPipe]->setElement(mpDoneElem);
                    } else {
                        mpSuperPipeMarkers[numSuperPipe]->setElement(mpNotDoneElem);
                    }
                    mpSuperPipeMarkers[numSuperPipe++]->setVisible(true);
                } else if (gameEvent == kGAMEEVENT_BIGAIR) {
                    if (level < 4) {
                        mpBigAirMarkers[numBigAir]->setElement(mpDoneElem);
                    } else {
                        mpBigAirMarkers[numBigAir]->setElement(mpNotDoneElem);
                    }
                    mpBigAirMarkers[numBigAir++]->setVisible(true);
                } else if (gameEvent == kGAMEEVENT_RIVALTIME) {
                    if (level < 4) {
                        mpRaceBackCountryMarkers[numRaceBackCountry]->setElement(mpDoneElem);
                    } else {
                        mpRaceBackCountryMarkers[numRaceBackCountry]->setElement(mpNotDoneElem);
                    }
                    mpRaceBackCountryMarkers[numRaceBackCountry++]->setVisible(true);
                } else if (gameEvent == kGAMEEVENT_RIVALPOINTS) {
                    if (level < 4) {
                        mpFreestyleBackCountryMarkers[numFreestyleBackCountry]->setElement(mpDoneElem);
                    } else {
                        mpFreestyleBackCountryMarkers[numFreestyleBackCountry]->setElement(mpNotDoneElem);
                    }
                    mpFreestyleBackCountryMarkers[numFreestyleBackCountry++]->setVisible(true);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", __16cFEStatePeakRoomP9cUIEngineci);
#ifdef SKIP_ASM
cFEStatePeakRoom::cFEStatePeakRoom(cUIEngine* engine, char userNum, int peakNum) : cFEState(engine)
{
    mHashName = 44;
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    mCharID = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                  ->getPlayerCharID(mUserNum);
    mPeakNum = peakNum;
    for (int i = 3; i >= 0; i--) {
        mpTrophyIcons[i] = 0;
    }
    for (int j = 0; j < 5; j++) {
        mpMedals[j] = 0;
        mpMedalsBackground[j] = 0;
        mpMedalsText[j] = 0;
        mpMedalsTextBackground[j] = 0;
        mpMedalsCheckMark[j] = 0;
        mpMedalsCrossMark[j] = 0;
    }
    mpHelpText = 0;
}
#endif

INCLUDE_ASM("fe/festaterewards", onCreateScreen__16cFEStatePeakRoom);
#ifdef SKIP_ASM
void cFEStatePeakRoom::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("126peakroom"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetCreate__16cFEStatePeakRoomP8cUIThing);
#ifdef SKIP_ASM
// The widget names of the four trophy rows and of their icons.
// The widget names of the five medal rows: backgrounds, medals, texts, text blocks, check and cross marks.

void cFEStatePeakRoom::onWidgetCreate(cUIThing* widget)
{
    unsigned int name = widget->getHashName();
    if (name == GetHashValue32("screentitle")) {
        cUIText* text = static_cast<cUIText*>(widget);
        if (mPeakNum == 2) {
            text->setUnicodeStringByID(GetHashValue32("kT_Peak3name"));
        } else if (mPeakNum == 1) {
            text->setUnicodeStringByID(GetHashValue32("kT_Peak2name"));
        } else {
            text->setUnicodeStringByID(GetHashValue32("kT_Peak1name"));
        }
    }
    if (name == GetHashValue32("check")) {
        mpCheckElem = static_cast<cUIIcon*>(widget)->mpTextureElem;
    } else if (name == GetHashValue32("nocheck")) {
        mpNoCheckElem = static_cast<cUIIcon*>(widget)->mpTextureElem;
    } else if (name == GetHashValue32("helptext")) {
        mpHelpText = static_cast<cUIText*>(widget);
        widget->setVisible(false);
    } else {
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        for (int i = 0; i < 4; i++) {
            if (name == GetHashValue32(kPeakRoomTrophyNames[i])) {
                mpTrophyIcons[i] = static_cast<cUIIcon*>(widget);
                if (reward->isTrophyOwned(mUserNum, mCharID, mPeakNum, i)) {
                    const char* iconName = reward->getTrophy(mPeakNum, i)->mpIconName;
                    mpTrophyIcons[i]->setElement(getEngine()->getElement(GetHashValue32(iconName)));
                    return;
                }
                mpTrophyIcons[i]->setVisible(false);
                return;
            } else if (name == GetHashValue32(kPeakRoomEventNames[i])) {
                widget->setMiscData(i);
                return;
            }
        }
        for (int j = 0; j < 5; j++) {
            if (name == GetHashValue32(kPeakRoomModelBackNames[j])) {
                mpMedalsBackground[j] = static_cast<cUIIcon*>(widget);
                widget->setVisible(false);
                widget->setMiscData(j);
                return;
            } else if (name == GetHashValue32(kPeakRoomModelNames[j])) {
                mpMedals[j] = static_cast<cUIIcon*>(widget);
                widget->setVisible(false);
                widget->setMiscData(j);
                return;
            } else if (name == GetHashValue32(kPeakRoomTextModelNames[j])) {
                mpMedalsText[j] = static_cast<cUIText*>(widget);
                widget->setVisible(false);
                widget->setMiscData(j);
                return;
            } else if (name == GetHashValue32(kPeakRoomTextBlockNames[j])) {
                mpMedalsTextBackground[j] = widget;
                widget->setVisible(false);
                widget->setMiscData(j);
                return;
            } else if (name == GetHashValue32(kPeakRoomCheckNames[j])) {
                mpMedalsCheckMark[j] = static_cast<cUIIcon*>(widget);
                widget->setVisible(false);
                widget->setMiscData(j);
                return;
            } else if (name == GetHashValue32(kPeakRoomNoCheckNames[j])) {
                mpMedalsCrossMark[j] = static_cast<cUIIcon*>(widget);
                widget->setVisible(false);
                widget->setMiscData(j);
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onGainFocus__16cFEStatePeakRoomP8cUIState);
#ifdef SKIP_ASM
void cFEStatePeakRoom::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetEvent__16cFEStatePeakRoomP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStatePeakRoom::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        if (reward->isTrophyOwned(mUserNum, mCharID, mPeakNum, widget->getMiscData())) {
            cUIState* state =
                getEngine()->getCustomInterface()->getNextState(this, (mPeakNum << 16) | widget->getMiscData());
            getEngine()->getStateStack()->push(state);
        }
        break;
    }
    case cUIState::kONPREV: {
        int id = (mPeakNum << 16) | widget->getMiscData();
        for (int i = 0; i < 4; i++) {
            if (mpTrophyIcons[i]) {
                mpTrophyIcons[i]->setVisible(false);
            }
        }
        cUIState* state = getEngine()->getCustomInterface()->getPrevState(this, id);
        if (state) {
            getEngine()->getStateStack()->push(state);
        }
        break;
    }
    case cUIState::kONGAINFOCUS:
        updateHelpText(widget->getMiscData());
        updateMedalsList(widget->getMiscData());
        break;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetMenu__16cFEStatePeakRoomP7cUIMenuUiUi);
#ifdef SKIP_ASM
// A trophy that isn't owned can't be selected.
int cFEStatePeakRoom::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg)
{
    switch (event) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    case cUIMenu::kONNEXT: {
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        cUIThing* item = static_cast<cUIThing*>(menu->mList.getByIndex(arg));
        if (!reward->isTrophyOwned(mUserNum, mCharID, mPeakNum, item->getMiscData())) {
            return cUIThing::kERRORSOUND;
        }
        break;
    }
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festaterewards", updateHelpText__16cFEStatePeakRoomi);
#ifdef SKIP_ASM
void cFEStatePeakRoom::updateHelpText(int trophy)
{
    if (mpHelpText != 0) {
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        if (reward->isTrophyOwned(mUserNum, mCharID, mPeakNum, trophy)) {
            mpHelpText->setUnicodeStringByID(GetHashValue32("kT_HELPSelectGoal"));
        } else {
            mpHelpText->setUnicodeStringByID(GetHashValue32("kT_HELP_LockedGoal"));
        }
        mpHelpText->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateMedalsList__16cFEStatePeakRoomi);
#ifdef SKIP_ASM
// Shows one row for each of the trophy event's medals: a cross, or the medal won and a check mark.
void cFEStatePeakRoom::updateMedalsList(int trophy)
{
    int numMedals;
    cBERewardInterface* reward;
    cUIIcon** icons = mpMedals;
    cUIIcon** backgrounds = mpMedalsBackground;
    cUIText** texts = mpMedalsText;
    cUIThing** textBackgrounds = mpMedalsTextBackground;
    cUIIcon** checkMarks = mpMedalsCheckMark;
    cUIIcon** crossMarks = mpMedalsCrossMark;
    numMedals = getNumMedals(mPeakNum, trophy);
    for (int i = 0; i < 5; i++) {
        mpMedals[i]->setVisible(false);
        mpMedalsBackground[i]->setVisible(false);
        mpMedalsText[i]->setVisible(false);
        mpMedalsTextBackground[i]->setVisible(false);
        mpMedalsCheckMark[i]->setVisible(false);
        mpMedalsCrossMark[i]->setVisible(false);
    }
    reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    for (int j = 0; j < numMedals; j++) {
        int medal = getChallengeMedal(mUserNum, mCharID, mPeakNum, trophy, j);
        setChallengeName(texts[j], mPeakNum, trophy, j);
        texts[j]->setVisible(true);
        textBackgrounds[j]->setVisible(true);
        backgrounds[j]->setVisible(true);
        if (medal != -1) {
            const tMedalInfo* info = reward->getMedal(trophy, medal);
            icons[j]->setElement(getEngine()->getElement(GetHashValue32(info->mpIconName)));
            icons[j]->setVisible(true);
            checkMarks[j]->setVisible(true);
        } else {
            crossMarks[j]->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", __18cFEStateTrophyRoomP9cUIEnginecii);
#ifdef SKIP_ASM
cFEStateTrophyRoom::cFEStateTrophyRoom(cUIEngine* engine, char userNum, int peakNum, int trophyType)
    : cFEState(engine)
{
    mHashName = 45;
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    mpBigIcon = 0;
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    mCharID = player->getPlayerCharID(mUserNum);
    player->discard();
    mPeakNum = peakNum;
    mTrophyType = trophyType;
    mNumLoadingFiles = 0;
    for (int i = 0; i < 5; i++) {
        mTextureIDs[i] = -1;
        mTextureFileIndex[i] = -1;
    }
    mCurSelection = -1;
    loadTextures();
}
#endif

INCLUDE_ASM("fe/festaterewards", onCreateScreen__18cFEStateTrophyRoom);
#ifdef SKIP_ASM
void cFEStateTrophyRoom::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("127trophyroom"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onGainFocus__18cFEStateTrophyRoomP8cUIState);
#ifdef SKIP_ASM
void cFEStateTrophyRoom::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetCreate__18cFEStateTrophyRoomP8cUIThing);
#ifdef SKIP_ASM
// The names of the title row and the five event rows, and of their "<n>text blocks" backgrounds.

void cFEStateTrophyRoom::onWidgetCreate(cUIThing* widget)
{
    unsigned int name = widget->getHashName();
    if (name == GetHashValue32("bitmap")) {
        mpBigIcon = static_cast<cUIIcon*>(widget);
        updateBigArt(mCurSelection);
    } else if (name == GetHashValue32("stats")) {
        mpStats = static_cast<cUIText*>(widget);
        widget->setVisible(false);
    } else if (name == GetHashValue32("screentitle")) {
        unsigned int title = 0;
        switch (mTrophyType) {
        case 3:
            title = GetHashValue32("kT_TITLEEarningsTrophy");
            break;
        case 2:
            title = GetHashValue32("kT_TITLEExploreTrophy");
            break;
        case 0:
            title = GetHashValue32("kT_TITLERaceTrophy");
            break;
        case 1:
            title = GetHashValue32("kT_TITLEFSTrophy");
            break;
        }
        static_cast<cUIText*>(widget)->setUnicodeStringByID(title);
    } else {
        for (int i = 0; i < 6; i++) {
            if (name == GetHashValue32(kTrophyRoomTrophyNames[i])) {
                int count = getNumMedals(mPeakNum, mTrophyType);
                widget->setMiscData(i);
                if (count < i) {
                    widget->setVisible(false);
                    widget->setStatic(true);
                } else if (i == 0) {
                    cBERewardInterface* reward =
                        static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
                    static_cast<cUIText*>(widget)->setAsciiString(
                        reward->getTrophy(mPeakNum, mTrophyType)->mNameStringID);
                } else {
                    setChallengeName(static_cast<cUIText*>(widget), mPeakNum, mTrophyType, i - 1);
                }
            } else if (name == GetHashValue32(kTrophyRoomTextBlockNames[i])) {
                if (getNumMedals(mPeakNum, mTrophyType) < i) {
                    widget->setVisible(false);
                    widget->setStatic(true);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetMenu__18cFEStateTrophyRoomP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateTrophyRoom::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg)
{
    switch (event) {
    case cUIMenu::kONNEXT:
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetEvent__18cFEStateTrophyRoomP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateTrophyRoom::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONPREV: {
        if (mpBigIcon) {
            mpBigIcon->setVisible(false);
        }
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, mPeakNum);
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case cUIState::kONGAINFOCUS:
        mCurSelection = widget->getMiscData();
        updateBigArt(widget->getMiscData());
        updateStats(widget->getMiscData());
        break;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onUpdate__18cFEStateTrophyRoom);
#ifdef SKIP_ASM
void cFEStateTrophyRoom::onUpdate()
{
    if (mNumLoadingFiles > 0) {
        updateTexturesLoad();
    }
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/festaterewards", updateBigArt__18cFEStateTrophyRoomi);
#ifdef SKIP_ASM
void cFEStateTrophyRoom::updateBigArt(int trophy)
{
    if (trophy < 0) {
        mpBigIcon->setVisible(false);
        return;
    }
    int textureID = -1;
    if (trophy == 0) {
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        if (reward->isTrophyOwned(mUserNum, mCharID, mPeakNum, mTrophyType)) {
            textureID = mTextureIDs[0];
        }
    } else {
        int medal = getChallengeMedal(mUserNum, mCharID, mPeakNum, mTrophyType, trophy - 1);
        if (medal != -1) {
            textureID = mTextureIDs[medal + 1];
        }
    }
    if (textureID < 0) {
        mpBigIcon->setVisible(false);
        return;
    }
    mpBigIcon->setVisible(true);
    mpBigIcon->setTexture(textureID);
}
#endif

INCLUDE_ASM("fe/festaterewards", updateStats__18cFEStateTrophyRoomi);
#ifdef SKIP_ASM
void cFEStateTrophyRoom::updateStats(int trophy)
{
    if (mpStats) {
        if (trophy == 0) {
            mpStats->setVisible(false);
        } else {
            mpStats->setVisible(true);
            setChallengeStats(mpStats, mUserNum, mCharID, mPeakNum, mTrophyType, trophy - 1);
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", loadTextures__18cFEStateTrophyRoom);
#ifdef SKIP_ASM
// The trophy's own picture, then one for each of its four medals that has one.
void cFEStateTrophyRoom::loadTextures()
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    cFEBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    const tTrophyInfo* trophy = reward->getTrophy(mPeakNum, mTrophyType);
    mTextureFileIndex[0] = files->requestFile(mCharID, trophy->mpTextureFileName, 10, 1, 0);
    mNumLoadingFiles = 1;
    for (int i = 0; i < 4; i++) {
        const tMedalInfo* medal = reward->getMedal(mTrophyType, i);
        if (medal->mpTextureFileName) {
            mTextureFileIndex[i + 1] = files->requestFile(mCharID, medal->mpTextureFileName, 10, 1, 0);
            mNumLoadingFiles++;
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", updateTexturesLoad__18cFEStateTrophyRoom);
#ifdef SKIP_ASM
void cFEStateTrophyRoom::updateTexturesLoad()
{
    cFEBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    for (int i = 0; i < 5; i++) {
        if (mTextureFileIndex[i] >= 0 && files->isLoaded(mCharID, mTextureFileIndex[i])) {
            tShapeFile* file = static_cast<tShapeFile*>(files->getData(mCharID, mTextureFileIndex[i]));
            mTextureIDs[i] = cGraphicsMan::TheGraphicsMan->AddTexture(
                static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0)), "trph", GM_TEXTYPE_DYNAMIC, true,
                -1);
            files->releaseFile(mCharID, mTextureFileIndex[i]);
            mTextureFileIndex[i] = -1;
            mNumLoadingFiles--;
            updateBigArt(mCurSelection);
        }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", purgeTextures__18cFEStateTrophyRoom);
#ifdef SKIP_ASM
void cFEStateTrophyRoom::purgeTextures()
{
    cFEBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
    for (int i = 0; i < 5; i++) {
        if (mTextureIDs[i] >= 0) {
            cGraphicsMan::TheGraphicsMan->RemoveTexture(mTextureIDs[i]);
        }
        mTextureIDs[i] = -1;
        if (mTextureFileIndex[i] >= 0) {
            files->releaseFile(mCharID, mTextureFileIndex[i]);
        }
        mTextureFileIndex[i] = -1;
    }
}
#endif

INCLUDE_RODATA("fe/festaterewards", D_00467208);

INCLUDE_RODATA("fe/festaterewards", D_00467218);

INCLUDE_RODATA("fe/festaterewards", D_00467228);

INCLUDE_RODATA("fe/festaterewards", D_00467238);

INCLUDE_RODATA("fe/festaterewards", D_00467250);

INCLUDE_RODATA("fe/festaterewards", D_00467260);

INCLUDE_RODATA("fe/festaterewards", D_00467270);

INCLUDE_RODATA("fe/festaterewards", D_00467280);

INCLUDE_RODATA("fe/festaterewards", D_00467298);

INCLUDE_RODATA("fe/festaterewards", D_004672A0);

INCLUDE_RODATA("fe/festaterewards", D_004672B0);

INCLUDE_RODATA("fe/festaterewards", D_004672C0);

INCLUDE_RODATA("fe/festaterewards", D_004672D0);

INCLUDE_RODATA("fe/festaterewards", D_004672E0);

INCLUDE_RODATA("fe/festaterewards", D_004672F0);

INCLUDE_RODATA("fe/festaterewards", D_00467308);

INCLUDE_RODATA("fe/festaterewards", D_00467320);

INCLUDE_RODATA("fe/festaterewards", D_00467338);

INCLUDE_RODATA("fe/festaterewards", D_00467348);

INCLUDE_RODATA("fe/festaterewards", D_00467358);

INCLUDE_RODATA("fe/festaterewards", D_00467368);

INCLUDE_RODATA("fe/festaterewards", D_00467380);

INCLUDE_RODATA("fe/festaterewards", D_00467398);

INCLUDE_RODATA("fe/festaterewards", D_004673B0);

INCLUDE_RODATA("fe/festaterewards", D_004673D0);

INCLUDE_RODATA("fe/festaterewards", D_004673F0);

INCLUDE_RODATA("fe/festaterewards", D_00467410);

INCLUDE_RODATA("fe/festaterewards", D_00467420);

INCLUDE_RODATA("fe/festaterewards", D_00467430);

INCLUDE_RODATA("fe/festaterewards", D_00467440);

INCLUDE_RODATA("fe/festaterewards", D_00467450);

INCLUDE_RODATA("fe/festaterewards", D_00467460);

INCLUDE_RODATA("fe/festaterewards", D_00467478);

INCLUDE_RODATA("fe/festaterewards", D_00467490);

INCLUDE_RODATA("fe/festaterewards", D_004674A8);

INCLUDE_RODATA("fe/festaterewards", D_004674B8);

INCLUDE_RODATA("fe/festaterewards", D_004674C8);

INCLUDE_RODATA("fe/festaterewards", D_004674D8);

INCLUDE_RODATA("fe/festaterewards", D_004674E8);

INCLUDE_RODATA("fe/festaterewards", D_004674F8);

INCLUDE_RODATA("fe/festaterewards", D_00467508);

INCLUDE_RODATA("fe/festaterewards", D_00467518);

INCLUDE_RODATA("fe/festaterewards", D_00467528);

INCLUDE_RODATA("fe/festaterewards", D_00467538);

INCLUDE_RODATA("fe/festaterewards", D_00467548);

INCLUDE_RODATA("fe/festaterewards", D_00467558);

INCLUDE_RODATA("fe/festaterewards", D_00467568);

INCLUDE_RODATA("fe/festaterewards", D_00467578);

INCLUDE_RODATA("fe/festaterewards", D_00467588);

INCLUDE_RODATA("fe/festaterewards", D_00467598);

INCLUDE_RODATA("fe/festaterewards", D_004675A8);

INCLUDE_RODATA("fe/festaterewards", D_004675B8);

INCLUDE_RODATA("fe/festaterewards", D_004675C8);

INCLUDE_RODATA("fe/festaterewards", D_004675D8);

INCLUDE_RODATA("fe/festaterewards", D_004675E8);

INCLUDE_RODATA("fe/festaterewards", D_004675F8);

INCLUDE_RODATA("fe/festaterewards", D_00467608);

INCLUDE_RODATA("fe/festaterewards", D_00467618);

INCLUDE_RODATA("fe/festaterewards", D_00467628);

INCLUDE_RODATA("fe/festaterewards", D_00467638);

INCLUDE_RODATA("fe/festaterewards", D_00467648);

INCLUDE_RODATA("fe/festaterewards", D_00467658);

INCLUDE_RODATA("fe/festaterewards", D_00467668);

INCLUDE_RODATA("fe/festaterewards", D_00467678);

INCLUDE_RODATA("fe/festaterewards", D_00467688);

INCLUDE_RODATA("fe/festaterewards", D_004676A0);

INCLUDE_RODATA("fe/festaterewards", D_004676B8);

INCLUDE_RODATA("fe/festaterewards", D_004676C8);

INCLUDE_RODATA("fe/festaterewards", D_004676D8);

INCLUDE_RODATA("fe/festaterewards", D_004676F0);

INCLUDE_RODATA("fe/festaterewards", D_00467708);

INCLUDE_RODATA("fe/festaterewards", D_00467720);

INCLUDE_ASM("fe/festaterewards", __19cFEStateRewardsRoomP9cUIEngineci);
#ifdef SKIP_ASM
cFEStateRewardsRoom::cFEStateRewardsRoom(cUIEngine* engine, char userNum, int arg)
    : cFEState(engine)
{
    mHashName = 46;
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    mInStore = arg;
    mCharID = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                  ->getPlayerCharID(mUserNum);
}
#endif

INCLUDE_ASM("fe/festaterewards", onCreateScreen__19cFEStateRewardsRoom);
#ifdef SKIP_ASM
void cFEStateRewardsRoom::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("128rewardsroom"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cAudioInterface::bxAudio()->SetFrontEndMusicState(6);
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetCreate__19cFEStateRewardsRoomP8cUIThing);
#ifdef SKIP_ASM
// Tags each reward category entry with its reward type, and fills the six category models.
void cFEStateRewardsRoom::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("art")) {
        widget->setMiscData(5);
    } else if (hashName == GetHashValue32("video")) {
        widget->setMiscData(6);
    } else if (hashName == GetHashValue32("poster")) {
        widget->setMiscData(3);
    } else if (hashName == GetHashValue32("toys")) {
        widget->setMiscData(7);
    } else if (hashName == GetHashValue32("trading cards")) {
        widget->setMiscData(4);
    } else if (hashName == GetHashValue32("cheat character")) {
        widget->setMiscData(8);
    } else if (hashName == GetHashValue32("txtmdl_0")) {
        setRewardsWidgetText(5, widget);
    } else if (hashName == GetHashValue32("txtmdl_1")) {
        setRewardsWidgetText(3, widget);
    } else if (hashName == GetHashValue32("txtmdl_2")) {
        setRewardsWidgetText(7, widget);
    } else if (hashName == GetHashValue32("txtmdl_3")) {
        setRewardsWidgetText(4, widget);
    } else if (hashName == GetHashValue32("txtmdl_4")) {
        setRewardsWidgetText(8, widget);
    } else if (hashName == GetHashValue32("txtmdl_5")) {
        setRewardsWidgetText(6, widget);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetEvent__19cFEStateRewardsRoomP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateRewardsRoom::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONGAINFOCUS: // retail tests below 5 separately, so there is an empty lower case
        break;
    case cUIState::kONNEXT: {
        cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
        getEngine()->getStateStack()->push(next);
        break;
    }
    case cUIState::kONPREV: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetMenu__19cFEStateRewardsRoomP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateRewardsRoom::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg)
{
    int result = 0x101;
    if (event < 10) {
        if (event < 8) {
            result = 0x101;
        } else {
            return cUIThing::kDEFAULTFRAMEJUMP;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/festaterewards", setRewardsWidgetText__19cFEStateRewardsRoomiP8cUIThing);
#ifdef SKIP_ASM
// Writes the "owned / total" count of one reward kind.
void cFEStateRewardsRoom::setRewardsWidgetText(int rewardType, cUIThing* widget)
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    int total = reward->getTotalNumRewards(rewardType);
    int owned = reward->getNumOwnedRewards(mUserNum, mCharID, rewardType);
    char text[256];
    sprintf(text, "%d / %d", owned, total);
    static_cast<cUIText*>(widget)->setAsciiString(text);
}
#endif

INCLUDE_RODATA("fe/festaterewards", D_00467738);

INCLUDE_RODATA("fe/festaterewards", D_00467748);

INCLUDE_RODATA("fe/festaterewards", D_00467758);

INCLUDE_RODATA("fe/festaterewards", D_00467768);

