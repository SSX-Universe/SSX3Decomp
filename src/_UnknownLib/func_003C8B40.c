#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8B40", MIX_settimemult);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x4C];
    void* Unknown4C;
    char Unknown50[0x10];
} tUnknown515B40Entry;

extern tUnknown515B40Entry* D_00515D1C[];
void func_003CB110(void* data, int value);

void MIX_settimemult(int entry, int value)
{
    tUnknown515B40Entry* item = D_00515D1C[0] + entry;
    void* data = item->Unknown4C;
    if (data) {
        func_003CB110(data, value);
    }
}
#endif
