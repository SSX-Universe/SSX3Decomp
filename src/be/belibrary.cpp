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

tBEHighScore kHighScoresDefault[26][5] = {
    { { 801, 5, "STEVE" }, { 827, 0, "BEN" }, { 840, 1, "JAMES" },
      { 870, 2, "MARK" }, { 901, 3, "MIKE" } },
    { { 1141, 4, "BARRY" }, { 1195, 6, "ANDREA" }, { 1200, 7, "DARCY" },
      { 1271, 8, "CRAIG" }, { 1315, 9, "HICHAM" } },
    { { 1801, 5, "CHRIS" }, { 1836, 0, "DOM" }, { 1850, 1, "BLAIR" },
      { 1879, 2, "BASIL" }, { 1917, 3, "GARY" } },
    { { 130000, 4, "ALEC" }, { 127500, 6, "JON" }, { 114000, 7, "DEAN" },
      { 105420, 8, "ERIC" }, { 102000, 9, "RYAN" } },
    { { 350000, 5, "JAY" }, { 325000, 0, "DARCY" }, { 315000, 1, "JESS" },
      { 304000, 2, "SIMON" }, { 280000, 3, "CHRIS" } },
    { { 1000000, 4, "BADBRAD" }, { 980000, 6, "ERIC" }, { 875000, 7, "KEN" },
      { 845000, 8, "GARY" }, { 780000, 9, "CHRIS" } },
    { { 177, 5, "BOB" }, { 181, 0, "JUN" }, { 190, 1, "DEAN" },
      { 198, 2, "ERIC" }, { 207, 3, "RYAN" } },
    { { 195000, 4, "BOTROS" }, { 150000, 6, "JUN" }, { 105000, 7, "JAMES" },
      { 98000, 8, "KEN" }, { 79000, 9, "MIKE" } },
    { { 200, 5, "PAUL" }, { 213, 0, "MARK" }, { 220, 1, "DEAN" },
      { 236, 2, "RYAN" }, { 241, 3, "ERIC" } },
    { { 210000, 4, "DEAN" }, { 195000, 6, "TIFFIN" }, { 170000, 7, "GARY" },
      { 155000, 8, "HICHAM" }, { 137000, 9, "BASIL" } },
    { { 165, 5, "HICHAM" }, { 179, 0, "MARK" }, { 190, 1, "DEAN" },
      { 217, 2, "TRICKY" }, { 243, 3, "ERIC" } },
    { { 230000, 4, "CRAIG" }, { 215000, 6, "BEN" }, { 150000, 7, "JAMES" },
      { 123000, 8, "DARRYLL" }, { 110000, 9, "MIKE" } },
    { { 177, 5, "BOMBER" }, { 185, 0, "TRICKY" }, { 191, 1, "SIMON" },
      { 204, 2, "JAY" }, { 215, 3, "BADBRAD" } },
    { { 178, 1, "MJ" }, { 189, 6, "JON" }, { 193, 7, "DEAN" },
      { 202, 8, "ERIC" }, { 210, 9, "RYAN" } },
    { { 179, 5, "DAVE" }, { 184, 0, "SCOTT" }, { 188, 1, "JAMES" },
      { 196, 2, "MARK" }, { 207, 3, "MIKE" } },
    { { 181, 4, "BASIL" }, { 188, 6, "BEN" }, { 199, 7, "GARY" },
      { 208, 8, "HICHAM" }, { 217, 9, "BASIL" } },
    { { 180, 5, "RYAN" }, { 186, 0, "CRAIG" }, { 196, 1, "BEN" },
      { 206, 2, "JAMES" }, { 216, 3, "BASIL" } },
    { { 340000, 4, "SINISA" }, { 280000, 6, "BRAD" }, { 200000, 7, "BASIL" },
      { 115000, 8, "CHRIS" }, { 75000, 9, "RYAN" } },
    { { 450000, 5, "ANDREW" }, { 325000, 0, "DOM" }, { 270000, 1, "ANDREA" },
      { 192000, 2, "MIKE" }, { 125000, 3, "BOB" } },
    { { 750000, 4, "ANDREA" }, { 600000, 6, "DEAN" }, { 410000, 7, "BEN" },
      { 240000, 8, "BASIL" }, { 187000, 9, "CHRIS" } },
    { { 72000, 5, "BEN" }, { 56000, 0, "BOB" }, { 44000, 1, "JON" },
      { 32000, 2, "JESS" }, { 25000, 3, "GARY" } },
    { { 120000, 4, "MIKE" }, { 101000, 6, "JESS" }, { 69000, 7, "GARY" },
      { 41000, 8, "DARRYLL" }, { 33000, 9, "ERIC" } },
    { { 185000, 5, "DARRYLL" }, { 154000, 0, "ERIC" }, { 126000, 1, "GARY" },
      { 93000, 2, "CHRIS" }, { 75000, 3, "HICHAM" } },
    { { 200000, 4, "DOM" }, { 160000, 6, "BOTROS" }, { 132000, 7, "ANDREA" },
      { 118000, 8, "DARCY" }, { 105000, 9, "BARRY" } },
    { { 250000, 5, "MIKE" }, { 210000, 0, "HICHAM" }, { 185000, 1, "DARCY" },
      { 130000, 2, "BOTROS" }, { 118000, 3, "MARK" } },
    { { 500000, 4, "DARCY" }, { 340000, 6, "DOM" }, { 210000, 7, "CHRIS" },
      { 180000, 8, "BEN" }, { 160000, 9, "BOTROS" } },
};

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

