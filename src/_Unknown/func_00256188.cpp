#include "common.h"

INCLUDE_ASM("_Unknown/func_00256188", loadOverlayBig__Fv);
#ifdef SKIP_ASM
#include "filesys.h"

extern int D_004A2ED4; // the handle of slusovf.big

// Mounts data/config/slusovf.big (the overlay archive).
void loadOverlayBig()
{
    FILESYS_addbigsync("data/config/slusovf.big", 0, 100, &D_004A2ED4);
}
#endif
