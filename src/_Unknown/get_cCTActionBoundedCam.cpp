#include "common.h"
#include "camera/trigger/cameratriggerlist.h"

INCLUDE_ASM("_Unknown/get_cCTActionBoundedCam", get_cCTActionBoundedCam__FPPcR19cCTActionBoundedCam);
#ifdef SKIP_ASM
// Reads a bounded-camera action and returns the number of bytes read.
int get_cCTActionBoundedCam(char** buffer, cCTActionBoundedCam& action)
{
    action.Type = eCTActionBoundedCam;
    int size = 0;
    size += get_float(buffer, action.BlendTime);
    size += get_float(buffer, action.IdealDist);
    size += get_float(buffer, action.FieldOfView);
    size += get_float(buffer, action.HeightOffset);
    size += get_float(buffer, action.PitchOffset);
    size += get_float(buffer, action.LeadDistance);
    size += get_uint(buffer, reinterpret_cast<unsigned int&>(action.TargetType));
    size += get_t3Vector(buffer, action.TargetPoint);
    return size;
}
#endif
