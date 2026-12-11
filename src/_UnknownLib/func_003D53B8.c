#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D53B8", PATHI_findplayinghandle);
#ifdef SKIP_ASM
int PATH_getplayer(int id);
int PATH_status(int id, int* info);

int PATHI_findplayinghandle(int group, int bit)
{
    int info[12];
    int i;
    for (i = 1; i >= 0; i--) {
        int id = ((0x10000000 << i) | (0x01000000 << group)) + (1 << bit);
        if (PATH_getplayer(id) >= 0) {
            PATH_status(id, info);
            if (info[0] >= 0) {
                return id;
            }
        }
    }
    return 0;
}
#endif
