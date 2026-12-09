#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B8CC8", func_003B8CC8);
#ifdef SKIP_ASM
int SNDVOICEI_get__Fi(int handle);
int iSNDpatchkey__FiPi(int voice, int* key);
int func_003C5068(int index, int value);

// Applies a value to every key of the voice a handle plays (name unknown); returns the voice, negative if the sound
// has finished.
int func_003B8CC8(int handle, int value)
{
    int key;
    int voice = SNDVOICEI_get__Fi(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey__FiPi(voice, &key)) {
            func_003C5068(key, value);
        }
    }
    return voice;
}
#endif
