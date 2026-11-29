#include "common.h"
#include "util/bxps2memcard.h"

INCLUDE_ASM("_Unknown/func_002D3980", GetDeviceNameRaw__11cPS2MemCardiPUsi);
#ifdef SKIP_ASM
void cPS2MemCard::GetDeviceNameRaw(int device, unsigned short* name, int size)
{
    GetDeviceName(device, name, size);
}
#endif
