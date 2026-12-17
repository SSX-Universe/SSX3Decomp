#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/srender", SNDI_validrendermode__FPiP15SNDIPATCHHEADER);
#ifdef SKIP_ASM
// Steps *index through the render modes of the sound options and returns the next one the patch can be played
// in (its bits 0x71C and 0xE0 must agree with the patch's), 0 when there are no more.
int SNDI_validrendermode(int* prenderindex, SNDIPATCHHEADER* pph)
{
    int result = 0;
    while (*prenderindex < sndgs.sso.set.numrendermodes) {
        int modeKind = sndgs.sso.set.rendermode[*prenderindex] & 0x71C;
        if (pph->rendermode & 0x71C) {
            result = pph->rendermode & modeKind;
            if (result != 0) {
                goto kindOk;
            }
            goto next;
        } else {
            result = modeKind;
        }
    kindOk : {
        int modeFormat = sndgs.sso.set.rendermode[*prenderindex] & 0xE0;
        if (pph->rendermode & 0xE0) {
            int formatMatch = pph->rendermode & modeFormat;
            result |= formatMatch;
            if (formatMatch == 0) {
                result = 0;
                goto next;
            }
        } else {
            result |= modeFormat;
        }
    }
        if (pph->numchan != 1 && (result & 0x80)) {
            result = 0;
            goto next;
        }
        if (result) {
            (*prenderindex)++;
            break;
        }
    next:
        (*prenderindex)++;
    }
    return result;
}
#endif
