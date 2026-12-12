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
#include "worldpainter/worldpainterquery.h"
#include "be/beintbagt.h"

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
cBEProfileLib cBELibrary::profileLib[3][10];
cBERewardDB cBELibrary::rewardDB;
cBEUserAwards cBELibrary::userAwards;
cBERules gBERules; // PSP name; its constructor resets the rules
#endif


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

INCLUDE_RODATA("be/all_in_one_be", gCollectiblesMedalLevel);
#ifdef SKIP_ASM
int gCollectiblesMedalLevel[][4] = {{155, 100, 70, 40}, {148, 100, 80, 60}, {122, 90, 80, 70}};
#endif

INCLUDE_RODATA("be/all_in_one_be", gBigChallengesMedalLevel);
#ifdef SKIP_ASM
int gBigChallengesMedalLevel[][4] = {{40, 32, 22, 12}, {27, 24, 18, 12}, {21, 18, 16, 12}};
#endif

INCLUDE_RODATA("be/all_in_one_be", gEarningsMedalLevel);
#ifdef SKIP_ASM
int gEarningsMedalLevel[] = {0x186A0, 0x3D090, 0xF4240, 0};
#endif

INCLUDE_RODATA("be/all_in_one_be", D_0045B058);

INCLUDE_RODATA("be/all_in_one_be", D_0045B088);

INCLUDE_RODATA("be/all_in_one_be", D_0045B0B8);

INCLUDE_RODATA("be/all_in_one_be", D_0045B0E8);

INCLUDE_RODATA("be/all_in_one_be", D_0045B118);

INCLUDE_RODATA("be/all_in_one_be", D_0045B170);

