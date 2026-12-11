#include "common.h"

INCLUDE_ASM("_Unknown/func_002ECF78", func_002ECF78__FPv);
#ifdef SKIP_ASM
#include "visualfx/boltonfxinterface.h"

// Calls assignCharBolts on the object when its first word is set.
void func_002ECF78(void* object)
{
    if (*(int*)object) {
        static_cast<cBoltOnFXInterface*>(object)->assignCharBolts();
    }
}
#endif
