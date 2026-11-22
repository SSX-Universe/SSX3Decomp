#include "common.h"
#include "bx/appman.h"

INCLUDE_ASM("bx/appman", cAppMan_cAppMan);

INCLUDE_ASM("bx/appman", cAppMan__cAppMan);

INCLUDE_ASM("bx/appman", cAppMan_run);

INCLUDE_ASM("bx/appman", setNextModule__7cAppManP10cAppModule);
#ifdef SKIP_ASM
void cAppMan::setNextModule(cAppModule* module)
{
    LoadingModule = module;
}
#endif

INCLUDE_ASM("bx/appman", cAppMan_mainLoop);

INCLUDE_ASM("bx/appman", func_00317308);

INCLUDE_ASM("bx/appman", cAppMan_checkHalt);

INCLUDE_ASM("bx/appman", func_00317348);

INCLUDE_ASM("bx/appman", cAppMan_loadexecpurge);

