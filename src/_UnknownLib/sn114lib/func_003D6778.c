#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6778", func_003D6778);
#ifdef SKIP_ASM
int func_003D6778(int width, int height, unsigned int mode) {
    int size = (width * height) / 8;

    switch (mode) {
    case 0:
        break;
    case 1:
        size = size / 10;
        break;
    case 2:
        size = size * 2 / 7;
        break;
    }
    return size;
}
#endif
