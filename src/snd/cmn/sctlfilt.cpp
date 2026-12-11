#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sctlfilt", SNDCTRL_filteradd);
#ifdef SKIP_ASM
// Adds a filter to every key of the voice a handle plays; returns the voice, negative if the sound has finished.
int SNDCTRL_filteradd(int handle, SNDSTREAMENTRY* entry)
{
    int key;
    int voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            SNDPLATFORM_filteradd(key, entry);
        }
    }
    return voice;
}
#endif

INCLUDE_ASM("snd/cmn/sctlfilt", SNDCTRL_filterremove);
#ifdef SKIP_ASM
// Removes a filter from every key of the voice a handle plays; returns the voice, negative if the sound has
// finished.
int SNDCTRL_filterremove(int handle, int id)
{
    int key;
    int voice = SNDVOICEI_get(handle);
    if (voice >= 0) {
        key = -1;
        while (iSNDpatchkey(voice, &key)) {
            SNDPLATFORM_filterremove(key, id);
        }
    }
    return voice;
}
#endif
