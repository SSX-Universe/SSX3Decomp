#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7C38", func_003D7C38);
#ifdef SKIP_ASM
/* Local until it can join sn114lib.h (#4083 is pending there). */
typedef struct {
    int f0;               /* 0x0 */
    short f4;             /* 0x4 */
    unsigned char active; /* 0x6 */
    unsigned char slot;   /* 0x7: index into UnkVoiceState.counts/a/b */
    short busy;           /* 0x8 */
    short next;           /* 0xA: next voice in the chain, -1 = end */
    int fC;               /* 0xC */
    int data[20];         /* 0x10 */
} UnkVoice;

typedef struct {
    int counts[8];        /* 0x00 */
    int a[8];             /* 0x20 */
    int b[8];             /* 0x40 */
    int f60;              /* 0x60 */
    UnkVoice voices[16];  /* 0x64 */
} UnkVoiceState;

extern UnkVoiceState D_0044FFF8;

void func_003D7C38(unsigned int index) {
    int slot;
    int next = -1;

    if (index < 16) {
        if (D_0044FFF8.voices[index].busy == 0) {
            slot = D_0044FFF8.voices[index].slot;
            D_0044FFF8.voices[index].active = 0;
            if (index == D_0044FFF8.b[slot]) {
                D_0044FFF8.b[slot] = -1;
            }
            if (index == D_0044FFF8.a[slot]) {
                D_0044FFF8.a[slot] = -1;
            }
            next = D_0044FFF8.voices[index].next;
            while (next != -1) {
                if ((unsigned int)next >= 16) {
                    break;
                }
                if (D_0044FFF8.voices[next].busy == 0) {
                    next = -1;
                } else if (D_0044FFF8.voices[next].active != 0) {
                    if (next == D_0044FFF8.a[slot]) {
                        D_0044FFF8.a[slot] = -1;
                    }
                    D_0044FFF8.voices[next].active = 0;
                    next = D_0044FFF8.voices[next].next;
                } else {
                    next = -1;
                }
            }
            if (D_0044FFF8.voices[index].busy == 0) {
                D_0044FFF8.counts[slot]--;
            }
            if (D_0044FFF8.counts[slot] < 0) {
                D_0044FFF8.counts[slot] = 0;
            }
        }
    }
}
#endif
