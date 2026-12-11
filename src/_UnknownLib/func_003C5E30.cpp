#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5E30", SetHeap__Q23Snd6SystemQ23Snd6DevicePvi);
#ifdef SKIP_ASM
extern void* sndheap;
extern int sndheapsize;

Snd::Result Snd::System::SetHeap(Device device, void* pmem, int size)
{
    if (device == DEVICE_MAIN) {
        sndheap = pmem;
        sndheapsize = size;
        return RESULT_OK;
    }
    return RESULT_ERR_INVOPT;
}
#endif
