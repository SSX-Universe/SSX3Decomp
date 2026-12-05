#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6CC0", func_003D6CC0);
#ifdef SKIP_ASM
extern int D_004A4820; /* gp+0x1730; set to 0x1789A34 once the library is initialised */
typedef struct {
    unsigned short id;    /* 0x0 */
    unsigned short subId; /* 0x2 */
    char pad4[6];
    unsigned short limit; /* 0xA */
} UnkSlot_004A4824;

extern UnkSlot_004A4824** D_004A4824; /* gp+0x1734: slot table */
extern int D_004A4828;                /* gp+0x1738: slot count */

UnkSlot_004A4824* func_003D6CC0(int index) {
    UnkSlot_004A4824* result = 0;

    if (D_004A4820 == 0x1789A34 && D_004A4824 != 0) {
        result = D_004A4824[index];
    }
    return result;
}
#endif
