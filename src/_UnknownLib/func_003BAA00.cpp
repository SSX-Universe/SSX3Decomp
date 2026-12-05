#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003BAA00", iSNDpatchkey__FiPi);
#ifdef SKIP_ASM
// Steps *key to the next playing channel with voice's patch key and returns 1, or returns 0 when there are no more.
// A voice with no patch key is its own only key: the first call (with *key negative) sets *key to voice.
int iSNDpatchkey(int voice, int* key)
{
    CHANPUB* chan = &D_0050A8E8.chan[voice];
    int patchkey = chan->patchkey;

    if (patchkey != 0) {
        (*key)++;
        while (*key < D_0050A8E8.Unknown17E) {
            chan = &D_0050A8E8.chan[*key];
            if (chan->patchkey == patchkey && chan->Unknown69 == 1 && chan->handle >= 0) {
                return 1;
            }
            (*key)++;
        }
    } else if (*key < 0) {
        *key = voice;
        return 1;
    }
    return 0;
}
#endif
