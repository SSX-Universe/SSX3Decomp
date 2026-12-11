#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3538", FILEDEV_getstartsector);
#ifdef SKIP_ASM
int CDVD_getentry(int index, char* name, int* first, int* second);

// Takes a handle (type in the top byte, entry index in the low 24 bits); for type 1 gives the entry's second value
// (CDVD_getentry's last output), else 0.
int FILEDEV_getstartsector(int handle)
{
    int value;
    int type = handle >> 24;
    int index = handle & 0xFFFFFF;
    if (type == 1) {
        CDVD_getentry(index, 0, 0, &value);
    } else {
        value = 0;
    }
    return value;
}
#endif
