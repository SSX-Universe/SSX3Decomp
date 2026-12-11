#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9420", SFILTER_unpackmtfinit);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    char Unknown04[8];
    int Unknown0C;
    char Unknown10[0x14];
    int Unknown24;
    void (*Unknown28)();
} tUnknown003C9420Params;

typedef struct {
    int (*Unknown00)();
    void (*Unknown04)();
    char Unknown08[0x14];
    int Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
} tUnknown003C9420;

typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08;
} tUnknown003CE078;

int SFILTER_unpackmtf();
void SFILTER_unpackmtfrestore();
void SFILTER_unpackgetframemtf();
int __nw__Q23Snd10CMTBLKDecfUi(int size);
int __Q23Snd10CMTBLKDecf(int memory);
tUnknown003CE078 GetState__Q23Snd10CMTBLKDecf(int handle);
void SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(int handle, tUnknown003CE078* request, int flags);
void SetCodecVersion__Q23Snd10CMTBLKDecfi(int handle, int mode);
void Feed__Q23Snd10CMTBLKDecfPvii(int handle, int source, int size, int count);

void SFILTER_unpackmtfinit(tUnknown003C9420* self, tUnknown003C9420Params* params)
{
    tUnknown003CE078 request;
    tUnknown003CE078 status;
    self->Unknown00 = SFILTER_unpackmtf;
    self->Unknown1C = params->Unknown0C;
    self->Unknown20 = 0;
    self->Unknown24 = params->Unknown24;
    params->Unknown28 = SFILTER_unpackgetframemtf;
    self->Unknown04 = SFILTER_unpackmtfrestore;
    self->Unknown28 = __Q23Snd10CMTBLKDecf(__nw__Q23Snd10CMTBLKDecfUi(0xD68));
    status = GetState__Q23Snd10CMTBLKDecf(self->Unknown28);
    request = status;
    request.Unknown08 = 1;
    SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(self->Unknown28, &request, 0);
    if (self->Unknown24 < 3) {
        SetCodecVersion__Q23Snd10CMTBLKDecfi(self->Unknown28, 0);
    } else {
        SetCodecVersion__Q23Snd10CMTBLKDecfi(self->Unknown28, 1);
    }
    Feed__Q23Snd10CMTBLKDecfPvii(self->Unknown28, params->Unknown00, self->Unknown1C * 4, self->Unknown1C);
}
#endif
