#include "common.h"
#include "camera/trigger/cameratriggerlist.h"

INCLUDE_ASM("_Unknown/cCTActionBoundedCam_purge", purge__19cCTActionBoundedCam);
#ifdef SKIP_ASM
void cCTActionBoundedCam::purge()
{
    if (BoundObj) {
        operator delete(BoundObj);
    }
}
#endif
