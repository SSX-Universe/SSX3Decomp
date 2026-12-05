#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA5C8", func_003DA5C8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

typedef struct {
    short slot; /* 0x0 */
    short sub;  /* 0x2 */
} UnkSlotRef;

int func_003D6D50(unsigned short id);
int func_003D6DB8(unsigned short id, unsigned short subId);
int func_003D6CF8(int index, unsigned int value);

int func_003DA5C8(UnkKey* key, unsigned int* table, UnkSlotRef* out) {
    unsigned int sel = key->b2;
    unsigned int mode = key->b3;
    unsigned int id = key->id;
    int slot;
    int none = -1;

    out->sub = none;
    out->slot = none;
    switch (mode) {
    case 0:
        out->slot = func_003D6D50(id);
        break;
    case 1:
        if (sel >= 20) {
            out->slot = none;
        } else {
            out->slot = func_003D6DB8(id, *(unsigned short*)&table[sel]);
        }
        break;
    case 2:
        slot = func_003D6D50(id);
        if (func_003D6CF8(slot, table[sel])) {
            out->sub = *(unsigned short*)&table[sel];
        } else {
            slot = -1;
        }
        out->slot = slot;
        break;
    }
    if (out->slot > -1) {
        return 1;
    }
    return 0;
}
#endif
