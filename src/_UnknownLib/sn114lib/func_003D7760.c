#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7760", func_003D7760);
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
extern int D_004506A0[];

typedef struct {
    int first;            /* 0x0 */
    unsigned short* rest; /* 0x4 */
} UnkVoiceArg;

typedef struct {
    char pad0[0x16];
    unsigned short level; /* 0x16 */
} UnkBankLevel;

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

int func_003D7760(UnkVoiceArg* arg, int slot) {
    unsigned int now;
    int i;
    int best = -1;
    unsigned int bestAge = 0xFFFFFFFF;
    int bestLevel = 0;
    unsigned int bestSub = 0;

    now = func_003DB9A0() + D_004A483C;
    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].active != 0 && D_0044FFF8.voices[i].slot == slot && D_0044FFF8.voices[i].busy == 0) {
            UnkSound* s = D_0044FFF8.voices[i].sound;
            int timedOut = 0;
            int locked = 0;
            int listed = 1;
            unsigned int age;

            if (arg != 0) {
                int found = 0;
                unsigned int id = *(unsigned short*)s;
                int j;
                for (j = 0; j < arg->first; j++) {
                    if (arg->rest[j] == id) {
                        found = 1;
                        break;
                    }
                }
                listed = found;
            }
            age = now - D_0044FFF8.voices[i].age;
            if (s->timeout != 0 && s->timeout < age) {
                timedOut = 1;
            }
            if (D_004506A0[slot] == 1 && (s->flags & 1)) {
                UnkKey key;
                UnkBankEntry* entry;
                int r = 0;
                key = *(UnkKey*)D_0044FFF8.voices[i].data;
                if (UnkBank_find2(&key, &entry)) {
                    if (s->level < ((UnkBankLevel*)entry->bank)->level) {
                        r = 1;
                    }
                }
                locked = r;
            }
            if (timedOut) {
                func_003D7C38(i);
            } else if (listed && !locked) {
                if (bestLevel < s->level) {
                    best = i;
                    bestAge = age;
                    bestLevel = s->level;
                    bestSub = D_0044FFF8.voices[best].sub;
                } else if (s->level == bestLevel) {
                    if (age < bestAge || (age == bestAge && bestSub < D_0044FFF8.voices[i].sub)) {
                        best = i;
                        bestAge = age;
                        bestSub = D_0044FFF8.voices[best].sub;
                    }
                }
            }
        }
    }
    return best;
}
#endif
