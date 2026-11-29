#include "common.h"
#include "bx/appman.h"

INCLUDE_ASM("_Unknown/cAppMan_wait", wait__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::wait()
{
    ExecutionMan->wait();
}
#endif
