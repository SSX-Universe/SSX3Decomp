#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF9D8", func_003CF9D8);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08;
} tUnknown003CF9D8Params;

typedef struct {
    char Unknown00[0x1C];
    int Unknown1C; // the buffer, aligned to 16 bytes
    int Unknown20; // the allocation
    int Unknown24;
    int Unknown28; // the buffer's length in words
    char Unknown2C[4];
    float Unknown30;
    float Unknown34;
} tUnknown003CF9D8;

void func_003CF958(tUnknown003CF9D8* self);
int func_003CFB38(int a, int b);
void* SNDMEMI_allocz__Fi(int size);
void* memset(void* dest, int value, int size);

void func_003CF9D8(tUnknown003CF9D8* self, tUnknown003CF9D8Params* params)
{
    int first = params->Unknown00 >> 1;
    int second = params->Unknown04 >> 8;
    int third = params->Unknown08 >> 8;
    int words;
    int bytes;
    unsigned int aligned;
    func_003CF958(self);
    self->Unknown30 = (float)first * 0.00787401572f;
    self->Unknown34 = -self->Unknown30;
    words = func_003CFB38(second, third);
    bytes = words << 2;
    self->Unknown28 = words;
    self->Unknown20 = (int)SNDMEMI_allocz__Fi(bytes + 0x10);
    aligned = ((unsigned int)self->Unknown20 + 0xF) >> 4 << 4;
    self->Unknown1C = aligned;
    memset((void*)aligned, 0, bytes);
    self->Unknown24 = 0;
}
#endif
