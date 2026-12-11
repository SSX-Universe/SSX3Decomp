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
    if (self->Unknown24 != 0) {
        self->Unknown24 = 0;
        self->Unknown26 = 1;
    }
    bytes = frames * 4;
    if (self->Unknown20 < frames) {
        if (self->Unknown1C != 0) {
            SNDMEMI_free(self->Unknown1C);
        }
        self->Unknown1C = SNDMEMI_allocz(bytes);
        self->Unknown20 = frames;
    }
    if (self->Unknown26 != 0) {
        result = self->sfn.pfnnext->filterfn(self->sfn.pfnnext, frames, (float*)output, (float*)work, 1);
        if (result <= 0) {
            return result;
        }
        func_003C51E8(output, work, bytes);
        func_003C51E8(self->Unknown1C, work, bytes);
        self->Unknown26 = 0;
    } else {
        func_003C51E8(output, self->Unknown1C, bytes);
        self->Unknown24 = 1;
    }
    return frames;
}
#endif

INCLUDE_ASM("snd/mix/sfsplit", SFILTER_splitrestore__FPv);
#ifdef SKIP_ASM
void SFILTER_splitrestore(void* pstate) {
    SPLITSTATE* obj = (SPLITSTATE*)pstate;
    if (obj->Unknown1C != 0) {
        SNDMEMI_free(obj->Unknown1C);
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
    object->Unknown20 = 0;
    object->Unknown1C = 0;
    object->Unknown24 = 0;
    object->Unknown26 = 1;
    return 0;
}
#endif
