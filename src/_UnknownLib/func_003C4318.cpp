#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C4318", SNDPLATFORM_getcurframe__Fi);
#ifdef SKIP_ASM
extern "C" int func_003C8A40(int index);

// Three tables of per-voice values around D_0050BB98 (names unknown). The first has 0x20-byte records, the other
// two 8-byte records that the code reaches by indexing from the first table's start (voice number minus 0xCB, and
// minus 0x9B for the IOP CPU ones).
struct tUnknownVoiceRecord {
    int Unknown00[6];
    int Start;
    int Unknown1C;
};
struct tUnknownVoicePair {
    int Value;
    int Unknown04;
};
extern tUnknownVoiceRecord D_0050BB98[];

// The frame a voice has reached: the rendermode picks which kind of voice it is (SPU, IOP CPU or main CPU).
int SNDPLATFORM_getcurframe(int key)
{
    CHANPUB* channel = &sndgs.chan[key];
    tUnknownVoiceRecord* rec = &D_0050BB98[key];
    unsigned int mode = channel->rendermode;
    if (mode & 0x8) {
        return (unsigned int)((((tUnknownVoicePair*)D_0050BB98)[key - 0xCB].Value - rec->Start) * 0x1C) >> 4;
    }
    if (mode & 0x100) {
        return ((tUnknownVoicePair*)D_0050BB98)[key - sndgs.sso.set.voicesspu - 0x9B].Value;
    }
    return func_003C8A40(key - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu));
}
#endif
