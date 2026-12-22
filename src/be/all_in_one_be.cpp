// The be code's unity translation unit (PSP __sti__all_in_one_be_cpp): the PS2 built the be/*.cpp files as one
// unit, too. This file holds what GCC emits at the end of it after the files' own functions: the deferred helpers
// and template instantiations (the debug-print stub), and the unit's static initialiser (its symbol is named through
// config/static_inits.txt). The deferred inline copies follow in the inline/ units, then the initialiser's $I/$D
// stubs (be/all_in_one_be_stubs).
#include "common.h"
#include "confman/cfm_sav.h"
#include "animation/animsequencer.h"
#include "be/beintnewrace.h"
#include "be/bedbbolt.h"
#include "be/belibrary.h"
#include "be/bedbreward.h"
#include "be/beintreward.h"
#include "be/berules.h"
#include "be/beintbagt.h"
#include "be/be.h"
#include "be/beintnetwork.h"
#include "be/beintoption.h"
#include "be/beintplayer.h"
#include "be/beintstat.h"

INCLUDE_ASM("be/all_in_one_be", func_0015AFE8__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_0015AFE8(const char* format, ...)
{
    return format;
}
#endif

#ifdef SKIP_ASM
// A header file static (PSP name: kAnimIDInvalid, one copy in each of several PSP units); its header isn't known,
// so this unit defines its copy itself, after cfm_sav.h's colours as in retail (as in scripter/all_in_one_scripter).
static tAnimID kAnimIDInvalid(-1, -1);
#endif


#ifdef SKIP_ASM
// The back end's statics, in retail's order (PSP: __sti__all_in_one_be_cpp builds the same objects).
cBXString cBENewRaceInterface::commandLineTrack("");
cBEBoltDB gBoltDB;
tBEProfileRow cBELibrary::profileLib[3];
cBERewardDB cBELibrary::rewardDB;
cBEUserAwards cBELibrary::userAwards;
cBERules gBERules; // PSP name; its constructor resets the rules
#endif

// The back end's plain-data statics: retail has them as commons (the area after the Sony libraries), so the be
// unity build, whose tail this file is, defines them; listed in retail's address order.
cBERaceDB cBELibrary::raceDB;
tBEGrabPointsDB cBELibrary::grabPointsDB[85];
cBEState* cBE::aBEState[3];
tBERuleOptionDB cBERules::mRules;
tBEStatDefault cBELibrary::statDefault[10];
tBECharacterDB cBELibrary::characterDB[10];
// The working copy of every career's trick table choices (the real name isn't known; retail has it among the
// commons, so it may have been a class static).
tBEBAGTData gBAGTChoices[3][10];
cBEPlayerDB cBENetworkInterface::BackupPlayerDB[6];
tBENetworkDB cBENetworkInterface::networkOpt;
cBEPlayerDB cBENewPlayerInterface::tempPlayers[6];
tBENetworkDB cBELibrary::networkDB;
tBEStatDB cBEStatInterface::currentStat[3][10];
tBEOptionDB cBEOptionInterface::mOption;
tBEOptionDB cBELibrary::optionDB;
cBEPlayerDB cBELibrary::playerDB[6];
cBERaceDB cBENewRaceInterface::newRace;
tBEHighScore cBELibrary::highScores[26][5];

#include "worldpainter/worldpainterquery.h"

#ifdef SKIP_ASM
cBEProfileLib cBEProfileLib::BackupCharProfile;
#endif

INCLUDE_ASM("be/all_in_one_be", func_0015B028);
#ifdef SKIP_ASM
// The back end's static initialiser and destroyer, which GCC builds from the statics above and the colours and
// world painter statics of the headers. Its symbol gets this name through config/static_inits.txt
// (scripts/rename_static_init.py).
#endif

INCLUDE_RODATA("be/all_in_one_be", _vt$16cBEPostRaceState);

INCLUDE_RODATA("be/all_in_one_be", _vt$12cBERaceState);

INCLUDE_RODATA("be/all_in_one_be", _vt$15cBEPreRaceState);

INCLUDE_RODATA("be/all_in_one_be", _vt$22cBEAggressionInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$16cBEEconInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$17cBEScoreInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$16cBEBAGTInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$16cBESaveInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$21cBECharacterInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$16cBEStatInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$19cBENetworkInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$18cBEOptionInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$19cBEMissionInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$21cBENewPlayerInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$19cBENewRaceInterface);

INCLUDE_RODATA("be/all_in_one_be", _vt$12cBEInterface);

INCLUDE_RODATA("be/all_in_one_be", kGrabDB);
#ifdef SKIP_ASM
// The uber tricks each grab offers (the arrays below).
extern const tBEUber kMethodUbers[];
extern const tBEUber kMuteUbers[];
extern const tBEUber kStalefishUbers[];
extern const tBEUber kIndyUbers[];
extern const tBEUber kNoseUbers[];
extern const tBEUber kTailUbers[];
const tBEGrabDB kGrabDB[] = {
    {75, 87, 4, 96, 108, 20, 6, 0, (tBEUber*)kMethodUbers},
    {76, 88, 5, 97, 109, 21, 6, 0, (tBEUber*)kMuteUbers},
    {81, 89, 6, 102, 110, 22, 6, 0, (tBEUber*)kStalefishUbers},
    {72, 86, 3, 93, 107, 19, 6, 0, (tBEUber*)kIndyUbers},
    {77, 90, 7, 98, 111, 23, 11, 0, (tBEUber*)kNoseUbers},
    {74, 438, 12, 95, 438, 28, 0, 0, 0},
    {83, 438, 9, 104, 438, 25, 0, 0, 0},
    {73, 438, 11, 94, 438, 27, 0, 0, 0},
    {84, 438, 17, 105, 438, 33, 0, 0, 0},
    {85, 91, 8, 106, 112, 24, 11, 0, (tBEUber*)kTailUbers},
    {82, 438, 16, 103, 438, 32, 0, 0, 0},
    {78, 438, 13, 99, 438, 29, 0, 0, 0},
    {71, 438, 10, 92, 438, 26, 0, 0, 0},
    {80, 438, 15, 101, 438, 31, 0, 0, 0},
    {79, 438, 14, 100, 438, 30, 0, 0, 0}};
#endif

INCLUDE_RODATA("be/all_in_one_be", gCollectiblesMedalLevel);
#ifdef SKIP_ASM
const int gCollectiblesMedalLevel[][4] = {{155, 100, 70, 40}, {148, 100, 80, 60}, {122, 90, 80, 70}};
#endif

INCLUDE_RODATA("be/all_in_one_be", gBigChallengesMedalLevel);
#ifdef SKIP_ASM
const int gBigChallengesMedalLevel[][4] = {{40, 32, 22, 12}, {27, 24, 18, 12}, {21, 18, 16, 12}};
#endif

INCLUDE_RODATA("be/all_in_one_be", gEarningsMedalLevel);
#ifdef SKIP_ASM
const int gEarningsMedalLevel[] = {0x186A0, 0x3D090, 0xF4240, 0};
#endif

INCLUDE_RODATA("be/all_in_one_be", kMethodUbers);
#ifdef SKIP_ASM
const tBEUber kMethodUbers[] = {{119, 169, 47, 0}, {122, 172, 48, 0}, {120, 170, 49, 10000}, {123, 173, 50, 10000}, {121, 171, 51, 15000}, {124, 174, 52, 15000}};
#endif

INCLUDE_RODATA("be/all_in_one_be", kMuteUbers);
#ifdef SKIP_ASM
const tBEUber kMuteUbers[] = {{125, 175, 53, 0}, {128, 178, 54, 0}, {126, 176, 55, 10000}, {129, 179, 56, 10000}, {127, 177, 57, 15000}, {130, 180, 58, 15000}};
#endif

INCLUDE_RODATA("be/all_in_one_be", kStalefishUbers);
#ifdef SKIP_ASM
const tBEUber kStalefishUbers[] = {{131, 181, 35, 0}, {134, 184, 36, 0}, {132, 182, 37, 10000}, {135, 185, 38, 10000}, {133, 183, 39, 15000}, {136, 186, 40, 15000}};
#endif

INCLUDE_RODATA("be/all_in_one_be", kIndyUbers);
#ifdef SKIP_ASM
const tBEUber kIndyUbers[] = {{113, 163, 41, 0}, {116, 166, 42, 0}, {114, 164, 43, 10000}, {117, 167, 44, 10000}, {115, 165, 45, 15000}, {118, 168, 46, 15000}};
#endif

INCLUDE_RODATA("be/all_in_one_be", kNoseUbers);
#ifdef SKIP_ASM
const tBEUber kNoseUbers[] = {{137, 187, 65, 0}, {140, 190, 66, 0}, {138, 188, 67, 10000}, {141, 191, 68, 10000}, {139, 189, 69, 15000}, {142, 192, 70, 15000}, {154, 204, 71, 30000}, {155, 205, 72, 30000}, {156, 206, 73, 30000}, {157, 207, 74, 30000}, {158, 208, 75, 30000}};
#endif

INCLUDE_RODATA("be/all_in_one_be", kTailUbers);
#ifdef SKIP_ASM
const tBEUber kTailUbers[] = {{143, 193, 59, 0}, {146, 196, 60, 0}, {144, 194, 61, 10000}, {147, 197, 62, 10000}, {145, 195, 63, 15000}, {148, 198, 64, 15000}, {149, 199, 76, 30000}, {150, 200, 77, 30000}, {151, 201, 78, 30000}, {152, 202, 79, 30000}, {153, 203, 80, 30000}};
#endif

