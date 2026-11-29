#include "common.h"
#include "camera/trigger/cameratriggerlist.h"

INCLUDE_ASM("_Unknown/get_cCTActionSpline", get_cCTActionSpline__FPPcR15cCTActionSpline);
#ifdef SKIP_ASM
int get_cCTActionSpline(char** buffer, cCTActionSpline& action)
{
    int result = 0;
    action.Type = eCTActionSpline;
    result += get_float(buffer, action.BlendTime);
    result += get_float(buffer, action.FieldOfView);
    result += get_float(buffer, action.LeadDistance);
    result += get_float(buffer, action.Time);
    result += get_float(buffer, action.HeightOffset);
    return result;
}
#endif
