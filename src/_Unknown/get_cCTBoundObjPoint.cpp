#include "common.h"
#include "camera/trigger/cameratriggeractions.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/get_cCTBoundObjPoint", get_cCTBoundObjPoint__FPPcR16cCTBoundObjPoint);
#ifdef SKIP_ASM
int get_cCTBoundObjPoint(char** buffer, cCTBoundObjPoint& boundObj)
{
    boundObj.Type = eCTBoundObjPoint;
    return get_t3Vector(buffer, boundObj.pos());
}
#endif
