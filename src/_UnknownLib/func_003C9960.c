#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9960", SFILTER_unpackmtpfinit);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0xC];
    int Unknown0C;
    char Unknown10[0xC];
    int Unknown1C;
    char Unknown20[4];
    int Unknown24;
} tUnknown003C9960Params;

typedef struct {
    void* Unknown00;
    void* Unknown04;
    char Unknown08[0x14];
    int Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
    short Unknown2C;
    char Unknown2E[2];
    int Unknown30;
    int Unknown34;
    char Unknown38;
} tUnknown003C9960;

void SFILTER_unpackmtpf();
void SFILTER_unpackmtpfrestore();
int SNDDRV_getmastervoice(int source);
int SNDPKTPLAYI_voicetopackethandle(int value);
int SNDDRV_getsamplechan(int source);
int __nw__Q23Snd10CMTBLKDecfUi(int size);
int __Q23Snd10CMTBLKDecf(int memory);

void SFILTER_unpackmtpfinit(tUnknown003C9960* self, tUnknown003C9960Params* params)
{
    self->Unknown00 = SFILTER_unpackmtpf;
    self->Unknown24 = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(params->Unknown1C));
    self->Unknown38 = SNDDRV_getsamplechan(params->Unknown1C);
    self->Unknown1C = 0;
    self->Unknown2C = 0;
    self->Unknown30 = params->Unknown24;
    self->Unknown20 = params->Unknown0C;
    self->Unknown04 = SFILTER_unpackmtpfrestore;
    self->Unknown34 = __Q23Snd10CMTBLKDecf(__nw__Q23Snd10CMTBLKDecfUi(0xD68));
    self->Unknown28 = 0;
}
#endif
