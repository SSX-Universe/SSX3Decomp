#include "common.h"
#include "render/garbageman.h"

INCLUDE_ASM("_Unknown/func_0036A290", Purge__11cGarbageMan);
#ifdef SKIP_ASM
void cGarbageMan::Purge()
{
    for (int i = 3; i >= 0; i--) {
        Update();
    }
}
#endif
