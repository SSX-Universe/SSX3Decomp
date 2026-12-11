#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C90C0", SFILTER_connect);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[8];
    void* Unknown08;
    void* Unknown0C;
    void* Unknown10;
    void* Unknown14;
    char Unknown18[2];
    unsigned char Unknown1A;
} tUnknown003C90C0;

int SFILTER_connect(tUnknown003C90C0* source, tUnknown003C90C0* target, int output, int input)
{
    if (output == 1 && input == 1 && !target->Unknown08) {
        source->Unknown10 = target;
        target->Unknown08 = source;
        target->Unknown1A = input;
        return 0;
    }
    if (output == 1 && input == 2 && !target->Unknown0C) {
        source->Unknown10 = target;
        target->Unknown0C = source;
        target->Unknown1A = output;
        return 0;
    }
    if (output == 2 && input == 1 && !target->Unknown08) {
        source->Unknown14 = target;
        target->Unknown08 = source;
        target->Unknown1A = output;
        return 0;
    }
    if (output == 2 && input == 2 && !target->Unknown0C) {
        source->Unknown14 = target;
        target->Unknown0C = source;
        target->Unknown1A = input;
        return 0;
    }
    return -1;
}
#endif
