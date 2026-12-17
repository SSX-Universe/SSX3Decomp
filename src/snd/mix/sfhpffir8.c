#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("snd/mix/sfhpffir8", SFILTER_hpfFIR8);
#ifdef SKIP_ASM
/* The high-pass filter's state (PSP HPFSTATE: sfn, then the FIR state, 16-byte aligned on the PS2). */
typedef struct {
    SFILTERNODE sfn;
    char Unknown1C[4];
    char fir[4];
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
    SNDI_fir8(object->fir, result, arg1, arg2);
    return result;
}
#endif

INCLUDE_ASM("snd/mix/sfhpffir8", SFILTER_createHPFFIR8);
#ifdef SKIP_ASM
typedef struct {
    /* The same state, as an SFILTERNODE's fields (sndfilter.h) and the FIR state. */
    int (*filterfn)();
    int restorefn;
    int pfnnext;
    int pfnnext2;
    int pfnprev1;
    int pfnprev2;
    char Unknown18[3];
    char clean;
    int Unknown1C;
    int fir;
} tUnknown003CA990;

int SFILTER_hpfFIR8();
void SNDI_fir8init(void* data);

int SFILTER_createHPFFIR8(tUnknown003CA990* object)
{
    object->filterfn = SFILTER_hpfFIR8;
    object->pfnnext = 0;
    object->pfnnext2 = 0;
    object->pfnprev1 = 0;
    object->pfnprev2 = 0;
    object->clean = 0;
    object->restorefn = 0;
    SNDI_fir8init(&object->fir);
    return 0;
}
#endif

INCLUDE_ASM("snd/mix/sfhpffir8", SFILTER_modifyHPFFIR8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x20];
    char fir[0xF4];
    float cutLow; /* fir's cutLow (PSP SNDFIRSTATE name) */
} tUnknown003CA9D8;

void calcFIRCoeffs(void* data, int count);

void SFILTER_modifyHPFFIR8(tUnknown003CA9D8* object, const int* values)
{
    object->cutLow = (float)(values[0] >> 7) / (float)(values[1] >> 8);
    calcFIRCoeffs(object->fir, 3);
}
#endif
