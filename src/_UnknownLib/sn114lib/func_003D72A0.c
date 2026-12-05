#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D72A0", func_003D72A0);
#ifdef SKIP_ASM
/* Local: func_003D80B0 declares D_0044FFF8 as unsigned int[][8], so the voice struct can't go in sn114lib.h yet. */
typedef struct {
    char pad0[2];
    unsigned short timeout; /* 0x2: 0 = never times out */
    unsigned short level;   /* 0x4 */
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

unsigned int func_003DB9A0(void);
void func_003D7C38(unsigned int index);

int func_003D72A0(unsigned int level, int slot, int flag) {
    int result = -1;
    int skip = -1;
    unsigned int now;
    int i;

    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].active == 0) {
            result = i;
            goto end;
        }
    }
    if (flag) {
        skip = D_0044FFF8.b[slot];
    }
    now = func_003DB9A0();
    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].busy == 0) {
            unsigned int t = D_0044FFF8.voices[i].sound->timeout;
            if (t != 0 && t < now - D_0044FFF8.voices[i].age && skip != i) {
                func_003D7C38(i);
                result = i;
                goto end;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].busy == 0) {
            unsigned int vs;
            unsigned int lv = D_0044FFF8.voices[i].sound->level;
            vs = D_0044FFF8.voices[i].slot;
            if (!(level < lv) && vs == slot && i != skip) {
                D_0044FFF8.voices[i].active = 0;
                result = i;
                D_0044FFF8.counts[vs]--;
                goto end;
            }
        }
    }
end:
    return result;
}
#endif
