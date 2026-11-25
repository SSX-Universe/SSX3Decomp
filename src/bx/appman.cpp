#include "common.h"
#include "bx/appman.h"

INCLUDE_ASM("bx/appman", cAppMan_cAppMan);

INCLUDE_ASM("bx/appman", _$_7cAppMan);
#ifdef SKIP_ASM
cAppMan::~cAppMan()
{
    TheAppMan = 0;
}
#endif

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

INCLUDE_ASM("bx/appman", checkHalt__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::checkHalt()
{
    ExecutionMan->checkHalt(true);
}
#endif

INCLUDE_ASM("bx/appman", func_00317348);

INCLUDE_ASM("bx/appman", cAppMan_loadexecpurge);

