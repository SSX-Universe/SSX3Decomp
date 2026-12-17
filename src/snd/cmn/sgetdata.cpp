#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sgetdata", SNDI_getb__FPvi);
#ifdef SKIP_ASM
int SNDI_getb(void* psrc, int bytes)
{
    unsigned char* p = static_cast<unsigned char*>(psrc);
    int value = 0;
    int count = bytes;

    while (count--) {
        value = (value << 8) + *p++;
    }
    if (bytes == 1 && value >= 0x80) {
        value -= 0x100;
    } else if (bytes == 2 && value >= 0x8000) {
        value -= 0x10000;
    } else if (bytes == 3 && value >= 0x800000) {
        value -= 0x1000000;
    }
    return value;
}
#endif
