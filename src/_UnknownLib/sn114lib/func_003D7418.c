#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7418", func_003D7418);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

/* Local: func_003D80B0 declares D_0044FFF8 as unsigned int[][8], so the voice struct can't go in sn114lib.h yet. */
typedef struct {
    char pad0[2];
    unsigned short timeout; /* 0x2: 0 = never times out */
    unsigned short level;   /* 0x4 */
    char pad6[3];
    signed char priority;   /* 0x9 */
    unsigned char flags;    /* 0xA */
} UnkSound;

typedef struct {
    unsigned int age;     /* 0x0 */
    unsigned short sub;   /* 0x4 */
    unsigned char active; /* 0x6 */
    unsigned char slot;   /* 0x7 */
    short busy;           /* 0x8 */
    short next;           /* 0xA */
    UnkSound* sound;      /* 0xC */
    int data[20];         /* 0x10 */
} UnkVoice;

typedef struct {
    int counts[8];        /* 0x00 */
    int a[8];             /* 0x20 */
    int b[8];             /* 0x40 */
    int stolen;           /* 0x60 */
    UnkVoice voices[16];  /* 0x64 */
} UnkVoiceState;

extern UnkVoiceState D_0044FFF8;
extern int D_004A4840;            /* gp+0x1750 */
extern unsigned short D_004A4844; /* gp+0x1754 */
extern int D_004A4848;            /* gp+0x1758: re-entry guard */

UnkSound* func_003D7110(UnkKey* key);
int func_003D72A0(unsigned int level, int slot, int flag);

/* func_003D84A0 in indexed form, as it was inlined here (sn114lib.h's pointer form keeps one induction pointer; retail has two). */
static __inline__ int UnkBank_find2(UnkKey* key, UnkBankEntry** out) {
    int found = 0;
    int i;

    for (i = 0; i < 8; i++) {
        if (D_0044FFB8[i].bank != 0 && D_0044FFB8[i].bank->b9 == key->b2 && D_0044FFB8[i].bank->b8 == key->b3) {
            *out = &D_0044FFB8[i];
            found = 1;
            break;
        }
    }
    return found;
}

/* func_003D81F0, inlined. */
static __inline__ int UnkBank_value(UnkKey* key, int* value) {
    UnkBankEntry* entry;
    int result = 0;

    if (UnkBank_find2(key, &entry)) {
        result = 1;
        *value = entry->value;
    }
    return result;
}

int func_003D7418(int* data) {
    UnkKey key;
    UnkSound* rec;
    int slot;
    int linked;
    int v;
    int i;
    unsigned int now;
    int ok = 0;
    int prev = -1;
    int last = -1;

    if (D_004A4848 == 0) {
        D_004A4848 = 1;
        key = *(UnkKey*)data;
        rec = func_003D7110(&key);
        if (rec != 0) {
            UnkSound* src;
            if (!UnkBank_value(&key, &slot)) {
                goto end;
            }
            linked = (rec->flags >> 5) & 1;
            if (linked) {
                unsigned int bb = D_0044FFF8.b[slot];
                unsigned int aa = D_0044FFF8.a[slot];
                int good = aa < 16;
                if (bb >= 16) {
                    good = 0;
                }
                if (!good) {
                    goto end;
                }
                last = bb;
                prev = aa;
                src = D_0044FFF8.voices[last].sound;
            } else {
                if (rec->priority < func_003DB5C0(100, -1)) {
                    goto end;
                }
                src = rec;
            }
            v = func_003D72A0(src->level, slot, linked);
            if (v < 0) {
                if (linked) {
                    func_003D7C38(last);
                }
                goto end;
            }
            now = func_003DB9A0();
            if (now == D_004A4840) {
                D_004A4844++;
            } else {
                D_004A4844 = 0;
            }
            D_004A4840 = now;
            D_0044FFF8.voices[v].sound = rec;
            D_0044FFF8.voices[v].slot = slot;
            D_0044FFF8.voices[v].sub = D_004A4844;
            D_0044FFF8.voices[v].age = now;
            D_0044FFF8.voices[v].next = -1;
            D_0044FFF8.voices[v].busy = linked;
            if (linked) {
                D_0044FFF8.voices[prev].next = v;
            }
            for (i = 0; i < 20; i++) {
                D_0044FFF8.voices[v].data[i] = data[i];
            }
            if (!linked) {
                D_0044FFF8.counts[slot]++;
            }
            D_0044FFF8.voices[v].active = 1;
            D_0044FFF8.a[slot] = v;
            if (!linked) {
                D_0044FFF8.b[slot] = v;
            }
            ok = 1;
        }
    }
end:
    D_004A4848 = 0;
    return ok;
}
#endif
