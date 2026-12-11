#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA388", SFILTER_unpackxalfinit);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    char Unknown08[4];
    int Unknown0C;
    int Unknown10;
    int Unknown14;
    char Unknown18[0xC];
    int Unknown24;
    void (*Unknown28)();
} tUnknown003CA388Params;

typedef struct {
    void (*Unknown00)();
    void (*Unknown04)();
    char Unknown08[0x14];
    int Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
    int Unknown2C;
    int Unknown30;
    int Unknown34;
    int Unknown38;
    int Unknown3C;
    int Unknown40;
    int Unknown44;
    int Unknown48;
} tUnknown003CA388;

void SFILTER_unpackxalf();
void SFILTER_unpackxalfrestore();
void SFILTER_unpackgetframexalf();
int __nw__Q23Snd12CEAXABLKDecfUi(int size);
int __Q23Snd12CEAXABLKDecf(int memory);
void Feed__Q23Snd12CEAXABLKDecfPvii(int handle, int source, int size, int count);

void SFILTER_unpackxalfinit(tUnknown003CA388* self, tUnknown003CA388Params* params)
{
    self->Unknown00 = SFILTER_unpackxalf;
    self->Unknown04 = SFILTER_unpackxalfrestore;
    self->Unknown2C = params->Unknown04;
    self->Unknown20 = 0;
    self->Unknown30 = params->Unknown24;
    self->Unknown24 = params->Unknown10;
    self->Unknown28 = params->Unknown14;
    self->Unknown1C = __Q23Snd12CEAXABLKDecf(__nw__Q23Snd12CEAXABLKDecfUi(0xA8));
    params->Unknown28 = SFILTER_unpackgetframexalf;
    if (self->Unknown30 < 3) {
        self->Unknown34 = params->Unknown00;
        self->Unknown38 = params->Unknown0C;
        self->Unknown3C = 0;
        self->Unknown40 = 0;
        self->Unknown44 = params->Unknown10;
        self->Unknown48 = params->Unknown14;
    } else {
        Feed__Q23Snd12CEAXABLKDecfPvii(self->Unknown1C, params->Unknown00, self->Unknown24 * 4, self->Unknown24);
    }
}
#endif
