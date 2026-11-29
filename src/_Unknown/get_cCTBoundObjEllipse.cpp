#include "common.h"
#include "camera/trigger/cameratriggeractions.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/get_cCTBoundObjEllipse", get_cCTBoundObjEllipse__FPPcR18cCTBoundObjEllipse);
#ifdef SKIP_ASM
// Reads the bounding object and returns the number of bytes read.
int get_cCTBoundObjEllipse(char** buffer, cCTBoundObjEllipse& boundObj)
{
    boundObj.Type = eCTBoundObjEllipse;
    int size = 0;
    size += get_t3Vector(buffer, boundObj.pos());
    size += get_t3Vector(buffer, boundObj.scale());
    size += get_float(buffer, boundObj.heading());
    size += get_float(buffer, boundObj.pitch());
    size += get_float(buffer, boundObj.roll());
    return size;
}
#endif
