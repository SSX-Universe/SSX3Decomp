#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5E08", SNDSYS_shutdown);
#ifdef SKIP_ASM
int SNDSYS_restore();
extern int sndheap[];

int SNDSYS_shutdown()
{
    SNDSYS_restore();
    sndheap[0] = 0;
    return 0;
}
#endif
