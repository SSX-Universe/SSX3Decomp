#include "common.h"
#include "be/belibrary.h"
#include "be/berules.h"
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

// The instance of the interface at slot 9 (see docs/unnamed_symbols.md).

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
    delete cBERewardInterface::instance;
    cBERewardInterface::instance = 0;
}
#endif

INCLUDE_ASM("be/belibrary", newProfile__10cBELibraryc);
#ifdef SKIP_ASM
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

INCLUDE_ASM("be/belibrary", debugReloadData__10cBELibrary);
#ifdef SKIP_ASM
// The PSP name; the PS2 retail build compiles the reload out.
void cBELibrary::debugReloadData() {}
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
#ifdef SKIP_ASM
// The save data: the race setup, the players, the first two players' careers, the third career row and the
// rules, packed one after another.
void cBELibrary::writeToData(void* data)
{
    char* out = static_cast<char*>(data);
    memcpy(out, &raceDB, sizeof(raceDB));
    out += sizeof(raceDB);
    memcpy(out, playerDB, 6 * sizeof(cBEPlayerDB));
    out += 6 * sizeof(cBEPlayerDB);
    memcpy(out, &profileLib[0][playerDB[0].cCharacterID], sizeof(cBEProfileLib));
    out += sizeof(cBEProfileLib);
    if (playerDB[1].cCharacterID >= 0) {
        memcpy(out, &profileLib[1][playerDB[1].cCharacterID], sizeof(cBEProfileLib));
        out += sizeof(cBEProfileLib);
    }
    memcpy(out, profileLib[2], sizeof(profileLib[2]));
    out += sizeof(profileLib[2]);
    memcpy(out, &cBERules::mRules, sizeof(cBERules::mRules));
}
#endif

INCLUDE_ASM("be/belibrary", readFromData__10cBELibraryPv);
#ifdef SKIP_ASM
// Loads what writeToData saved; each interface then drops its edits so that it picks up the new data.
void cBELibrary::readFromData(void* data)
{
    char* in = static_cast<char*>(data);
    memcpy(&raceDB, in, sizeof(raceDB));
    in += sizeof(raceDB);
    cBENewRaceInterface::getThis()->discard();
    memcpy(playerDB, in, 6 * sizeof(cBEPlayerDB));
    in += 6 * sizeof(cBEPlayerDB);
    cBENewPlayerInterface::getThis()->discard();
    memcpy(&profileLib[0][playerDB[0].cCharacterID], in, sizeof(cBEProfileLib));
    in += sizeof(cBEProfileLib);
    if (playerDB[1].cCharacterID >= 0) {
        memcpy(&profileLib[1][playerDB[1].cCharacterID], in, sizeof(cBEProfileLib));
        in += sizeof(cBEProfileLib);
    }
    memcpy(profileLib[2], in, sizeof(profileLib[2]));
    in += sizeof(profileLib[2]);
    memcpy(&cBERules::mRules, in, sizeof(cBERules::mRules));
    cBEBAGTInterface::getThis()->discard();
    cBEMissionInterface::getThis()->discard();
    cBEScoreInterface::getThis()->discard();
    cBEStatInterface::getThis()->discard();
}
#endif

INCLUDE_ASM("be/belibrary", getHighScoreTable__10cBELibraryii);
#ifdef SKIP_ASM
tBEHighScore* cBELibrary::getHighScoreTable(int location, int gameEvent)
{
    int type = getScoreType(static_cast<eBELocationID>(location), static_cast<eBEGameEvent>(gameEvent));
    return type != 26 ? highScores[type] : 0;
}
#endif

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

