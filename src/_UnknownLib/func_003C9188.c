#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9188", SFILTER_disconnect);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[8];
    void* Unknown08;
    void* Unknown0C;
    void* Unknown10;
    void* Unknown14;
} tUnknown003C9188;

int SFILTER_disconnect(tUnknown003C9188* source, tUnknown003C9188* target, int output, int input)
{
    if (output == 1 && input == 1 && source->Unknown10 == target && target->Unknown08 == source) {
        source->Unknown10 = 0;
        target->Unknown08 = 0;
        return 0;
    }
    if (output == 1 && input == 2 && source->Unknown10 == target && target->Unknown0C == source) {
        source->Unknown10 = 0;
        target->Unknown0C = 0;
        return 0;
    }
    if (output == 2 && input == 1 && source->Unknown14 == target && target->Unknown08 == source) {
        source->Unknown14 = 0;
        target->Unknown08 = 0;
        return 0;
    }
    if (output == 2 && input == 2 && source->Unknown14 == target && target->Unknown0C == source) {
        source->Unknown14 = 0;
        target->Unknown0C = 0;
        return 0;
    }
    return -1;
}
#endif
