#include "common.h"

INCLUDE_ASM("_Unknown/func_001458C8", func_001458C8);
#ifdef SKIP_ASM
// Maps a value from 0 to 13 to a small index (unnamed); 0 for the values in between and out of range.
extern "C" int func_001458C8(int unused, unsigned int value)
{
    switch (value) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 3;
    case 3:
        return 2;
    case 4:
        return 5;
    case 5:
        return 6;
    case 12:
    case 13:
        return 4;
    }
    return 0;
}
#endif
