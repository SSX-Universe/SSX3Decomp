#include "common.h"
#include "visualfx/lensfx.h"

INCLUDE_ASM("_Unknown/func_002F7BD8", Lock__10cLensFxManb);
#ifdef SKIP_ASM
void cLensFxMan::Lock(bool lock)
{
    mbLocked = lock;
}
#endif
