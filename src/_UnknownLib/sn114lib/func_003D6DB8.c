#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6DB8", func_003D6DB8);
#ifdef SKIP_ASM
typedef struct {
    unsigned short id;    /* 0x0 */
    unsigned short subId; /* 0x2 */
    char pad4[6];
    unsigned short limit; /* 0xA */
} UnkSlot_004A4824;

extern UnkSlot_004A4824** D_004A4824; /* gp+0x1734: slot table */
extern int D_004A4828;                /* gp+0x1738: slot count */

int func_003D6DB8(unsigned short id, unsigned short subId) {
    short i;

    if (D_004A4824 != 0) {
        for (i = 0; i < D_004A4828; i++) {
            if (D_004A4824[i] != 0 && D_004A4824[i]->id == id && D_004A4824[i]->subId == subId) {
                return i;
            }
        }
    }
    return -1;
}
#endif
