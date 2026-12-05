#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7110", func_003D7110);
#ifdef SKIP_ASM
typedef struct {
    unsigned short id; /* 0x0 */
    unsigned char b2;  /* 0x2: matched against UnkBank.b9 */
    unsigned char b3;  /* 0x3: matched against UnkBank.b8 */
} UnkKey;

typedef struct {
    char pad0[8];
    unsigned char b8;     /* 0x8 */
    unsigned char b9;     /* 0x9 */
    char padA[6];
    unsigned short count; /* 0x10 */
    char pad12[6];
    unsigned short index[1]; /* 0x18: count entries, word offsets of the records */
} UnkBank;

typedef struct {
    UnkBank* bank;
    int value;
} UnkBankEntry;

extern UnkBankEntry D_0044FFB8[];

/* Inlined into func_003D7110 and func_003D81F0. */
static __inline__ int UnkBank_find(UnkKey* key, UnkBankEntry** out) {
    UnkBankEntry* entry = D_0044FFB8;
    int found = 0;
    int i;

    i = 0;
    do {
        if (entry->bank != 0 && entry->bank->b9 == key->b2 && entry->bank->b8 == key->b3) {
            *out = entry;
            found = 1;
            break;
        }
        i++;
        entry++;
    } while (i < 8);
    return found;
}

static __inline__ unsigned short* UnkBank_findRecord(UnkBank* b, unsigned short id) {
    unsigned short* record;
    int count = b->count;
    int i;

    for (i = 0; i < count; i++) {
        record = (unsigned short*)((char*)b + b->index[i] * 4);
        if (*record == id) {
            return record;
        }
    }
    return 0;
}

unsigned short* func_003D7110(UnkKey* key) {
    UnkBankEntry* entry;
    unsigned short* result = 0;

    if (UnkBank_find(key, &entry)) {
        result = UnkBank_findRecord(entry->bank, key->id);
    }
    return result;
}
#endif
