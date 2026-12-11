#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C3EA8", SNDPLATFORM_asyncresolvetimbre);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x64];
    int* Unknown64;
    int Unknown68;
} tUnknown003C3EA8;

int SNDPLATFORM_asyncresolvetimbre(tUnknown003C3EA8* object, int offset, int* start)
{
    if (*start == 0) {
        *start = object->Unknown68;
    }
    *object->Unknown64 = offset + (object->Unknown68 - *start);
    return 0;
}
#endif
