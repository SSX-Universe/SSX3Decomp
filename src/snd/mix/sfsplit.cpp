#include "common.h"
#include "snd.h"
#include <string.h>


INCLUDE_ASM("snd/mix/sfsplit", SFILTER_splitter__FPviT0T0i);
#ifdef SKIP_ASM

// Filter callback of the splitter node: feeds one input to two consumers, pulling it once and replaying a copy.
// Returns the number of frames, or the input's result when that is 0 or less.
int SFILTER_splitter(void* pstate, int frames, void* pwork, void* poutput, int requester)
{
    SPLITSTATE* self = (SPLITSTATE*)pstate;
    char* work = (char*)pwork;
    char* output = (char*)poutput;
    int bytes;
    int result;
    if (self->mustempty != 0) {
        self->mustempty = 0;
        self->isempty = 1;
    }
    bytes = frames * 4;
    if (self->sizebuf < frames) {
        if (self->pdatabuf != 0) {
            SNDMEMI_free(self->pdatabuf);
        }
        self->pdatabuf = SNDMEMI_allocz(bytes);
        self->sizebuf = frames;
    }
    if (self->isempty != 0) {
        result = self->sfn.pfnnext->filterfn(self->sfn.pfnnext, frames, (float*)output, (float*)work, 1);
        if (result <= 0) {
            return result;
        }
        func_003C51E8(output, work, bytes);
        func_003C51E8(self->pdatabuf, work, bytes);
        self->isempty = 0;
    } else {
        func_003C51E8(output, self->pdatabuf, bytes);
        self->mustempty = 1;
    }
    return frames;
}
#endif

INCLUDE_ASM("snd/mix/sfsplit", SFILTER_splitrestore__FPv);
#ifdef SKIP_ASM
void SFILTER_splitrestore(void* pstate) {
    SPLITSTATE* obj = (SPLITSTATE*)pstate;
    if (obj->pdatabuf != 0) {
        SNDMEMI_free(obj->pdatabuf);
    }
}
#endif

INCLUDE_ASM("snd/mix/sfsplit", SFILTER_createSPLIT__FP10SPLITSTATE);
#ifdef SKIP_ASM
int SFILTER_createSPLIT(SPLITSTATE* object)
{
    object->sfn.restorefn = SFILTER_splitrestore;
    object->sfn.filterfn = SFILTER_splitter;
    object->sfn.pfnnext = 0;
    object->sfn.pfnnext2 = 0;
    object->sfn.pfnprev1 = 0;
    object->sfn.pfnprev2 = 0;
    object->sfn.clean = 0;
    object->sizebuf = 0;
    object->pdatabuf = 0;
    object->mustempty = 0;
    object->isempty = 1;
    return 0;
}
#endif
