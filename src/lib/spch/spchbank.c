#include "common.h"
#include "lib/spch/spchpriv.h"

INCLUDE_ASM("lib/spch/spchbank", SPCH_AddBank);
#ifdef SKIP_ASM

int SPCH_AddBank(VOXBANKHDR* s) {
    int result = -1;
    int i;

    if (D_004A4824 != 0) {
        if (s->count != 0) {
            unsigned char* p = SLOT_DATA(s);
            int skip = 0;
            if (s->flags & 0x80) {
                skip = (s->width + 7) / 8 + 1;
            }
            p += skip;
            if (p[0] != 0) {
                goto end;
            }
            for (i = 0; i < s->count; i++) {
                if (p[i + 1] != 0xFF) {
                    goto end;
                }
            }
        }
        {
            int idx = -1;
            for (i = 0; i < D_004A4828; i++) {
                if (D_004A4824[i] == 0) {
                    idx = i;
                    break;
                }
            }
            result = idx;
        }
        if (result >= 0) {
            if (s->flags & 0x80) {
                unsigned char* bm = SLOT_DATA(s);
                unsigned int n = bm[0];
                if ((int)n > 0) {
                    unsigned int r = (unsigned int)D_004A4834 % n;
                    unsigned int start = r * s->width / n;
                    unsigned int end = (r + 1) * s->width / n;
                    int bit = start & 7;
                    unsigned char* q = bm + (start >> 3) + 1;
                    int count = end - start;
                    if (count > 0) {
                        do {
                            *q |= 1 << bit;
                            bit++;
                            if (bit == 8) {
                                bit = 0;
                                q++;
                            }
                        } while (--count != 0);
                    }
                }
            }
            D_004A4824[result] = s;
        }
    }
end:
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_ReinitBanks);
#ifdef SKIP_ASM

void SPCH_ReinitBanks(int a) {
    int i;
    VOXBANKHDR* slot;

    if (D_004A4820 != 0) {
        D_004A4834 = a;
        if (D_004A4824 != 0) {
            for (i = 0; i < D_004A4828; i++) {
                slot = D_004A4824[i];
                if (slot != 0 && (slot->flags & 0x80)) {
                    iSPCH_ClearCycleBits(slot);
                    iSPCH_SetCycleBits(slot);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_GetBankPtrMemSize);
#ifdef SKIP_ASM
int SPCH_GetBankPtrMemSize(int count) {
    return count * 4;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_InitBankMem);
#ifdef SKIP_ASM

void SPCH_InitBankMem(int count, VOXBANKHDR** table) {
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

INCLUDE_ASM("lib/spch/spchbank", SPCH_FreeBank);
#ifdef SKIP_ASM

void SPCH_FreeBank(int index) {
    if (D_004A4824 != 0) {
        D_004A4824[index] = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_GetBankPtr);
#ifdef SKIP_ASM

VOXBANKHDR* SPCH_GetBankPtr(int index) {
    VOXBANKHDR* result = 0;

    if (D_004A4820 == SN114LIB_INIT_MAGIC && D_004A4824 != 0) {
        result = D_004A4824[index];
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_TestSubBankBounds);
#ifdef SKIP_ASM

int iSPCH_TestSubBankBounds(int index, unsigned int value) {
    int result = 0;

    if (D_004A4824 != 0 && index >= 0) {
        VOXBANKHDR* slot = D_004A4824[index];
        if (slot->limit != 0xFFFF) {
            result = value < slot->limit;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_DisposeBanks);
#ifdef SKIP_ASM

void iSPCH_DisposeBanks(void) {
    D_004A4824 = 0;
    D_004A4828 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_InitBanks);
#ifdef SKIP_ASM

void iSPCH_InitBanks(void) {
    D_004A4824 = 0;
    D_004A4828 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_FindBank);
#ifdef SKIP_ASM

int iSPCH_FindBank(unsigned short id) {
    short i;

    if (D_004A4824 != 0) {
        for (i = 0; i < D_004A4828; i++) {
            if (D_004A4824[i] != 0 && D_004A4824[i]->id == id) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_FindSubBank);
#ifdef SKIP_ASM

int iSPCH_FindSubBank(unsigned short id, unsigned short subId) {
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

INCLUDE_ASM("lib/spch/spchbank", iSPCHBank_GetSampleTimeInQueue);
#ifdef SKIP_ASM

int iSPCHBank_GetSampleTimeInQueue(VOXBANKHDR* slot, int value) {
    int count = slot->count;
    int result = 0;
    int skip;
    int idx;
    int i;
    unsigned char* data;
    unsigned char* ring;

    if (count > 0) {
        data = SLOT_DATA(slot);
        skip = 0;
        if (slot->flags & 0x80) {
            skip = (slot->width + 7) / 8 + 1;
        }
        ring = data + skip;
        i = 0;
        idx = ring[0];
        idx--;
        ring++;
        do {
            if (idx < 0) {
                idx = count - 1;
            }
            if (ring[idx] == value) {
                result = i + 1;
                break;
            }
            i++;
            idx--;
        } while (i < count);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCHBank_AddToQueue);
#ifdef SKIP_ASM

void iSPCHBank_AddToQueue(VOXBANKHDR* slot, int value) {
    unsigned int count = slot->count;
    int skip = 0;
    unsigned char* data;
    unsigned char* ring;
    unsigned char pos;

    if (count != 0) {
        data = SLOT_DATA(slot);
        if (slot->flags & 0x80) {
            skip = (slot->width + 7) / 8 + 1;
        }
        ring = data + skip;
        pos = ring[0];
        if (pos < count) {
            ring[pos + 1] = value;
        }
        pos++;
        if (!(pos < (unsigned int)slot->count)) {
            pos = 0;
        }
        ring[0] = pos;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_SetCycleBits);
#ifdef SKIP_ASM
// 99.8%: same behaviour, see docs/problematic_functions.md.
void iSPCH_SetCycleBits(VOXBANKHDR* slot) {
    unsigned char* data = SLOT_DATA(slot);
    int n = data[0];
    int width;
    unsigned int r;
    unsigned int first;
    unsigned int bit;
    int remaining;
    unsigned char* p;

    if (n > 0) {
        width = slot->width;
        r = (unsigned int)D_004A4834 % n;
        first = r * width / n;
        remaining = (r + 1) * width / n - first;
        bit = first & 7;
        first = (first >> 3) + 1;
        if (remaining > 0) {
            p = data + first;
            do {
                *p |= 1 << bit;
                bit++;
                if (bit == 8) {
                    bit = 0;
                    p++;
                }
            } while (--remaining != 0);
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_ClearCycleBits);
#ifdef SKIP_ASM

void iSPCH_ClearCycleBits(VOXBANKHDR* slot) {
    unsigned char* data = SLOT_DATA(slot);
    int n;
    int i;

    if (data[0] != 0) {
        n = (slot->width + 7) / 8;
        for (i = 1; i <= n; i++) {
            data[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_FindInsertPosition);
#ifdef SKIP_ASM

int iSPCH_FindInsertPosition(void) {
    int result = -1;
    int i;

    for (i = 0; i < D_004A4828; i++) {
        if (D_004A4824[i] == 0) {
            result = i;
            break;
        }
    }
    return result;
}
#endif
