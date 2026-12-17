#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/spatkey", iSNDpatchkey__FiPi);
#ifdef SKIP_ASM
// Steps *key to the next playing channel with voice's patch key and returns 1, or returns 0 when there are no more.
// A voice with no patch key is its own only key: the first call (with *key negative) sets *key to voice.
int iSNDpatchkey(int voice, int* psetchan)
{
    CHANPUB* pchan = &sndgs.chan[voice];
    int patchkey = pchan->patchkey;

    if (patchkey != 0) {
        (*psetchan)++;
        while (*psetchan < sndgs.voicestotal) {
            pchan = &sndgs.chan[*psetchan];
            if (pchan->patchkey == patchkey && pchan->status == 1 && pchan->handle >= 0) {
                return 1;
            }
            (*psetchan)++;
        }
    } else if (*psetchan < 0) {
        *psetchan = voice;
        return 1;
    }
    return 0;
}
#endif
