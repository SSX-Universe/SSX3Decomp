#include "common.h"

// A record of a sorted table (0x34 bytes, ordered by the word at 0x14; no source names).
struct tUnknownKeyRecord {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ unsigned int key;
    /* 0x18 */ char Unknown18[0x1C];
};

struct tUnknownKeyTable {
    /* 0x0 */ tUnknownKeyRecord* records;
    /* 0x4 */ int count;
};

INCLUDE_ASM("_UnknownLib/func_003AF258", func_003AF258__FP16tUnknownKeyTableUi);
#ifdef SKIP_ASM
// 89.50%, see docs/problematic_functions.md. Binary search: the last record whose key is below the given one (the first when none is), 0 for an empty table.
tUnknownKeyRecord* func_003AF258(tUnknownKeyTable* table, unsigned int key)
{
    if (table->count == 0) {
        return 0;
    }
    int hi = table->count;
    tUnknownKeyRecord* records = table->records;
    int lo = -1;
    while (hi - lo >= 2) {
        int mid = (hi + lo) / 2;
        if (key <= records[mid].key) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    int i = hi - 1;
    if (i < 0) {
        i = 0;
    }
    i = (i < table->count - 1) ? i : table->count - 1;
    return &records[i];
}
#endif
