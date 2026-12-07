#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3140", func_003D3140);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x54];
    int Unknown54;
} tUnknown003D5290;

extern unsigned char D_0044F42C[];
extern int D_0044F430[];
extern int D_0044F420[];

int func_003D5450(int value);
tUnknown003D5290* func_003D5290(int id);
int func_002AE328(int handle, int value);

int func_003D3140(int id, int value)
{
    int result = 0;
    tUnknown003D5290* entry;
    if (!D_0044F42C[0] || D_0044F430[0] || !func_003D5450(-1)) {
        return -0x12;
    }
    entry = func_003D5290(id);
    if (entry) {
        result = func_002AE328(entry->Unknown54, value);
    }
    D_0044F430[0] = 0;
    D_0044F420[0] = 0;
    return result;
}
#endif
