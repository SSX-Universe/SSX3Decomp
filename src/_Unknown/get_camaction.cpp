#include "common.h"
#include "camera/trigger/cameratriggerlist.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/get_camaction", get_camaction__FPPcRP9cCTAction);
#ifdef SKIP_ASM
// Reads an action's type, makes the action of that type, and reads it. Returns the bytes read.
int get_camaction(char** buffer, cCTAction*& action)
{
    unsigned int type;
    int size = get_uint(buffer, type);
    switch (static_cast<eCTActionType>(type)) {
    case eCTActionSwitchCam: {
        cCTActionSwitchCam* switchCam = new ("Camera Switch Action", 0, 0) cCTActionSwitchCam;
        size += get_cCTActionSwitchCam(buffer, *switchCam);
        action = switchCam;
        break;
    }
    case eCTActionBoundedCam: {
        cCTActionBoundedCam* boundedCam = new ("Camera Bound Action", 0, 0) cCTActionBoundedCam;
        size += get_cCTActionBoundedCam(buffer, *boundedCam);
        action = boundedCam;
        break;
    }
    case eCTActionSpline: {
        cCTActionSpline* spline = new ("Camera Spline Action", 0, 0) cCTActionSpline;
        size += get_cCTActionSpline(buffer, *spline);
        action = spline;
        break;
    }
    case eCTActionNone: {
        cCTActionNone* none = new ("Camera Action None", 0, 0) cCTActionNone;
        size += get_cCTActionNone(buffer, *none);
        action = none;
        break;
    }
    }
    return size;
}
#endif
