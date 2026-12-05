#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA9C8", func_003DA9C8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    unsigned short id; /* 0x0 */
    char pad2[6];
    signed char need;  /* 0x8 */
} UnkRequest;

int func_003DA9C8(UnkRequest* req, int index) {
    int result = 1;

    if (req->id == D_00450660[index].id) {
        int need = req->need;
        if (need > 0 && D_00450660[index].value >= need) {
            result = 0;
        }
    }
    return result;
}
#endif
