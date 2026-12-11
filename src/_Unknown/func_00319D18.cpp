#include "common.h"

INCLUDE_ASM("_Unknown/func_00319D18", betweenModules__Fii);
#ifdef SKIP_ASM
// A PS2-only stub that cAppMan::mainLoop calls with (1, 1) between modules (no PSP counterpart; unnamed).
int betweenModules(int, int)
{
    return 0;
}
#endif
