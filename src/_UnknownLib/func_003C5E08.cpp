#include "common.h"
#include "snd.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5E08", Restore__Q23Snd6System);
#ifdef SKIP_ASM
extern void* sndheap;

Snd::Result Snd::System::Restore()
{
    SNDSYS_restore();
    sndheap = 0;
    return RESULT_OK;
}
#endif
