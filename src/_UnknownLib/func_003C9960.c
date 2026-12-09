#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9960", func_003C9960);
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

void func_003C96F0();
void func_003C9938();
int func_003CE0E0(int source);
int SNDPKTPLAYI_voicetopackethandle(int value);
int func_003CE118(int source);
int func_003CD1A8(int size);
int func_003CDDB8(int memory);

void func_003C9960(tUnknown003C9960* self, tUnknown003C9960Params* params)
{
    self->Unknown00 = func_003C96F0;
    self->Unknown24 = SNDPKTPLAYI_voicetopackethandle(func_003CE0E0(params->Unknown1C));
    self->Unknown38 = func_003CE118(params->Unknown1C);
    self->Unknown1C = 0;
    self->Unknown2C = 0;
    self->Unknown30 = params->Unknown24;
    self->Unknown20 = params->Unknown0C;
    self->Unknown04 = func_003C9938;
    self->Unknown34 = func_003CDDB8(func_003CD1A8(0xD68));
    self->Unknown28 = 0;
}
#endif
