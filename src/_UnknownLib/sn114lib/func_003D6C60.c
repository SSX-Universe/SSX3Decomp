#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6C60", func_003D6C60);
#ifdef SKIP_ASM
typedef struct {
    unsigned short id;    /* 0x0 */
    unsigned short subId; /* 0x2 */
    char pad4[6];
    unsigned short limit; /* 0xA */
} UnkSlot_004A4824;

extern UnkSlot_004A4824** D_004A4824; /* gp+0x1734: slot table */
extern int D_004A4828;                /* gp+0x1738: slot count */

void func_003D6C60(int count, UnkSlot_004A4824** table) {
    int i;

    D_004A4828 = count;
    D_004A4824 = table;
    if (table != 0) {
        for (i = 0; i < D_004A4828; i++) {
            D_004A4824[i] = 0;
        }
    }
}
#endif
