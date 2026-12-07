#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B8218", func_003B8218);
#ifdef SKIP_ASM
typedef struct {
    char Unknown0[0x14];
} tUnknown0050AAE0;

extern tUnknown0050AAE0 D_0050AAE0[];
extern tUnknown0050AAE0 D_0050AAF4[];
extern tUnknown0050AAE0 D_0050AB08[];

// A slot's entry in the table that the flags select.
tUnknown0050AAE0* func_003B8218(int index, int flags)
{
    switch (flags & 0x71C) {
    case 8:
        return &D_0050AB08[index];
    case 4:
        return &D_0050AAE0[index];
    case 0x100:
        return &D_0050AAF4[index];
    }
    return 0;
}
#endif
