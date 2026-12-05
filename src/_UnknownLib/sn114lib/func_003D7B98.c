#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7B98", func_003D7B98);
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

void func_003D69A8(void);

void func_003D7B98(void) {
    int i;

    for (i = 0; i < 16; i++) {
        if (D_0044FFF8.voices[i].active) {
            D_0044FFF8.voices[i].active = 0;
            D_0044FFF8.counts[D_0044FFF8.voices[i].slot]--;
        }
    }
    for (i = 0; i < 8; i++) {
        D_0044FFF8.b[i] = -1;
        D_0044FFF8.a[i] = -1;
        if (D_0044FFF8.counts[i] != 0) {
            D_0044FFF8.counts[i] = 0;
        }
    }
    func_003D69A8();
}
#endif
