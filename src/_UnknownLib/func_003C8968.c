#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8968", func_003C8968);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[5];
    unsigned char Unknown05;
    char Unknown06[6];
    unsigned short Unknown0C;
} tUnknown00515B40;

extern tUnknown00515B40 D_00515B40;

void func_003C85D0(int* values, int count);

void func_003C8968(int* source, int count)
{
    int values[8];
    int i;
    for (i = 0; i < D_00515B40.Unknown05; i++) {
        values[i] = source[i];
    }
    while (count > 0) {
        func_003C85D0(values, count < 0x201 ? count : 0x200);
        for (i = 0; i < D_00515B40.Unknown05; i++) {
            values[i] += D_00515B40.Unknown0C;
        }
        count -= 0x200;
    }
}
#endif
