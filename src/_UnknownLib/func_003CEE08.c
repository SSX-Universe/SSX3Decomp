#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CEE08", func_003CEE08);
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
} tUnknown003CEE08;

void func_003CEBE8(void* object, int count, void* arg1, void* arg2);

// Passes the data on once the source, when there is one, has read some.
int func_003CEE08(tUnknown003CEE08* object, int count, void* arg1, void* arg2)
{
    if (object->Unknown08) {
        int result = object->Unknown08->Unknown0(object->Unknown08, count, arg2, arg1, object->Unknown1A);
        if (result <= 0) {
            return result;
        }
    }
    func_003CEBE8(object->Unknown20, count, arg1, arg2);
    return count;
}
#endif
