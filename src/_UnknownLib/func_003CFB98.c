#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CFB98", SNDI_primelength);
#ifdef SKIP_ASM
int SNDI_isqrt(int value);

int SNDI_primelength(int rate, int time)
{
    int value = time * rate / 1000;
    if (value < 3) {
        value = 3;
    }
    for (;;) {
        int limit = SNDI_isqrt(value) + 1;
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
