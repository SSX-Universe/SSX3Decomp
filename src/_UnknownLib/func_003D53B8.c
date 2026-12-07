#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D53B8", func_003D53B8);
#ifdef SKIP_ASM
int func_003D3030(int id);
int func_003D11B8(int id, int* info);

int func_003D53B8(int group, int bit)
{
    int info[12];
    int i;
    for (i = 1; i >= 0; i--) {
        int id = ((0x10000000 << i) | (0x01000000 << group)) + (1 << bit);
        if (func_003D3030(id) >= 0) {
            func_003D11B8(id, info);
            if (info[0] >= 0) {
                return id;
            }
        }
    }
    return 0;
}
#endif
