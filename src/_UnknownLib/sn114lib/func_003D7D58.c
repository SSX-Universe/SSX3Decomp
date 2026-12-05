#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7D58", func_003D7D58);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

/* Local: func_003D80B0 declares D_0044FFF8 as unsigned int[][8], so this can't go in sn114lib.h yet. */
typedef struct {
    char pad0[9];
    signed char priority; /* 0x9: 100 = top */
    unsigned char flags;  /* 0xA: 0x4 = don't steal */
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

void func_003D7D58(int index) {
    unsigned int slot = D_0044FFF8.voices[index].slot;
    unsigned int age = D_0044FFF8.voices[index].age;
    unsigned int sub = D_0044FFF8.voices[index].sub;
    unsigned int vage;
    unsigned int vsub;
    int i;

    D_0044FFF8.stolen = 0;
    for (i = 0; i < 16; i++) {
        if (i == index) {
            continue;
        }
        if (!D_0044FFF8.voices[i].active || D_0044FFF8.voices[i].slot != slot || D_0044FFF8.voices[i].busy != 0) {
            continue;
        }
        vage = D_0044FFF8.voices[i].age;
        vsub = D_0044FFF8.voices[i].sub;
        if (vage < age || (vage == age && vsub < sub)) {
            if (!((D_0044FFF8.voices[i].sound->flags >> 2) & 1)) {
                func_003D7C38(i);
            }
        } else if (D_0044FFF8.voices[i].sound->priority == 100) {
            if (D_0044FFF8.voices[i].slot == slot) {
                D_0044FFF8.stolen = 1;
            }
        }
    }
}
#endif
