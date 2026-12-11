#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF408", SFILTER_twopole);
#ifdef SKIP_ASM
typedef struct tUnknownSource {
    int (*Unknown0)(struct tUnknownSource* source, int count, void* arg1, void* arg2, int arg3);
} tUnknownSource;

typedef struct {
    char Unknown00[8];
    tUnknownSource* Unknown08;
    char Unknown0C[0xE];
    unsigned char Unknown1A;
    char Unknown1B[5];
    char Unknown20[4];
} tUnknown003CF408;

void SFILTER_twopolerun(void* object, int count, void* arg1, void* arg2);

// Reads through the source when there is one, then passes the data on.
int SFILTER_twopole(tUnknown003CF408* object, int count, void* arg1, void* arg2)
{
    int result;
    if (object->Unknown08) {
        result = object->Unknown08->Unknown0(object->Unknown08, count, arg2, arg1, object->Unknown1A);
        if (result <= 0) {
            return result;
        }
    } else {
        result = count;
    }
    SFILTER_twopolerun(object, result, arg1, arg2);
    return result;
}
#endif
