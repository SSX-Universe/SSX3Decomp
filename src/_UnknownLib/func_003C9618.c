#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9618", SFILTER_unpackmtlfinit);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    char Unknown08[8];
    int Unknown10;
    int Unknown14;
    char Unknown18[0x10];
    void (*Unknown28)();
} tUnknown003C9618Params;

typedef struct {
    int (*Unknown00)();
    void (*Unknown04)();
    char Unknown08[0x14];
    int Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
    int Unknown2C;
} tUnknown003C9618;

typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08;
} tUnknown003CE078;

int SFILTER_unpackmtlf();
void SFILTER_unpackmtlfrestore();
void SFILTER_unpackgetframemtlf();
int __nw__Q23Snd10CMTBLKDecfUi(int size);
int __Q23Snd10CMTBLKDecf(int memory);
tUnknown003CE078 GetState__Q23Snd10CMTBLKDecf(int handle);
void SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(int handle, tUnknown003CE078* request, int flags);
int Feed__Q23Snd10CMTBLKDecfPvii(int handle, int source, int size, int count);

void SFILTER_unpackmtlfinit(tUnknown003C9618* self, tUnknown003C9618Params* params)
{
    tUnknown003CE078 request;
    tUnknown003CE078 status;
    self->Unknown00 = SFILTER_unpackmtlf;
    self->Unknown04 = SFILTER_unpackmtlfrestore;
    self->Unknown2C = params->Unknown04;
    self->Unknown20 = 0;
    self->Unknown24 = params->Unknown10;
    self->Unknown28 = params->Unknown14;
    self->Unknown1C = __Q23Snd10CMTBLKDecf(__nw__Q23Snd10CMTBLKDecfUi(0xD68));
    status = GetState__Q23Snd10CMTBLKDecf(self->Unknown1C);
    request = status;
    request.Unknown08 = 1;
    SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(self->Unknown1C, &request, 0);
    Feed__Q23Snd10CMTBLKDecfPvii(self->Unknown1C, params->Unknown00, self->Unknown24 * 4, self->Unknown24);
    params->Unknown28 = SFILTER_unpackgetframemtlf;
}
#endif
