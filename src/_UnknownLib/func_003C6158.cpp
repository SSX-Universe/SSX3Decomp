#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C6158", SNDI_validrendermode__FPiP15SNDIPATCHHEADER);
#ifdef SKIP_ASM
// Steps *index through the render modes of the sound options and returns the next one the patch can be played
// in (its bits 0x71C and 0xE0 must agree with the patch's), 0 when there are no more.
int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch)
{
    int result = 0;
    for (; *index < D_0050A8E8.sso.set.numrendermodes; (*index)++) {
        int wanted = patch->rendermode;
        int mode = D_0050A8E8.sso.set.rendermode[*index] & 0x71C;
        if ((wanted & 0x71C) == 0) {
            result = mode;
        } else {
            result = (wanted & 0xFFFF) & mode;
            if (result == 0) {
                continue;
            }
        }
        int wanted2 = wanted & 0xE0;
        int mode2 = D_0050A8E8.sso.set.rendermode[*index] & 0xE0;
        if (wanted2 == 0) {
            result |= mode2;
        } else {
            int both = patch->rendermode & mode2;
            result |= both;
            if (both == 0) {
                result = 0;
                continue;
            }
        }
        if (patch->numchan != 1 && (result & 0x80)) {
            result = 0;
        } else if (result != 0) {
            (*index)++;
            return result;
        }
    }
    return result;
}
#endif
