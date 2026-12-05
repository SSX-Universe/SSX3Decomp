#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DB440", func_003DB440);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

int func_003DB440(UnkRecord* r, int id) {
    int n = r->b4 >> 2;
    int i = 0;
    int found = 0;

    for (; i < n; i++) {
        unsigned char* e = (unsigned char*)r + r->hdr[i] * 4;
        int j;
        if (e[2] == id) {
            found = 1;
            break;
        }
        for (j = 0; j < 4; j++) {
            if ((e + j)[8] == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
#endif
