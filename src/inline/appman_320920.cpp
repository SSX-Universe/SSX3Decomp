// Out-of-line copies of the inlines in appman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow bx/dynamicmem's static initialiser (bx/dynamicmem_tail).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "appman.h"
#endif
#include "bx/appman.h"

INCLUDE_ASM("inline/appman_320920", _$_13cExecutionMan);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in bx/appman.h (#pragma implementation).
#endif

INCLUDE_ASM("inline/appman_320920", prepause__13cExecutionMan);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in bx/appman.h (#pragma implementation).
#endif

INCLUDE_ASM("inline/appman_320920", postpause__13cExecutionMan);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in bx/appman.h (#pragma implementation).
#endif

INCLUDE_ASM("inline/appman_320920", isLoading__7cAppMan);

INCLUDE_ASM("inline/appman_320920", setGameRate__7cAppManf);

INCLUDE_ASM("inline/appman_320920", getTimerHz__7cAppMan);

INCLUDE_ASM("inline/appman_320920", getTimerPeriod__7cAppMan);

INCLUDE_ASM("inline/appman_320920", getGameRate__7cAppMan);

INCLUDE_ASM("inline/appman_320920", getFrameRate__7cAppMan);

INCLUDE_ASM("inline/appman_320920", getTick__7cAppMan);

INCLUDE_ASM("inline/appman_320920", getTimerTick__7cAppMan);

INCLUDE_ASM("inline/appman_320920", getAIUpdatesPerRender__7cAppMan);

INCLUDE_ASM("inline/appman_320920", setAIUpdatesPerRender__7cAppMani);

INCLUDE_ASM("inline/appman_320920", getActiveModule__7cAppMan);

INCLUDE_ASM("inline/appman_320920", wakeup__7cAppMan);

INCLUDE_ASM("inline/appman_320920", wait__7cAppMan);

INCLUDE_ASM("inline/appman_320920", getCurrentThreadId__7cAppMan);

INCLUDE_ASM("inline/appman_320920", prepause__7cAppMan);

INCLUDE_ASM("inline/appman_320920", postpause__7cAppMan);

INCLUDE_ASM("inline/appman_320920", getLoadTimer__7cAppMan);

INCLUDE_ASM("inline/appman_320920", getAppMan__7cAppMan);

INCLUDE_ASM("inline/appman_320920", lockThirtyFps__7cAppManb);
