#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D4898", PATHI_sampleoffset);
#ifdef SKIP_ASM
typedef struct {
    short Unknown0;
    short Unknown2;
} tUnknown003D4898Item;

typedef struct {
    char Unknown00[0x12];
    unsigned short Unknown12;
} tUnknown003D4898Header;

typedef struct {
    int Unknown0;
    int Unknown4;
} tUnknown003D4898Entry;

typedef struct {
    char Unknown00[0x34];
    tUnknown003D4898Header* Unknown34;
    short* Unknown38;
    char Unknown3C[0x14];
    tUnknown003D4898Entry* Unknown50;
} tUnknown0044F420;

extern tUnknown0044F420* D_0044F420[];

int PATHI_sampleoffset(int index)
{
    int result = 0;
    if (index < 0 || index >= D_0044F420[0]->Unknown34->Unknown12) {
        return 0;
    }
    {
        tUnknown003D4898Item* item = (tUnknown003D4898Item*)D_0044F420[0]->Unknown34 + D_0044F420[0]->Unknown38[index];
    int n = item->Unknown0;
    if (n > 0) {
        n--;
        result = D_0044F420[0]->Unknown50[n].Unknown0;
    }
    }
    return result;
}
#endif
