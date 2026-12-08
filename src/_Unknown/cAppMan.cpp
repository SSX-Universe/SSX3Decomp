#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "appman.h"
#endif
#include "bx/appman.h"

// Out-of-line copies of the inlines in bx/appman.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cAppMan", isLoading__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", setGameRate__7cAppManf);

INCLUDE_ASM("_Unknown/cAppMan", getTimerHz__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", getTimerPeriod__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", getGameRate__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", getFrameRate__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", getTick__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", getTimerTick__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", getFrameRateLock__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", setFrameRateLock__7cAppMani);

INCLUDE_ASM("_Unknown/cAppMan", getActiveModule__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", wakeup__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::wakeup()
{
    ExecutionMan->wakeup();
}
#endif

INCLUDE_ASM("_Unknown/cAppMan", wait__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::wait()
{
    ExecutionMan->wait();
}
#endif

INCLUDE_ASM("_Unknown/cAppMan", getCurrentThreadId__7cAppMan);
#ifdef SKIP_ASM
// 0xFFFFFFFF without an execution manager.
unsigned int cAppMan::getCurrentThreadId()
{
    return ExecutionMan == 0 ? 0xFFFFFFFF : ExecutionMan->getCurrentThreadId();
}
#endif

INCLUDE_ASM("_Unknown/cAppMan", prepause__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", postpause__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", getLoadTimer__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", getAppMan__7cAppMan);

INCLUDE_ASM("_Unknown/cAppMan", lockThirtyFps__7cAppManb);
