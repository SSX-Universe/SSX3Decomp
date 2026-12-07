#include "common.h"
#include "render/graphicsman.h"
#include "bx/appman.h"
#include "synctask.h"
#include "thread.h"

INCLUDE_ASM("_Unknown/func_00369C28", FlushRenderer__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::FlushRenderer()
{
    while (!IsRenderIdle()) {
        cAppMan::getAppMan()->prepause();
        SYNCTASK_run(0);
        THREAD_yield(0);
        cAppMan::getAppMan()->postpause();
    }
}
#endif
