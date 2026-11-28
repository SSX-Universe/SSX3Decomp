#include "common.h"
#include "be/belibrary.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/beintcharacter.h"
#include "be/beintstat.h"
#include "be/beintoption.h"
#include "be/beintsavefile.h"
#include "be/beintbagt.h"
#include "be/beintnetwork.h"
#include "be/beintscore.h"
#include "be/beintmission.h"
#include "be/beintecon.h"
#include "be/beintaggression.h"
#include "be/beintreward.h"

// Creates an unnamed interface (see docs/unnamed_symbols.md).
void func_0014ABE0();
#include "fe/felocale.h"
#include "main/ssxapp.h"
#include "util/bxustr.h"
#include <string.h>
#include <stdio.h>

// The instances of the interfaces at slots 9 and 13 (see docs/unnamed_symbols.md).
extern cBEInterface* D_004A11C8;
extern cBEInterface* D_004A1264;

INCLUDE_ASM("be/belibrary", __10cBELibrary);
#ifdef SKIP_ASM
// Loads the game data, sets up the default high scores and creates every back-end interface.
cBELibrary::cBELibrary()
{
    loadData();
    memcpy(highScores, kHighScoresDefault, sizeof(highScores));

    cBENewRaceInterface::getThis();
    cBENewPlayerInterface::getThis();
    cBECharacterInterface::getThis();
    cBEStatInterface::getThis();
    cBEOptionInterface::getThis();
    cBESaveInterface::getThis();
    cBEBAGTInterface::getThis();
    cBENetworkInterface::getThis();
    cBEScoreInterface::getThis();
    func_0014ABE0(); // one more interface that the PSP build doesn't have
    cBEMissionInterface::getThis();
    cBEEconInterface::getThis();
    cBEAggressionInterface::getThis();
    cBERewardInterface::getThis();
}
#endif

INCLUDE_ASM("be/belibrary", _$_10cBELibrary);
#ifdef SKIP_ASM
// Frees the back end interfaces.
cBELibrary::~cBELibrary()
{
    delete cBENewRaceInterface::instance;
    cBENewRaceInterface::instance = 0;
    delete cBENewPlayerInterface::instance;
    cBENewPlayerInterface::instance = 0;
    delete cBECharacterInterface::instance;
    cBECharacterInterface::instance = 0;
    delete cBEStatInterface::instance;
    cBEStatInterface::instance = 0;
    delete cBEOptionInterface::instance;
    cBEOptionInterface::instance = 0;
    cBESaveInterface::purgeInterface();
    delete cBEBAGTInterface::instance;
    cBEBAGTInterface::instance = 0;
    delete cBENetworkInterface::instance;
    cBENetworkInterface::instance = 0;
    delete cBEScoreInterface::instance;
    cBEScoreInterface::instance = 0;
    delete D_004A11C8;
    D_004A11C8 = 0;
    delete cBEMissionInterface::instance;
    cBEMissionInterface::instance = 0;
    delete cBEEconInterface::instance;
    cBEEconInterface::instance = 0;
    delete cBEAggressionInterface::instance;
    cBEAggressionInterface::instance = 0;
    delete D_004A1264;
    D_004A1264 = 0;
}
#endif

INCLUDE_ASM("be/belibrary", newProfile__10cBELibraryc);
#ifdef SKIP_ASM
// 97.18% (docs/problematic_functions.md).
// Clears the player, gives it the localised default name and resets its careers and the interface copies.
void cBELibrary::newProfile(char profile)
{
    cBEPlayerDB* player = &playerDB[profile];
    memset(player, 0, sizeof(cBEPlayerDB));
    player->iUseDualShock = 1;
    player->cCharacterID = 4;
    char format[64];
    strcpy(format, SSXApp->FELocale->getString("kT_MEMPlayerName"));
    sprintf(player->strUserName, format, profile + 1);
    profileLib[profile][0].func_001567B8(1);
    cBENewPlayerInterface::getThis()->discard();
    cBEStatInterface::getThis()->discard();
    cBEBAGTInterface::getThis()->discard();
}
#endif

INCLUDE_ASM("be/belibrary", loadData__10cBELibrary);

INCLUDE_ASM("be/belibrary", func_0014A078__Fv);
#ifdef SKIP_ASM
void func_0014A078() {}
#endif

INCLUDE_ASM("be/belibrary", getCharacterID__10cBELibraryi);
#ifdef SKIP_ASM
int cBELibrary::getCharacterID(int rider)
{
    return playerDB[raceDB.playerID[rider]].cCharacterID;
}
#endif

INCLUDE_ASM("be/belibrary", getCheatCharacterID__10cBELibraryi);
#ifdef SKIP_ASM
int cBELibrary::getCheatCharacterID(int rider)
{
    return playerDB[raceDB.playerID[rider]].cCheatCharacterID;
}
#endif

INCLUDE_ASM("be/belibrary", getProfileIndex__10cBELibraryi);
#ifdef SKIP_ASM
// The profile a rider plays on: 0 or 1 for a human, 2 for a computer rider (no controller).
int cBELibrary::getProfileIndex(int rider)
{
    cBEPlayerDB& player = playerDB[raceDB.playerID[rider]];
    if (player.iControllerID == -1) {
        return 2;
    }
    return player.iHumanID;
}
#endif

INCLUDE_ASM("be/belibrary", getRiderIndex__10cBELibraryi);
#ifdef SKIP_ASM
// The rider slot played by the given profile, or -1 when no rider uses it.
int cBELibrary::getRiderIndex(int profile)
{
    const int* playerID = raceDB.playerID;
    for (int i = 0; i < 6; i++) {
        if (playerDB[playerID[i]].iHumanID == profile) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("be/belibrary", func_0014A180__Fv);
#ifdef SKIP_ASM
void func_0014A180() {}
#endif

INCLUDE_ASM("be/belibrary", writeToData__10cBELibraryPv);

INCLUDE_ASM("be/belibrary", readFromData__10cBELibraryPv);

INCLUDE_ASM("be/belibrary", func_0014AB20);

INCLUDE_ASM("be/belibrary", getScoreType__10cBELibrary13eBELocationID12eBEGameEvent);
#ifdef SKIP_ASM
// One event and its score table slot.
struct tScoreTypeEntry {
    int event;
    int scoreType;
};

// Two entries for each location up to EBC3 (see docs/unnamed_symbols.md).
extern const tScoreTypeEntry D_0045A2F8[][2];

int cBELibrary::getScoreType(eBELocationID location, eBEGameEvent event)
{
    if (location > kLOCATION_EBC3) {
        return 26;
    }
    // Events 6 to 11 have slots 0 to 5 wherever they are (PS2 values; they differ from the PSP enum).
    int value = event;
    if (static_cast<unsigned int>(value - 6) < 3) {
        return value - 6;
    }
    if (static_cast<unsigned int>(value - 9) < 3) {
        return value - 6;
    }
    const tScoreTypeEntry* row = D_0045A2F8[location];
    for (int i = 0; i < 2; i++) {
        if (row[i].event == event) {
            return row[i].scoreType;
        }
    }
    return 26;
}
#endif

INCLUDE_RODATA("be/belibrary", D_0045A2E0);

INCLUDE_RODATA("be/belibrary", D_0045A2F8);

