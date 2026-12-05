#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6BC0", func_003D6BC0);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

void func_003D6BC0(int a) {
    int i;
    UnkSlot_004A4824* slot;

    if (D_004A4820 != 0) {
        D_004A4834 = a;
        if (D_004A4824 != 0) {
            for (i = 0; i < D_004A4828; i++) {
                slot = D_004A4824[i];
                if (slot != 0 && (slot->flags & 0x80)) {
                    func_003D7038(slot);
                    func_003D6F80(slot);
                }
            }
        }
    }
}
#endif
