#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B8D30", SNDCTRL_filterremove);
#ifdef SKIP_ASM
int SNDVOICEI_get__Fi(int handle);
int iSNDpatchkey__FiPi(int voice, int* key);
int SNDPLATFORM_filterremove(int index, int value);

// Applies a value to every key of the voice a handle plays (name unknown; the sibling of SNDCTRL_filteradd); returns the
// voice, negative if the sound has finished.
int SNDCTRL_filterremove(int handle, int value)
{
    int key;
    int voice = SNDVOICEI_get__Fi(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey__FiPi(voice, &key)) {
            SNDPLATFORM_filterremove(key, value);
        }
    }
    return voice;
}
#endif
