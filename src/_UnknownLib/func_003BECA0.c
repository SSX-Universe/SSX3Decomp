#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BECA0", DTSENC_getbuffersize);
#ifdef SKIP_ASM
int DTSENC_getbuffersize(int type, int rate, int* size0, int* size1)
{
    int samples;
    int count;
    if (rate < 0) {
        return -2;
    }
    if (rate < 0x22) {
        samples = 0xE0;
    } else if (rate < 0x43) {
        samples = 0x160;
    } else if (rate < 0x65) {
        samples = 0x1E0;
    } else {
        return -2;
    }
    if (type == 1) {
        count = 4;
    } else if (type == 2) {
        count = 5;
    } else {
        return -1;
    }
    *size0 = (samples * 4 + 0x3C) * count + 0xA8;
    *size1 = (samples + (samples + 0x200)) * 4 + 0xC00;
    return 0;
}
#endif
