#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5600", SNDSYS_setoutputmode);
#ifdef SKIP_ASM
int func_003C54C0(int value, int* result);
extern int sndoutputmode[];

int SNDSYS_setoutputmode(int value)
{
    int valid;
    func_003C54C0(value, &valid);
    if (valid == 0) {
        return -5;
    }
    sndoutputmode[0] = value;
    return 0;
}
#endif
