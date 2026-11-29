#include "common.h"
#include "camera/trigger/cameratriggeractions.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/get_cCTBoundObjBox", get_cCTBoundObjBox__FPPcR14cCTBoundObjBox);
#ifdef SKIP_ASM
int get_cCTBoundObjBox(char** buffer, cCTBoundObjBox& bound)
{
    bound.Type = eCTBoundObjBox;
    int size = get_t3Vector(buffer, bound.pos());
    size += get_t3Vector(buffer, bound.scale());
    size += get_float(buffer, bound.heading());
    size += get_float(buffer, bound.pitch());
    size += get_float(buffer, bound.roll());
    return size;
}
#endif
