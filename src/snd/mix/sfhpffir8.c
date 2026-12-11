#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("snd/mix/sfhpffir8", SFILTER_hpfFIR8);
#ifdef SKIP_ASM
typedef struct {
    SFILTERNODE sfn;
    char Unknown1C[4];
    char Unknown20[4];
} tUnknown003CA900;

void SNDI_fir8(void* object, int count, void* arg1, void* arg2);

// Reads through the source when there is one, then passes the data on.
int SFILTER_hpfFIR8(tUnknown003CA900* object, int count, void* arg1, void* arg2)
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
    SNDI_fir8(object->Unknown20, result, arg1, arg2);
    return result;
}
#endif

INCLUDE_ASM("snd/mix/sfhpffir8", SFILTER_createHPFFIR8);
#ifdef SKIP_ASM
typedef struct {
    int (*Unknown00)();
    int Unknown04;
    int Unknown08;
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    char Unknown18[3];
    char Unknown1B;
    int Unknown1C;
    int Unknown20;
} tUnknown003CA990;

int SFILTER_hpfFIR8();
void SNDI_fir8init(void* data);

int SFILTER_createHPFFIR8(tUnknown003CA990* object)
{
    object->Unknown00 = SFILTER_hpfFIR8;
    object->Unknown08 = 0;
    object->Unknown0C = 0;
    object->Unknown10 = 0;
    object->Unknown14 = 0;
    object->Unknown1B = 0;
    object->Unknown04 = 0;
    SNDI_fir8init(&object->Unknown20);
    return 0;
}
#endif

INCLUDE_ASM("snd/mix/sfhpffir8", SFILTER_modifyHPFFIR8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x20];
    char Unknown020[0xF4];
    float Unknown114;
} tUnknown003CA9D8;

void calcFIRCoeffs(void* data, int count);

void SFILTER_modifyHPFFIR8(tUnknown003CA9D8* object, const int* values)
{
    object->Unknown114 = (float)(values[0] >> 7) / (float)(values[1] >> 8);
    calcFIRCoeffs(object->Unknown020, 3);
}
#endif
