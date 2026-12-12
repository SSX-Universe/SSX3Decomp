#include "common.h"
#include "lib/spch/spchpriv.h"

INCLUDE_ASM("lib/spch/spchbank", SPCH_AddBank);
#ifdef SKIP_ASM

/* The first free bank slot, or -1 (an inline in the original; no source name). */
static __inline__ int findFreeBank(void) {
    int i, idx;
    idx = -1;
    for (i = 0; i < gNumBanks; i++) {
        if (gVoxBanks[i] == 0) {
            idx = i;
            break;
        }
    }
    return idx;
}

int SPCH_AddBank(VOXBANKHDR* s) {
    int result = -1;
    int i;

    if (gVoxBanks != 0) {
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
        result = findFreeBank();
        if (result >= 0) {
            if (s->flags & 0x80) {
                unsigned char* bm = SLOT_DATA(s);
                int w = s->width;
                int n = bm[0];
                if (n > 0) {
                    unsigned int r = (unsigned int)gGameNum % n;
                    unsigned int start = r * w / n;
                    unsigned int end = (r + 1) * w / n;
                    int bit = start & 7;
                    unsigned int byte = (start >> 3) + 1;
                    int count = end - start;
                    int j;
                    for (j = 0; j < count; j++) {
                        bm[byte] |= 1 << bit;
                        bit++;
                        if (bit == 8) {
                            bit = 0;
                            byte++;
                        }
                    }
                }
            }
            gVoxBanks[result] = s;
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

    if (gSPCH_Initialized != 0) {
        gGameNum = a;
        if (gVoxBanks != 0) {
            for (i = 0; i < gNumBanks; i++) {
                slot = gVoxBanks[i];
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

    gNumBanks = count;
    gVoxBanks = table;
    if (table != 0) {
        for (i = 0; i < gNumBanks; i++) {
            gVoxBanks[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_FreeBank);
#ifdef SKIP_ASM

void SPCH_FreeBank(int index) {
    if (gVoxBanks != 0) {
        gVoxBanks[index] = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchbank", SPCH_GetBankPtr);
#ifdef SKIP_ASM

VOXBANKHDR* SPCH_GetBankPtr(int index) {
    VOXBANKHDR* result = 0;

    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC && gVoxBanks != 0) {
        result = gVoxBanks[index];
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_TestSubBankBounds);
#ifdef SKIP_ASM

int iSPCH_TestSubBankBounds(int index, unsigned int value) {
    int result = 0;

    if (gVoxBanks != 0 && index >= 0) {
        VOXBANKHDR* slot = gVoxBanks[index];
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
    gVoxBanks = 0;
    gNumBanks = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_InitBanks);
#ifdef SKIP_ASM

void iSPCH_InitBanks(void) {
    gVoxBanks = 0;
    gNumBanks = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchbank", iSPCH_FindBank);
#ifdef SKIP_ASM

int iSPCH_FindBank(unsigned short id) {
    short i;

    if (gVoxBanks != 0) {
        for (i = 0; i < gNumBanks; i++) {
            if (gVoxBanks[i] != 0 && gVoxBanks[i]->id == id) {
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

    if (gVoxBanks != 0) {
        for (i = 0; i < gNumBanks; i++) {
            if (gVoxBanks[i] != 0 && gVoxBanks[i]->id == id && gVoxBanks[i]->subId == subId) {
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
void iSPCH_SetCycleBits(VOXBANKHDR* slot) {
    unsigned char* data = SLOT_DATA(slot);
    int n = data[0];
    int width;
    unsigned int r;
    unsigned int first;
    unsigned int last;
    unsigned int bit;
    unsigned int byte;
    int count;
    int j;

    if (n > 0) {
        width = slot->width;
        r = (unsigned int)gGameNum % n;
        first = r * width / n;
        last = (r + 1) * width / n;
        bit = first & 7;
        byte = (first >> 3) + 1;
        count = last - first;
        for (j = 0; j < count; j++) {
            data[byte] |= 1 << bit;
            bit++;
            if (bit == 8) {
                bit = 0;
                byte++;
            }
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

    for (i = 0; i < gNumBanks; i++) {
        if (gVoxBanks[i] == 0) {
            result = i;
            break;
        }
    }
    return result;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int gNumBanks = 0;
#endif
