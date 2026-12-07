#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4898", func_003C4898);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    char Unknown4[0xC];
} tUnknown0050AD00Entry;

typedef struct {
    char Unknown000[0xCC0];
    volatile signed char Unknown0CC0;
    char Unknown0CC1[3];
    unsigned int Unknown0CC4;
    tUnknown0050AD00Entry Unknown0CC8[28];
} tUnknown0050AD00;

typedef struct {
    char Unknown000[0x180];
    unsigned int Unknown180;
} tUnknown0050A8E8;

extern tUnknown0050AD00 D_0050AD00;
extern tUnknown0050A8E8 D_0050A8E8;
void func_003C4450(int arg);

int func_003C4898(int id)
{
    if (D_0050AD00.Unknown0CC0 > 0) {
        int i;
        for (i = 0; i < 28; i++) {
            if (D_0050AD00.Unknown0CC8[i].Unknown0 == id) {
                if (D_0050AD00.Unknown0CC4 + 500 < D_0050A8E8.Unknown180) {
                    func_003C4450(0);
                }
                return 0;
            }
        }
    }
    return 1;
}
#endif
