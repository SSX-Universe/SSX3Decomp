#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3538", func_003E3538);
#ifdef SKIP_ASM
int func_003E48D8(int index, char* name, int* first, int* second);

// Takes a handle (type in the top byte, entry index in the low 24 bits); for type 1 gives the entry's second value
// (func_003E48D8's last output), else 0.
int func_003E3538(int handle)
{
    int value;
    int type = handle >> 24;
    int index = handle & 0xFFFFFF;
    if (type == 1) {
        func_003E48D8(index, 0, 0, &value);
    } else {
        value = 0;
    }
    return value;
}
#endif
