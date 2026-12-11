#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("_UnknownLib/func_003CEE08", SFILTER_lpfFIR8);
#ifdef SKIP_ASM
typedef struct {
    SFILTERNODE sfn;
    char Unknown1C[4];
    char Unknown20[4];
} tUnknown003CEE08;

void SNDI_fir8(void* object, int count, void* arg1, void* arg2);

// Passes the data on once the source, when there is one, has read some.
int SFILTER_lpfFIR8(tUnknown003CEE08* object, int count, void* arg1, void* arg2)
{
    if (object->sfn.pfnnext) {
        int result = object->sfn.pfnnext->filterfn(object->sfn.pfnnext, count, arg2, arg1, object->sfn.requester);
        if (result <= 0) {
            return result;
        }
    }
    SNDI_fir8(object->Unknown20, count, arg1, arg2);
    return count;
}
#endif
