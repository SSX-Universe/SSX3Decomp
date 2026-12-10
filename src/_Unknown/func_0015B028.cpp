#include "common.h"
#include "cfm_sav.h"
#include "animation/animsequencer.h"

#ifdef SKIP_ASM
// A header file static (PSP name: kAnimIDInvalid, one copy in each of several PSP units); its header isn't known,
// so this unit defines its copy itself, after cfm_sav.h's colours as in retail (as in _Unknown/func_00283E60).
static tAnimID kAnimIDInvalid(-1, -1);
#endif

#include "be/beintnewrace.h"
#include "be/bedbbolt.h"
#include "be/belibrary.h"
#include "be/bedbreward.h"
#include "be/beintreward.h"
#include "be/berules.h"

#ifdef SKIP_ASM
// The back end's statics, in retail's order (PSP: __sti__all_in_one_be_cpp builds the same objects).
cBXString cBENewRaceInterface::commandLineTrack("");
cUnknownBoltDB gBoltDB;
cBEProfileLib cBELibrary::profileLib[3][10];
cBERewardDB cBELibrary::rewardDB;
cBEUserAwards cBELibrary::userAwards;
cBERules gBERules; // PSP name; its constructor resets the rules
#endif

#include "worldpainter/worldpainterquery.h"

#ifdef SKIP_ASM
cBEProfileLib cBEProfileLib::BackupCharProfile;
#endif

INCLUDE_ASM("_Unknown/func_0015B028", func_0015B028);
#ifdef SKIP_ASM
// The back end's static initialiser and destroyer, which GCC builds from the statics above and the colours and
// world painter statics of the headers. Its symbol gets this name through config/static_inits.txt
// (scripts/rename_static_init.py).
#endif
