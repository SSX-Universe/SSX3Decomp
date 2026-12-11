// Out-of-line copies of the inlines in game.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow main/all_in_one_main. cAppModule.h's destructor copy and two stubs end the run.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "game.h"
#pragma implementation "cAppModule.h"
#endif
#include "main/game.h"
#include "_Unknown/cAppModule.h"

INCLUDE_ASM("inline/game_243838", _$_5cGame);

// A second out-of-line copy of cAppModule's inline destructor (the first carries the name); config/copy_names.txt
// gives this copy the retail placeholder name.

INCLUDE_ASM("inline/game_243838", func_002438B0);

INCLUDE_ASM("inline/game_243838", func_002438E0__Fv);
#ifdef SKIP_ASM
void func_002438E0() {}
#endif

INCLUDE_ASM("inline/game_243838", func_002438E8__Fv);
#ifdef SKIP_ASM
void func_002438E8() {}
#endif
