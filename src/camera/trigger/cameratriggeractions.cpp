#include "common.h"
#include "camera/trigger/cameratriggeractions.h"

INCLUDE_ASM("camera/trigger/cameratriggeractions", __18cCTBoundObjEllipse);

INCLUDE_ASM("camera/trigger/cameratriggeractions", __14cCTBoundObjBox);
#ifdef SKIP_ASM
cCTBoundObjBox::cCTBoundObjBox()
{
    Type = eCTBoundObjBox;
}
#endif

