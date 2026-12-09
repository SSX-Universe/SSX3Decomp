#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B8D30", func_003B8D30);
#ifdef SKIP_ASM
int SNDVOICEI_get__Fi(int handle);
int iSNDpatchkey__FiPi(int voice, int* key);
int func_003C5128(int index, int value);

// Applies a value to every key of the voice a handle plays (name unknown; the sibling of func_003B8CC8); returns the
// voice, negative if the sound has finished.
int func_003B8D30(int handle, int value)
{
    int key;
    int voice = SNDVOICEI_get__Fi(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey__FiPi(voice, &key)) {
            func_003C5128(key, value);
        }
    }
    return voice;
}
#endif
