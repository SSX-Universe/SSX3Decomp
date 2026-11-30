#include "common.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_00270F18", purgeLoad__7cReplay);
#ifdef SKIP_ASM
// Empty on the PS2 (PSP name, by the cReplay method order initLoad, purgeLoad, load; cGame::load calls it on
// its replay).
void cReplay::purgeLoad() {}
#endif
