#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8598", func_003C8598);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00;
    char Unknown01;
    char Unknown02[0x1A];
    float Unknown1C[7];
    float Unknown38[10];
} tUnknown515B40Entry;

typedef struct {
    char Unknown000[0x1DC];
    tUnknown515B40Entry* Unknown1DC;
} tUnknown00515B40;

extern tUnknown00515B40 D_00515B40;

void func_003C8598(int entry, int index, float value)
{
    D_00515B40.Unknown1DC[entry].Unknown38[index] = value;
    D_00515B40.Unknown1DC[entry].Unknown01 = 1;
}
#endif
