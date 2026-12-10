#include "common.h"
#include "render/ps2defermanager.h"

INCLUDE_ASM("_Unknown/func_00394D50", __16cPS2DeferManager);
#ifdef SKIP_ASM
// Constructs the member tables: the draw state of each queued packet and state slot, the hash chain entries, the
// current draw state and the view states. No count is set here.
cPS2DeferManager::cPS2DeferManager()
{
}
#endif
