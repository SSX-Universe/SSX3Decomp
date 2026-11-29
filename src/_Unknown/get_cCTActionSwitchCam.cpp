#include "common.h"
#include "camera/trigger/cameratriggerlist.h"

INCLUDE_ASM("_Unknown/get_cCTActionSwitchCam", get_cCTActionSwitchCam__FPPcR18cCTActionSwitchCam);

#ifdef SKIP_ASM
int get_cCTActionSwitchCam(char** buffer, cCTActionSwitchCam& action)
{
    int size = 0;
    action.Type = eCTActionSwitchCam;
    size += get_float(buffer, action.BlendTime);
    size += get_uint(buffer, reinterpret_cast<unsigned int&>(action.SwitchType));
    return size;
}
#endif
