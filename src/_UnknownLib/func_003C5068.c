#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5068", func_003C5068);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[4];
    short Unknown04[0xF];
    char Unknown22;
    unsigned char Unknown23;
    unsigned short Unknown24;
    char Unknown26[0x66];
} tUnknown0050A8E8Entry;

typedef struct {
    char Unknown00[0x2F];
    unsigned char Unknown2F;
    unsigned char Unknown30;
    char Unknown31[0x1BF];
    tUnknown0050A8E8Entry* Unknown1F0;
} tUnknown0050A8E8;

extern tUnknown0050A8E8 D_0050A8E8;

void func_003C8E28(int voice, int channel, int value);

int func_003C5068(int index, int value)
{
    tUnknown0050A8E8Entry* entry = &D_0050A8E8.Unknown1F0[index];
    if (entry->Unknown24 & 4) {
        int i;
        for (i = 0; i < entry->Unknown23; i++) {
            func_003C8E28(entry->Unknown04[i] - (D_0050A8E8.Unknown30 + D_0050A8E8.Unknown2F), i, value);
        }
        return 0;
    }
    return -7;
}
#endif
