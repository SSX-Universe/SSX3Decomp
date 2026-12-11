#include "common.h"
#include "snd.h"
#include <string.h>


INCLUDE_ASM("snd/mix/sfsrc", SFILTER_src__FPviT0T0i);
#ifdef SKIP_ASM
// Copies the next count words of the object's data to dest.
int SFILTER_src(void* pstate, int count, void* unused, void* dest, int requester)
{
    SRCSTATE* object = (SRCSTATE*)pstate;
    func_003C51E8(dest, object->data, count * 4);
    object->data += count * 4;
    return count;
}
#endif

INCLUDE_ASM("snd/mix/sfsrc", SFILTER_initSOURCE__FP8SRCSTATEPv);
#ifdef SKIP_ASM
void SFILTER_initSOURCE(SRCSTATE* obj, void* data) {
    obj->data = (char*)data;
    obj->sfn.restorefn = 0;
    obj->sfn.filterfn = SFILTER_src;
}
#endif

INCLUDE_ASM("snd/mix/sfsrc", SFILTER_createSOURCE__FP8SRCSTATE);
#ifdef SKIP_ASM
int SFILTER_createSOURCE(SRCSTATE* obj) {
    obj->sfn.pfnnext = 0;
    obj->sfn.pfnnext2 = 0;
    obj->sfn.pfnprev1 = 0;
    obj->sfn.pfnprev2 = 0;
    obj->sfn.clean = 0;
    obj->data = 0;
    return 0;
}
#endif
