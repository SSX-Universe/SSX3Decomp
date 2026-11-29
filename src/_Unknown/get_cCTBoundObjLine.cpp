#include "common.h"
#include "camera/trigger/cameratriggeractions.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/get_cCTBoundObjLine", get_cCTBoundObjLine__FPPcR15cCTBoundObjLine);
#ifdef SKIP_ASM
// Reads the bounding object and returns the number of bytes read.
int get_cCTBoundObjLine(char** buffer, cCTBoundObjLine& boundObj)
{
    boundObj.Type = eCTBoundObjLine;
    int size = 0;
    size += get_t3Vector(buffer, boundObj.pos());
    size += get_t3Vector(buffer, boundObj.scale());
    size += get_float(buffer, boundObj.heading());
    size += get_float(buffer, boundObj.pitch());
    size += get_float(buffer, boundObj.roll());
    size += get_t3Vector(buffer, boundObj.Point[0]);
    size += get_t3Vector(buffer, boundObj.Point[1]);
    return size;
}
#endif
