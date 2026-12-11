#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B8CC8", SNDCTRL_filteradd);
#ifdef SKIP_ASM
int SNDVOICEI_get__Fi(int handle);
int iSNDpatchkey__FiPi(int voice, int* key);
int SNDPLATFORM_filteradd(int index, int value);

// Applies a value to every key of the voice a handle plays (name unknown); returns the voice, negative if the sound
// has finished.
int SNDCTRL_filteradd(int handle, int value)
{
    int key;
    int voice = SNDVOICEI_get__Fi(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey__FiPi(voice, &key)) {
            SNDPLATFORM_filteradd(key, value);
        }
    }
    return voice;
}
#endif
