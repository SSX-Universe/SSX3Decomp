#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5E58", GetHeap__Q23Snd6SystemQ23Snd6DevicePPvPi);
#ifdef SKIP_ASM
extern void* sndheap;
extern int sndheapsize;

Snd::Result Snd::System::GetHeap(Device device, void** ppmem, int* psize)
{
    *ppmem = 0;
    *psize = 0;
    if (device == DEVICE_MAIN) {
        if (!IsInited()) {
            return RESULT_ERR_NOTINIT;
        }
        *ppmem = sndheap;
        *psize = sndheapsize;
    } else {
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif
