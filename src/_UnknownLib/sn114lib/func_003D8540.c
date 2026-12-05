#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8540", func_003D8540);
#ifdef SKIP_ASM
typedef struct {
    int count;
    unsigned short* ids;
} UnkIdList;

int func_003D8540(unsigned short id, UnkIdList* list) {
    int found = 0;
    int i;

    for (i = 0; i < list->count; i++) {
        if (list->ids[i] == id) {
            found = 1;
            break;
        }
    }
    return found;
}
#endif
