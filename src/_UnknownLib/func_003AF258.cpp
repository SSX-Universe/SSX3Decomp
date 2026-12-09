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
    int low;
    int high;
    int index;

    if (table->count == 0) {
        return 0;
    }
    low = -1;
    high = table->count;
    while (high - low >= 2) {
        int mid = (high + low) / 2;
        if (table->records[mid].key >= key) {
            high = mid;
        } else {
            low = mid;
        }
    }
    index = high - 1;
    if (index < 0) {
        index = 0;
    }
    if (index > table->count - 1) {
        index = table->count - 1;
    }
    return &table->records[index];
}
#endif
