#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CFB98", func_003CFB98);
#ifdef SKIP_ASM
int func_003CFB68(int value);

int func_003CFB98(int rate, int time)
{
    int value = time * rate / 1000;
    if (value < 3) {
        value = 3;
    }
    for (;;) {
        int limit = func_003CFB68(value) + 1;
        int i = 2;
        while (i <= limit) {
            if (value % i == 0) {
                value++;
                break;
            }
            if (i == limit) {
                return value;
            }
            i++;
        }
    }
}
#endif
