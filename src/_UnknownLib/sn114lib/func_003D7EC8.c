#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D7EC8", func_003D7EC8);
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

typedef struct {
    char b[4];
} UnkBytes4;

int func_003D7A50(int index);
void func_003D7D58(int index);

int func_003D7EC8(int index) {
    int result = 0;
    int done = 0;
    int voice;
    int ok;
    int chain;
    UnkBytes4 tag;
    int (*callback)(UnkBytes4*);

    if (D_0044FFF8.counts[index] != 0) {
        do {
            voice = func_003D7A50(index);
            if (voice < 0) {
                goto end;
            }
            ok = 1;
            tag = *(UnkBytes4*)D_0044FFF8.voices[voice].data;
            callback = (int (*)(UnkBytes4*))D_0044FF90[3];
            if (callback != 0) {
                ok = callback(&tag);
            }
            if (ok == 1) {
                done = 1;
            } else {
                func_003D7C38(voice);
            }
        } while (!done);
        func_003D7D58(voice);
        chain = voice;
        func_003D9A40();
        do {
            result = func_003DA418(chain);
            chain = D_0044FFF8.voices[chain].next;
        } while (chain != -1 && result != 0);
        func_003D7C38(voice);
    }
end:
    return result;
}
#endif
