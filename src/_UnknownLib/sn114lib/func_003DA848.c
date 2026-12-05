#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA848", func_003DA848);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003DA848(UnkPattern* pat, UnkSlot_004A4824* s, unsigned int* masks) {
    int n = s->flags & 0xF;
    int result = 1;
    int i = 0;
    unsigned int* words = (unsigned int*)((unsigned char*)s + ((s->width * (n + 2) + 15) & 0x3FFC));

    for (; i < n; i++) {
        int id = pat->ids[i];
        if (id == 0 || id == 0xFF) {
            continue;
        }
        if (id != 0xFE) {
            if (!(words[i] & masks[id])) {
                result = 0;
                goto end;
            }
        }
    }
end:
    return result;
}
#endif
