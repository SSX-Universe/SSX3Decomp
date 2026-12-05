#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D71D8", func_003D71D8);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

/* Local: func_003D80B0 declares D_0044FFF8 as unsigned int[][8], so this can't go in sn114lib.h yet. */
typedef struct {
    unsigned int age;     /* 0x0 */
    unsigned short sub;   /* 0x4 */
    unsigned char active; /* 0x6 */
    unsigned char slot;   /* 0x7 */
    short busy;           /* 0x8 */
    short next;           /* 0xA */
    void* sound;          /* 0xC */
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
extern int D_004A4840;   /* gp+0x1750 */
extern short D_004A4844; /* gp+0x1754 */

void func_003D71D8(void) {
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        D_0044FFF8.counts[i] = 0;
        D_0044FFF8.a[i] = -1;
        D_0044FFF8.b[i] = -1;
    }
    D_0044FFF8.stolen = 0;
    for (i = 0; i < 16; i++) {
        D_0044FFF8.voices[i].active = 0;
        D_0044FFF8.voices[i].sub = 0;
        D_0044FFF8.voices[i].age = 0;
        D_0044FFF8.voices[i].sound = 0;
        D_0044FFF8.voices[i].slot = 0xFF;
        for (j = 19; j >= 0; j--) {
            D_0044FFF8.voices[i].data[j] = 0;
        }
    }
    D_004A4840 = 0;
    D_004A4844 = 0;
}
#endif
