#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6CF8", func_003D6CF8);
#ifdef SKIP_ASM
typedef struct {
    unsigned short id;    /* 0x0 */
    unsigned short subId; /* 0x2 */
    char pad4[6];
    unsigned short limit; /* 0xA */
} UnkSlot_004A4824;

extern UnkSlot_004A4824** D_004A4824; /* gp+0x1734: slot table */
extern int D_004A4828;                /* gp+0x1738: slot count */

int func_003D6CF8(int index, unsigned int value) {
    int result = 0;

    if (D_004A4824 != 0 && index >= 0) {
        UnkSlot_004A4824* slot = D_004A4824[index];
        if (slot->limit != 0xFFFF) {
            result = value < slot->limit;
        }
    }
    return result;
}
#endif
