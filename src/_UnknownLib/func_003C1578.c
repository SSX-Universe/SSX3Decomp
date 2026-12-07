#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C1578", func_003C1578);
#ifdef SKIP_ASM
#include "eekernel.h"

typedef struct {
    char Unknown00[0xC];
    int Unknown0C;
    int Unknown10;
} tUnknown003C1578;

typedef struct {
    char Unknown0000[0x1AA4];
    int Unknown1AA4; // a semaphore id
    char Unknown1AA8[0x5C];
    int Unknown1B04;
} tUnknown0050AD00;

extern tUnknown0050AD00 D_0050AD00;
void func_003C4918(int id);

void func_003C1578(tUnknown003C1578* message)
{
    switch (message->Unknown10) {
    case 2:
        func_003C4918(message->Unknown0C);
        break;
    case 0:
        D_0050AD00.Unknown1B04 = message->Unknown0C;
        iSignalSema(D_0050AD00.Unknown1AA4);
        break;
    case 3:
        break;
    }
}
#endif
