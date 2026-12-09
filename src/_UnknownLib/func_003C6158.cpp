#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C6158", SNDI_validrendermode__FPiP15SNDIPATCHHEADER);
#ifdef SKIP_ASM
// Steps *index through the render modes of the sound options and returns the next one the patch can be played
// in (its bits 0x71C and 0xE0 must agree with the patch's), 0 when there are no more.
int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch)
{
    int result = 0;
    while (*index < sndgs.sso.set.numrendermodes) {
        int modeKind = sndgs.sso.set.rendermode[*index] & 0x71C;
        if (patch->rendermode & 0x71C) {
            result = patch->rendermode & modeKind;
            if (result != 0) {
                goto kindOk;
            }
            goto next;
        } else {
            result = modeKind;
        }
    kindOk : {
        int modeFormat = sndgs.sso.set.rendermode[*index] & 0xE0;
        if (patch->rendermode & 0xE0) {
            int formatMatch = patch->rendermode & modeFormat;
            result |= formatMatch;
            if (formatMatch == 0) {
                result = 0;
                goto next;
            }
        } else {
            result |= modeFormat;
        }
    }
        if (patch->numchan != 1 && (result & 0x80)) {
            result = 0;
            goto next;
        }
        if (result) {
            (*index)++;
            break;
        }
    next:
        (*index)++;
    }
    return result;
}
#endif
