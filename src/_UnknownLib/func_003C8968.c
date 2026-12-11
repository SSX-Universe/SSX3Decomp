#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8968", MIX_audio);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[5];
    unsigned char Unknown05;
    char Unknown06[6];
    unsigned short Unknown0C;
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;

void MIX_audioslice(int* values, int count);

void MIX_audio(int* source, int count)
{
    int values[8];
    int i;
    for (i = 0; i < sndmix.Unknown05; i++) {
        values[i] = source[i];
    }
    while (count > 0) {
        MIX_audioslice(values, count < 0x201 ? count : 0x200);
        for (i = 0; i < sndmix.Unknown05; i++) {
            values[i] += sndmix.Unknown0C;
        }
        count -= 0x200;
    }
}
#endif
