#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("_UnknownLib/func_003CF408", SFILTER_twopole);
#ifdef SKIP_ASM
typedef struct {
    SFILTERNODE sfn;
    char Unknown1C[4];
    char Unknown20[4];
} tUnknown003CF408;

void SFILTER_twopolerun(void* object, int count, void* arg1, void* arg2);

// Reads through the source when there is one, then passes the data on.
int SFILTER_twopole(tUnknown003CF408* object, int count, void* arg1, void* arg2)
{
    int result;
    if (object->sfn.pfnnext) {
        result = object->sfn.pfnnext->filterfn(object->sfn.pfnnext, count, arg2, arg1, object->sfn.requester);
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
